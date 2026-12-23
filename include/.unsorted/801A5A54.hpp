#pragma once

#include ".unsorted/8017CC8C.hpp"
#include ".unsorted/8017E954.hpp"
#include "ds/battle/battle_context.hpp"

#include <revolution/types.h>

/*
 * The score of a move against a battler: a function for each effect of the moves.
 */

u32 fn_801A5A54(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 minStage, u32 maxStage);
s32 fn_801A5B34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A5BD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A5C38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A5D5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A5EDC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A6044(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A60E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A60EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A61EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A6284(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A6544(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A66E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A678C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A6898(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A6960(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A6DA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A7290(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A76A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A7814(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A7A10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A7F50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A81DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A83D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A8568(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A86C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A8868(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A8A8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A8C40(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A8EFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A9040(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A919C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A94C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A97C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A991C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A9B50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801A9DC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AA038(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AA2FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AA57C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AA770(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AAB48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AAD20(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AAE50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AAEF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AB120(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AB39C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AB5A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AB724(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AB820(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AB8F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AB9AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ABA9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ABB68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ABC34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ABCD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ABDA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ABE1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ABEF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ABF6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ABFDC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AC0E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AC504(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AC590(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AC6B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AC78C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AC900(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ACB94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ACEFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AD27C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AD604(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AD9E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ADB90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ADC98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ADE20(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ADF78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801ADFB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AE0CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AE8B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AE8C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AEAAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AEC80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AED4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AEE94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AF020(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AF164(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AF28C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AF3BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AF4CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AF5E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AF834(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AF9A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AF9F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AFC80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801AFE8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B0098(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B0238(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B0370(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B0594(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B07F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B0BB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B0D44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s8 fn_801B0F30(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
s32 fn_801B0FAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
u32 fn_801B1318(Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, u32 count, u32 minStage, u32 maxStage);
s32 fn_801B139C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B15E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B173C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B1944(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B1A38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B1C5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B21B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B2280(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B22EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B24A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B27BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B2854(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B29DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B2C28(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B3804(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B39C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B3EA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B4094(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B4288(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B4548(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B473C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B492C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B4B44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B4D60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B4F78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B5260(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B5478(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B5608(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B57A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B5878(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B5B28(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B5DA8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B5FA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B61A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B61F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B629C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B6370(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B6494(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B66C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B696C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B6A48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B6BC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B70D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B71FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B7288(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B733C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B7494(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B75C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B76C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B78E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B79F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B7C08(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B7DA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B7E34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B7F10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B8074(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B8114(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B8354(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B84D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B8A04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B8C64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B8E14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B8FD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B91C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B9464(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B96D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B9B80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801B9F94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BA3C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BA634(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BA82C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BB1E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BBB10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BBDC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BBFD0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BC158(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BC524(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BCB1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BCBF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BCD60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BCEF8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BD134(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BD37C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BD810(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BDB48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BDC24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BDF38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BE174(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BE324(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BE488(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BE9A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BEC5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BED64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BEFC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BF040(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
s32 fn_801BF114(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);

inline s32 fn_801A854C(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->fakeOutTurnNumber;
}

inline u8 fn_801AAB28(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->lockOnTarget;
}

inline u8 fn_801ABF54(Unk8063F24C *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->_D;
}

inline u16 fn_801AC4CC(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->encoredMove;
}

inline u16 fn_801AC4E8(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->disabledMove;
}

inline u8 fn_801B0EF0(Unk8017CDD8 *side) {
    if (side == NULL) {
        return 0;
    }
    return side->sideConditions->spikesLayers;
}

inline u8 fn_801B0F10(Unk8017CDD8 *side) {
    if (side == NULL) {
        return 0;
    }
    return side->sideConditions->toxicSpikesLayers;
}

inline u8 fn_801B37E4(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->protectSuccessTurns;
}

inline u8 fn_801B70B8(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->magnetRiseTurns;
}

inline u8 fn_801B8C44(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->tauntedTurns;
}

inline u32 fn_801AA548(Unk8017CE00 *member) {
    if (member == NULL) {
        return 0;
    }
    return fn_801800B8(fn_8017D118(member));
}
