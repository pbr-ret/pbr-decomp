#pragma once

// Declarations shared by the scaffolding of the units in 0x8038F424-0x803D9208.
// Each unit moves to its own module header as it is decompiled.

#include ".unsorted/8016E2B8.hpp"
#include ".unsorted/803DEEA4.hpp"
#include "ds/DSbridge.hpp"
#include "ds/battle/battle_controller.hpp"
#include "ds/battle/battle_controller_player.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/charcode_util.hpp"
#include "ds/message.hpp"
#include "ds/move_table.hpp"
#include "ds/party.hpp"
#include "ds/pokemon.hpp"
#include "ds/strbuf.hpp"
#include "ds/string_template.hpp"
#include "ds/trainer_info.hpp"

#include <revolution/arc.h>
#include <revolution/mem.h>
#include <revolution/os.h>

// An entry of Unk803A5C30, indexed by fn_803A6070, fn_803A608C and fn_803A60BC.
// size: 0x68
struct Unk803A6070 {
    /* 0x00 */ OSAlarm _00;
    /* 0x30 */ u8 _unk30[0x38];
};

// Constructed by fn_803A5B78, destroyed by fn_803A5C30. fn_803A5B48 writes it through
// lbl_806405B8.
// size: 0x1F8
struct Unk803A5C30 {
    /* 0x000 */ Unk803A6070 _000[4];
    /* 0x1A0 */ OSAlarm _1a0;
    /* 0x1D0 */ ARCHandle _1d0;
    /* 0x1EC */ u8 _1ec;
    /* 0x1ED */ u8 _unk1ed[0x3];
    // vtable pointer: 0x1F0
    /* 0x1F0 */ u8 *_1f0; // lbl_80473058, destructor fn_803A5C30
    /* 0x1F4 */ u8 _unk1f4[0x4];
};

extern "C" {
extern BattleSystem *lbl_806405C0;
extern u8 *lbl_806405A0;
u8 fn_8039A3FC(void);
void fn_8039B278(u8 *p, u32 v);
void fn_8039B280(u8 *p, u8 v);
void fn_8039B288(u8 *p, u32 v);
u32 fn_803A3070(u8 *p);
void fn_803A36A0(void);
void fn_803A36A4(void);
void fn_803A36A8(void);
void fn_803A36AC(void);
void fn_803A36B0(void);
void fn_803A36B4(void);
s32 fn_803A3D2C(void);
void fn_803A3D40(void);
u32 fn_803A3D64(u8 *p);
void fn_803A3D78(void);
void fn_803A3D7C(void);
void fn_803A3F94(u8 *p, u32 v);
u8 fn_803A416C(u8 *p);
void fn_803A4764(u8 *p, u32 v);
u32 fn_803A49D8(u8 *p);
u32 fn_803A4C78(u8 *p);
s32 fn_803A4D54(void);
void fn_803A4D5C(u8 *p, u32 v);
void fn_803A4D64(void);
s32 fn_803A4D94(void);
void fn_803A5414(void);
void fn_803A5418(u8 *p, f32 v);
void fn_803A576C(void);
void fn_803A61A8(void);
void fn_803AA430(void);
void fn_803AC820(BattleSystem *battleSys);
BattleSystem *fn_803AC828(void);
s32 fn_803AC830(void);
u8 *fn_8038FD10(u8 **h, s32 i);
u16 fn_8038F804(u8 **h);
u8 fn_8038FD78(u8 **h, s32 i);
u32 fn_8038FEB0(u8 **h, s32 i);
extern const f32 lbl_80642F08;
extern const f32 lbl_80642F10;
extern const f32 lbl_80642F18;
extern const f32 lbl_80642F20;
u8 *fn_8038F838(u8 **h, s32 i);
u8 *fn_80390358(u8 **h, s32 i);
u8 *fn_8039062C(u8 **h, s32 i);
u8 *fn_803908E8(u8 **h, s32 i);
u8 *fn_80390BF8(u8 **h, s32 i);
u8 *fn_80391148(u8 **h, s32 i);
u8 *fn_80391858(u8 **h, s32 i);
u8 *fn_80392268(u8 **h, s32 i);
u8 *fn_8039252C(u8 **h, s32 i);
u8 *fn_803927EC(u8 **h, s32 i);
u8 *fn_80392B04(u8 **h, s32 i);
u8 *fn_80392FB4(u8 **h, s32 i);
u8 *fn_80393400(u8 **h, s32 i);
u8 *fn_803938E4(u8 **h, s32 i);
u8 *fn_80393FEC(u8 **h, s32 i);
u8 *fn_80394270(u8 **h, s32 i);
u8 *fn_803944F4(u8 **h, s32 i);
u8 *fn_80394778(u8 **h, s32 i);
u8 *fn_803949FC(u8 **h, s32 i);
u8 *fn_80394C80(u8 **h, s32 i);
u8 *fn_80394F04(u8 **h, s32 i);
u8 *fn_803951C4(u8 **h, s32 i);
u8 *fn_80395A54(u8 **h, s32 i);
u8 *fn_80395DB0(u8 **h, s32 i);
u8 *fn_80396370(u8 **h, s32 i);
u8 *fn_80396668(u8 **h, s32 i);
u8 *fn_803969F8(u8 **h, s32 i);
u8 *fn_80396CCC(u8 **h, s32 i);
u8 *fn_803970D8(u8 **h, s32 i);
u8 *fn_80397580(u8 **h, s32 i);
u8 *fn_803978A8(u8 **h, s32 i);
u8 *fn_80397E44(u8 **h, s32 i);
u8 *fn_803985AC(u8 **h, s32 i);
u8 *fn_803988E8(u8 **h, s32 i);
u8 *fn_80398BD8(u8 **h, s32 i);
u8 *fn_80398F30(u8 **h, s32 i);
u8 *fn_803994F0(u8 **h, s32 i);
u8 *fn_803997E4(u8 **h, s32 i);
u8 *fn_80399C24(u8 **h, s32 i);
u8 *fn_80399EE0(u8 **h, s32 i);
u16 fn_8038FAA4(u8 **h);
u16 fn_8038FCDC(u8 **h);
u16 fn_80390324(u8 **h);
u16 fn_803905F8(u8 **h);
u16 fn_803908B4(u8 **h);
u16 fn_80390BC4(u8 **h);
u16 fn_80391114(u8 **h);
u16 fn_803915EC(u8 **h);
u16 fn_80391824(u8 **h);
u16 fn_80392234(u8 **h);
u16 fn_803924F8(u8 **h);
u16 fn_803927B8(u8 **h);
u16 fn_80392AD0(u8 **h);
u16 fn_80395190(u8 **h);
u16 fn_80395A20(u8 **h);
u16 fn_80395D7C(u8 **h);
u16 fn_8039633C(u8 **h);
u16 fn_80396634(u8 **h);
u16 fn_803969C4(u8 **h);
u16 fn_80396C98(u8 **h);
u16 fn_803970A4(u8 **h);
u16 fn_8039754C(u8 **h);
u16 fn_80397874(u8 **h);
u16 fn_80397E10(u8 **h);
u16 fn_80398578(u8 **h);
u16 fn_803988B4(u8 **h);
u16 fn_80398BA4(u8 **h);
u16 fn_80398EFC(u8 **h);
u16 fn_803994BC(u8 **h);
u16 fn_803997B0(u8 **h);
u16 fn_80399BF0(u8 **h);
u16 fn_80399EAC(u8 **h);
u32 fn_8038F86C(u8 **h, s32 i);
u16 fn_8038FD44(u8 **h, s32 i);
u8 fn_8038FDAC(u8 **h, s32 i);
u8 fn_8038FDE0(u8 **h, s32 i);
u8 fn_8038FE14(u8 **h, s32 i);
u8 fn_8038FE48(u8 **h, s32 i);
u8 fn_8038FE7C(u8 **h, s32 i);
u32 fn_8038FEE8(u8 **h, s32 i);
u32 fn_8038FF20(u8 **h, s32 i);
u32 fn_8038FF58(u8 **h, s32 i);
u32 fn_8038FF90(u8 **h, s32 i);
u8 fn_8038FFC8(u8 **h, s32 i);
u8 fn_8038FFFC(u8 **h, s32 i);
u8 fn_80390030(u8 **h, s32 i);
u8 fn_80390064(u8 **h, s32 i);
u16 fn_803900EC(u8 **h, s32 i);
u16 fn_8039038C(u8 **h, s32 i);
u16 fn_803903C0(u8 **h, s32 i);
u16 fn_8039091C(u8 **h, s32 i);
u32 fn_80390950(u8 **h, s32 i);
u32 fn_80390988(u8 **h, s32 i);
u16 fn_80390C48(u8 **h, s32 i);
u8 fn_80390C7C(u8 **h, s32 i);
u8 fn_80390CB0(u8 **h, s32 i);
u8 fn_80390CE4(u8 **h, s32 i);
u8 fn_80390D18(u8 **h, s32 i);
u8 fn_80390D4C(u8 **h, s32 i);
u8 fn_80390D80(u8 **h, s32 i);
u8 fn_80390DB4(u8 **h, s32 i);
u8 fn_80390DE8(u8 **h, s32 i);
u8 fn_80390E1C(u8 **h, s32 i);
u8 fn_80390E50(u8 **h, s32 i);
u8 fn_80390EDC(u8 **h, s32 i);
u16 fn_80391198(u8 **h, s32 i);
u8 fn_803911CC(u8 **h, s32 i);
u32 fn_80391200(u8 **h, s32 i);
u32 fn_80391238(u8 **h, s32 i);
u32 fn_80391318(u8 **h, s32 i);
u32 fn_8039134C(u8 **h, s32 i);
u32 fn_80391380(u8 **h, s32 i);
f32 fn_803913B4(u8 **h, s32 i);
u8 fn_8039188C(u8 **h, s32 i);
u8 fn_803918C0(u8 **h, s32 i);
u8 fn_803918F4(u8 **h, s32 i);
u8 fn_80391928(u8 **h, s32 i);
u8 fn_8039195C(u8 **h, s32 i);
u8 fn_80391990(u8 **h, s32 i);
u8 fn_803919C4(u8 **h, s32 i);
u8 fn_803919F8(u8 **h, s32 i);
u8 fn_80391A2C(u8 **h, s32 i);
u8 fn_80391A60(u8 **h, s32 i);
u32 fn_80391A94(u8 **h, s32 i);
u32 fn_80391ACC(u8 **h, s32 i);
u32 fn_80391B04(u8 **h, s32 i);
u32 fn_80391B3C(u8 **h, s32 i);
u32 fn_80391B74(u8 **h, s32 i);
u32 fn_80391BAC(u8 **h, s32 i);
u16 fn_80391BE4(u8 **h, s32 i);
u16 fn_80391C18(u8 **h, s32 i);
u8 fn_80391C4C(u8 **h, s32 i);
u8 fn_80391C80(u8 **h, s32 i);
u8 fn_80391CB4(u8 **h, s32 i);
u8 fn_80391CE8(u8 **h, s32 i);
u8 fn_80391D1C(u8 **h, s32 i);
u8 fn_80391D50(u8 **h, s32 i);
u8 fn_80391D84(u8 **h, s32 i);
u8 fn_80391DB8(u8 **h, s32 i);
u16 fn_80391DEC(u8 **h, s32 i);
u8 fn_80391E20(u8 **h, s32 i);
u32 fn_80391E54(u8 **h, s32 i);
u32 fn_80391E8C(u8 **h, s32 i);
u32 fn_80391EC4(u8 **h, s32 i);
u32 fn_80391EF8(u8 **h, s32 i);
u32 fn_80391F2C(u8 **h, s32 i);
u32 fn_80391F60(u8 **h, s32 i);
u16 fn_80391F94(u8 **h, s32 i);
u16 fn_80391FC8(u8 **h, s32 i);
u16 fn_80391FFC(u8 **h, s32 i);
u16 fn_80392B38(u8 **h, s32 i);
u8 fn_80392B6C(u8 **h, s32 i);
u8 fn_80392BA0(u8 **h, s32 i);
u8 fn_80392BD4(u8 **h, s32 i);
u8 fn_80392C08(u8 **h, s32 i);
u8 fn_80392C3C(u8 **h, s32 i);
u8 fn_80392C70(u8 **h, s32 i);
u16 fn_80392CA4(u8 **h, s32 i);
u8 fn_80392CD8(u8 **h, s32 i);
u8 fn_80392D0C(u8 **h, s32 i);
u16 fn_80392D40(u8 **h, s32 i);
u16 fn_80392D74(u8 **h, s32 i);
u16 fn_80392DA8(u8 **h, s32 i);
u8 fn_80392DDC(u8 **h, s32 i);
s16 fn_80392FE8(u8 **h, s32 i);
s16 fn_8039301C(u8 **h, s32 i);
u8 fn_80393050(u8 **h, s32 i);
u8 fn_80393084(u8 **h, s32 i);
u8 fn_80393434(u8 **h, s32 i);
f32 fn_80393468(u8 **h, s32 i);
f32 fn_8039349C(u8 **h, s32 i);
u8 fn_803934D0(u8 **h, s32 i);
f32 fn_80393504(u8 **h, s32 i);
f32 fn_80393538(u8 **h, s32 i);
f32 fn_8039356C(u8 **h, s32 i);
f32 fn_803935A0(u8 **h, s32 i);
f32 fn_803935D4(u8 **h, s32 i);
f32 fn_80393608(u8 **h, s32 i);
f32 fn_8039363C(u8 **h, s32 i);
f32 fn_80393670(u8 **h, s32 i);
f32 fn_803936A4(u8 **h, s32 i);
f32 fn_803936D8(u8 **h, s32 i);
f32 fn_8039370C(u8 **h, s32 i);
u8 fn_80393918(u8 **h, s32 i);
s16 fn_8039394C(u8 **h, s32 i);
u8 fn_80393980(u8 **h, s32 i);
u8 fn_803939B4(u8 **h, s32 i);
u8 fn_80393A40(u8 **h, s32 i);
u8 fn_80393B20(u8 **h, s32 i);
u8 fn_80393C00(u8 **h, s32 i);
u8 fn_80393CE0(u8 **h, s32 i);
u8 fn_80393DC0(u8 **h, s32 i);
u32 fn_803951F8(u8 **h, s32 i);
u32 fn_80395230(u8 **h, s32 i);
u32 fn_80395268(u8 **h, s32 i);
u32 fn_803952A0(u8 **h, s32 i);
u32 fn_803952D8(u8 **h, s32 i);
u32 fn_80395310(u8 **h, s32 i);
u32 fn_80395348(u8 **h, s32 i);
u32 fn_80395380(u8 **h, s32 i);
u32 fn_803953B8(u8 **h, s32 i);
u32 fn_803953F0(u8 **h, s32 i);
u32 fn_80395428(u8 **h, s32 i);
u32 fn_8039545C(u8 **h, s32 i);
u32 fn_80395490(u8 **h, s32 i);
u32 fn_803954C8(u8 **h, s32 i);
u32 fn_803954FC(u8 **h, s32 i);
u32 fn_80395530(u8 **h, s32 i);
u32 fn_80395568(u8 **h, s32 i);
u32 fn_8039559C(u8 **h, s32 i);
u32 fn_803955D0(u8 **h, s32 i);
u32 fn_80395608(u8 **h, s32 i);
u32 fn_8039563C(u8 **h, s32 i);
u32 fn_80395670(u8 **h, s32 i);
u32 fn_803956A8(u8 **h, s32 i);
u32 fn_803956DC(u8 **h, s32 i);
u32 fn_80395710(u8 **h, s32 i);
u32 fn_80395748(u8 **h, s32 i);
u16 fn_80395780(u8 **h, s32 i);
u16 fn_803957B4(u8 **h, s32 i);
u16 fn_803957E8(u8 **h, s32 i);
u16 fn_80395AA4(u8 **h, s32 i);
u16 fn_80395AD8(u8 **h, s32 i);
u16 fn_80395B0C(u8 **h, s32 i);
u32 fn_80395E00(u8 **h, s32 i);
u32 fn_80395E38(u8 **h, s32 i);
u32 fn_80395E70(u8 **h, s32 i);
u32 fn_80395EA4(u8 **h, s32 i);
u32 fn_80395ED8(u8 **h, s32 i);
u32 fn_80395F0C(u8 **h, s32 i);
u16 fn_803963A4(u8 **h, s32 i);
u8 fn_803966B8(u8 **h, s32 i);
u32 fn_803966EC(u8 **h, s32 i);
u32 fn_80396720(u8 **h, s32 i);
u8 fn_8039678C(u8 **h, s32 i);
u16 fn_80396A2C(u8 **h, s32 i);
u16 fn_80396A60(u8 **h, s32 i);
u32 fn_80396D00(u8 **h, s32 i);
u32 fn_80396D34(u8 **h, s32 i);
u32 fn_80396D68(u8 **h, s32 i);
u32 fn_80396D9C(u8 **h, s32 i);
u32 fn_80396DD0(u8 **h, s32 i);
u32 fn_80396E04(u8 **h, s32 i);
u32 fn_80396E38(u8 **h, s32 i);
u32 fn_80396E6C(u8 **h, s32 i);
u32 fn_8039710C(u8 **h, s32 i);
u32 fn_80397140(u8 **h, s32 i);
u32 fn_80397174(u8 **h, s32 i);
u32 fn_803971A8(u8 **h, s32 i);
u32 fn_803971DC(u8 **h, s32 i);
u32 fn_80397210(u8 **h, s32 i);
u32 fn_80397244(u8 **h, s32 i);
u8 fn_80397278(u8 **h, s32 i);
f32 fn_803972AC(u8 **h, s32 i);
f32 fn_803972E0(u8 **h, s32 i);
u32 fn_80397314(u8 **h, s32 i);
u16 fn_803975B4(u8 **h, s32 i);
u8 fn_8039763C(u8 **h, s32 i);
u16 fn_803978DC(u8 **h, s32 i);
u16 fn_80397910(u8 **h, s32 i);
u16 fn_80397944(u8 **h, s32 i);
u16 fn_80397978(u8 **h, s32 i);
u16 fn_803979AC(u8 **h, s32 i);
u16 fn_803979E0(u8 **h, s32 i);
u32 fn_80397A14(u8 **h, s32 i);
u32 fn_80397A4C(u8 **h, s32 i);
u32 fn_80397A84(u8 **h, s32 i);
u32 fn_80397ABC(u8 **h, s32 i);
u32 fn_80397AF4(u8 **h, s32 i);
u32 fn_80397B2C(u8 **h, s32 i);
u32 fn_80397B64(u8 **h, s32 i);
u32 fn_80397B9C(u8 **h, s32 i);
u32 fn_80397BD4(u8 **h, s32 i);
u16 fn_80397E78(u8 **h, s32 i);
u8 fn_80397EAC(u8 **h, s32 i);
u8 fn_80397FE0(u8 **h, s32 i);
u16 fn_80398068(u8 **h, s32 i);
u8 fn_8039809C(u8 **h, s32 i);
u8 fn_80398284(u8 **h, s32 i);
u8 fn_803982B8(u8 **h, s32 i);
u16 fn_80398340(u8 **h, s32 i);
u32 fn_803985E0(u8 **h, s32 i);
u32 fn_80398614(u8 **h, s32 i);
u32 fn_80398648(u8 **h, s32 i);
u32 fn_8039867C(u8 **h, s32 i);
u16 fn_80398938(u8 **h, s32 i);
u8 fn_8039896C(u8 **h, s32 i);
u16 fn_80398C28(u8 **h, s32 i);
u16 fn_80398C5C(u8 **h, s32 i);
u16 fn_80398C90(u8 **h, s32 i);
u16 fn_80398CC4(u8 **h, s32 i);
u16 fn_80398F80(u8 **h, s32 i);
u8 fn_80398FB4(u8 **h, s32 i);
u8 fn_80398FE8(u8 **h, s32 i);
u16 fn_8039901C(u8 **h, s32 i);
u8 fn_80399578(u8 **h, s32 i);
u32 fn_80399818(u8 **h, s32 i);
u32 fn_8039984C(u8 **h, s32 i);
u32 fn_80399880(u8 **h, s32 i);
u32 fn_803998B4(u8 **h, s32 i);
u32 fn_803998E8(u8 **h, s32 i);
u32 fn_8039991C(u8 **h, s32 i);
u8 fn_80399950(u8 **h, s32 i);
u8 fn_80399984(u8 **h, s32 i);
f32 fn_803999B8(u8 **h, s32 i);
u8 fn_80399F30(u8 **h, s32 i);
}

namespace nw4r {
namespace ut {
struct List;
void *List_GetNth(const List *pList, u16 n);
} // namespace ut
} // namespace nw4r

struct DataHdr {
    u32 magic;
    u32 ver;
    u32 off8;
    u32 offC;
    u32 off10;
    u32 off14;
    u32 relocs;
    u32 nrelocs;
    u32 off20;
    u32 pad24;
    u32 pad28;
    u16 refcnt;
    u16 relocated;
};

static inline void RelocTbl(u32 *r, u32 n, u32 base) {
    while (n-- != 0) {
        u32 off = *r;
        r++;
        *(u32 *)(base + off) += base;
    }
}

static inline void RelocTbl2(u32 base, u32 *r, u32 n) {
    while (n-- != 0) {
        *(u32 *)(base + *r) += base;
        r++;
    }
}

static inline void RelocTbl3(u32 n, u32 *r, u32 base) {
    for (; n != 0; n--) {
        *(u32 *)(*r + base) += base;
        r++;
    }
}

extern "C" {
s32 fn_8038F6A0(DataHdr **h, DataHdr *d);
DataHdr **fn_8038F600(DataHdr **h, DataHdr *d);
DataHdr **fn_8038F640(DataHdr **h, s32 del);
s32 fn_8038F940(DataHdr **h, DataHdr *d);
s32 fn_8038FB78(DataHdr **h, DataHdr *d);
s32 fn_803901C0(DataHdr **h, DataHdr *d);
s32 fn_80390494(DataHdr **h, DataHdr *d);
s32 fn_80390750(DataHdr **h, DataHdr *d);
s32 fn_80390A60(DataHdr **h, DataHdr *d);
s32 fn_80390FB0(DataHdr **h, DataHdr *d);
s32 fn_80391488(DataHdr **h, DataHdr *d);
s32 fn_803916C0(DataHdr **h, DataHdr *d);
s32 fn_803920D0(DataHdr **h, DataHdr *d);
s32 fn_80392394(DataHdr **h, DataHdr *d);
s32 fn_80392654(DataHdr **h, DataHdr *d);
s32 fn_8039296C(DataHdr **h, DataHdr *d);
s32 fn_80392E50(DataHdr **h, DataHdr *d);
s32 fn_803930F8(DataHdr **h, DataHdr *d);
s32 fn_8039329C(DataHdr **h, DataHdr *d);
s32 fn_80393780(DataHdr **h, DataHdr *d);
s32 fn_80393E88(DataHdr **h, DataHdr *d);
s32 fn_8039410C(DataHdr **h, DataHdr *d);
s32 fn_80394390(DataHdr **h, DataHdr *d);
s32 fn_80394614(DataHdr **h, DataHdr *d);
s32 fn_80394898(DataHdr **h, DataHdr *d);
s32 fn_80394B1C(DataHdr **h, DataHdr *d);
s32 fn_80394DA0(DataHdr **h, DataHdr *d);
s32 fn_8039502C(DataHdr **h, DataHdr *d);
s32 fn_803958BC(DataHdr **h, DataHdr *d);
s32 fn_80395C18(DataHdr **h, DataHdr *d);
s32 fn_803961D8(DataHdr **h, DataHdr *d);
s32 fn_803964D0(DataHdr **h, DataHdr *d);
s32 fn_80396860(DataHdr **h, DataHdr *d);
s32 fn_80396B34(DataHdr **h, DataHdr *d);
s32 fn_80396F40(DataHdr **h, DataHdr *d);
s32 fn_803973E8(DataHdr **h, DataHdr *d);
s32 fn_80397710(DataHdr **h, DataHdr *d);
s32 fn_80397CAC(DataHdr **h, DataHdr *d);
s32 fn_80398414(DataHdr **h, DataHdr *d);
s32 fn_80398750(DataHdr **h, DataHdr *d);
s32 fn_80398A40(DataHdr **h, DataHdr *d);
s32 fn_80398D98(DataHdr **h, DataHdr *d);
s32 fn_80399358(DataHdr **h, DataHdr *d);
s32 fn_8039964C(DataHdr **h, DataHdr *d);
s32 fn_80399A8C(DataHdr **h, DataHdr *d);
s32 fn_80399D48(DataHdr **h, DataHdr *d);
DataHdr **fn_8038F8A0(DataHdr **h, DataHdr *d);
DataHdr **fn_8038F8E0(DataHdr **h, s32 del);
DataHdr **fn_8038FAD8(DataHdr **h, DataHdr *d);
DataHdr **fn_8038FB18(DataHdr **h, s32 del);
u8 fn_80390098(u8 **h, s32 i, u32 j);
DataHdr **fn_80390120(DataHdr **h, DataHdr *d);
DataHdr **fn_80390160(DataHdr **h, s32 del);
DataHdr **fn_803903F4(DataHdr **h, DataHdr *d);
DataHdr **fn_80390434(DataHdr **h, s32 del);
DataHdr **fn_803906B0(DataHdr **h, DataHdr *d);
DataHdr **fn_803906F0(DataHdr **h, s32 del);
DataHdr **fn_803909C0(DataHdr **h, DataHdr *d);
DataHdr **fn_80390A00(DataHdr **h, s32 del);
u32 fn_80390C2C(u8 **h);
u16 fn_80390E84(u8 **h, s32 i, u32 j);
DataHdr **fn_80390F10(DataHdr **h, DataHdr *d);
DataHdr **fn_80390F50(DataHdr **h, s32 del);
u32 fn_8039117C(u8 **h);
u8 fn_80391270(u8 **h, s32 i, u32 j);
u8 fn_803912C4(u8 **h, s32 i, u32 j);
DataHdr **fn_803913E8(DataHdr **h, DataHdr *d);
DataHdr **fn_80391428(DataHdr **h, s32 del);
DataHdr **fn_80391620(DataHdr **h, DataHdr *d);
DataHdr **fn_80391660(DataHdr **h, s32 del);
DataHdr **fn_80392030(DataHdr **h, DataHdr *d);
DataHdr **fn_80392070(DataHdr **h, s32 del);
DataHdr **fn_803922F4(DataHdr **h, DataHdr *d);
DataHdr **fn_80392334(DataHdr **h, s32 del);
DataHdr **fn_803925B4(DataHdr **h, DataHdr *d);
DataHdr **fn_803925F4(DataHdr **h, s32 del);
u8 fn_80392820(u8 **h, s32 i, u32 j);
DataHdr **fn_803928CC(DataHdr **h, DataHdr *d);
DataHdr **fn_8039290C(DataHdr **h, s32 del);
DataHdr **fn_80392E10(DataHdr **h, DataHdr *d);
DataHdr **fn_803930B8(DataHdr **h, DataHdr *d);
DataHdr **fn_8039325C(DataHdr **h, DataHdr *d);
DataHdr **fn_80393740(DataHdr **h, DataHdr *d);
s16 fn_803939E8(u8 **h, s32 i, u32 j);
u8 fn_80393A74(u8 **h, s32 i, u32 j);
s16 fn_80393AC8(u8 **h, s32 i, u32 j);
u8 fn_80393B54(u8 **h, s32 i, u32 j);
s16 fn_80393BA8(u8 **h, s32 i, u32 j);
u8 fn_80393C34(u8 **h, s32 i, u32 j);
s16 fn_80393C88(u8 **h, s32 i, u32 j);
u8 fn_80393D14(u8 **h, s32 i, u32 j);
s16 fn_80393D68(u8 **h, s32 i, u32 j);
u8 fn_80393DF4(u8 **h, s32 i, u32 j);
DataHdr **fn_80393E48(DataHdr **h, DataHdr *d);
s16 fn_80394074(u8 **h, s32 i, u32 j);
DataHdr **fn_803940CC(DataHdr **h, DataHdr *d);
s16 fn_803942F8(u8 **h, s32 i, u32 j);
DataHdr **fn_80394350(DataHdr **h, DataHdr *d);
s16 fn_8039457C(u8 **h, s32 i, u32 j);
DataHdr **fn_803945D4(DataHdr **h, DataHdr *d);
s16 fn_80394800(u8 **h, s32 i, u32 j);
DataHdr **fn_80394858(DataHdr **h, DataHdr *d);
s16 fn_80394A84(u8 **h, s32 i, u32 j);
DataHdr **fn_80394ADC(DataHdr **h, DataHdr *d);
s16 fn_80394D08(u8 **h, s32 i, u32 j);
DataHdr **fn_80394D60(DataHdr **h, DataHdr *d);
DataHdr **fn_80394F8C(DataHdr **h, DataHdr *d);
DataHdr **fn_80394FCC(DataHdr **h, s32 del);
DataHdr **fn_8039581C(DataHdr **h, DataHdr *d);
DataHdr **fn_8039585C(DataHdr **h, s32 del);
u32 fn_80395A88(u8 **h);
DataHdr **fn_80395B78(DataHdr **h, DataHdr *d);
DataHdr **fn_80395BB8(DataHdr **h, s32 del);
u32 fn_80395DE4(u8 **h);
u8 fn_80395F40(u8 **h, s32 i, u32 j);
u8 fn_80395F94(u8 **h, s32 i, u32 j);
u8 fn_80395FE8(u8 **h, s32 i, u32 j);
u8 fn_8039603C(u8 **h, s32 i, u32 j);
u8 fn_80396090(u8 **h, s32 i, u32 j);
u8 fn_803960E4(u8 **h, s32 i, u32 j);
DataHdr **fn_80396138(DataHdr **h, DataHdr *d);
DataHdr **fn_80396178(DataHdr **h, s32 del);
u16 fn_803963D8(u8 **h, s32 i, u32 j);
DataHdr **fn_80396430(DataHdr **h, DataHdr *d);
DataHdr **fn_80396470(DataHdr **h, s32 del);
u32 fn_8039669C(u8 **h);
DataHdr **fn_803967C0(DataHdr **h, DataHdr *d);
DataHdr **fn_80396800(DataHdr **h, s32 del);
DataHdr **fn_80396A94(DataHdr **h, DataHdr *d);
DataHdr **fn_80396AD4(DataHdr **h, s32 del);
DataHdr **fn_80396EA0(DataHdr **h, DataHdr *d);
DataHdr **fn_80396EE0(DataHdr **h, s32 del);
DataHdr **fn_80397348(DataHdr **h, DataHdr *d);
DataHdr **fn_80397388(DataHdr **h, s32 del);
u8 fn_803975E8(u8 **h, s32 i, u32 j);
DataHdr **fn_80397670(DataHdr **h, DataHdr *d);
DataHdr **fn_803976B0(DataHdr **h, s32 del);
DataHdr **fn_80397C0C(DataHdr **h, DataHdr *d);
DataHdr **fn_80397C4C(DataHdr **h, s32 del);
u8 fn_80397EE0(u8 **h, s32 i, u32 j);
u16 fn_80397F34(u8 **h, s32 i, u32 j);
u8 fn_80397F8C(u8 **h, s32 i, u32 j);
u8 fn_80398014(u8 **h, s32 i, u32 j);
u8 fn_803980D0(u8 **h, s32 i, u32 j);
u32 fn_8039817C(u8 **h, s32 i, u32 j);
u32 fn_803981D4(u8 **h, s32 i, u32 j);
u32 fn_8039822C(u8 **h, s32 i, u32 j);
u8 fn_803982EC(u8 **h, s32 i, u32 j);
DataHdr **fn_80398374(DataHdr **h, DataHdr *d);
DataHdr **fn_803983B4(DataHdr **h, s32 del);
DataHdr **fn_803986B0(DataHdr **h, DataHdr *d);
DataHdr **fn_803986F0(DataHdr **h, s32 del);
u32 fn_8039891C(u8 **h);
DataHdr **fn_803989A0(DataHdr **h, DataHdr *d);
DataHdr **fn_803989E0(DataHdr **h, s32 del);
u32 fn_80398C0C(u8 **h);
DataHdr **fn_80398CF8(DataHdr **h, DataHdr *d);
DataHdr **fn_80398D38(DataHdr **h, s32 del);
u32 fn_80398F64(u8 **h);
u16 fn_80399050(u8 **h, s32 i, u32 j);
u16 fn_803990A8(u8 **h, s32 i, u32 j);
u16 fn_80399100(u8 **h, s32 i, u32 j);
u16 fn_80399158(u8 **h, s32 i, u32 j);
u16 fn_803991B0(u8 **h, s32 i, u32 j);
u16 fn_80399208(u8 **h, s32 i, u32 j);
u16 fn_80399260(u8 **h, s32 i, u32 j);
DataHdr **fn_803992B8(DataHdr **h, DataHdr *d);
DataHdr **fn_803992F8(DataHdr **h, s32 del);
DataHdr **fn_803995AC(DataHdr **h, DataHdr *d);
DataHdr **fn_803995EC(DataHdr **h, s32 del);
DataHdr **fn_803999EC(DataHdr **h, DataHdr *d);
DataHdr **fn_80399A2C(DataHdr **h, s32 del);
DataHdr **fn_80399CA8(DataHdr **h, DataHdr *d);
DataHdr **fn_80399CE8(DataHdr **h, s32 del);
u32 fn_80399F14(u8 **h);
void fn_8016E0A0(void *ptr);
void fn_803AF5F0(u8 *a, u32 b, u32 c, void *d, u32 e);
void *fn_8016DF70(u32 a, u32 b);
s16 fn_80394020(u8 **h, s32 i, u32 j);
s16 fn_803942A4(u8 **h, s32 i, u32 j);
s16 fn_80394528(u8 **h, s32 i, u32 j);
s16 fn_803947AC(u8 **h, s32 i, u32 j);
s16 fn_80394A30(u8 **h, s32 i, u32 j);
s16 fn_80394CB4(u8 **h, s32 i, u32 j);
s16 fn_80394F38(u8 **h, s32 i, u32 j);
void fn_803A61FC(u8 *a, u8 *b);
void fn_803A6234(u8 *a, u8 *b);
void fn_803A626C(u8 *a, u8 *b);
void fn_803A62A4(u8 *a, u8 *b);
void fn_803A62DC(u8 *a, u8 *b);
void fn_803A6368(u8 *a, u8 *b);
void fn_803A63A0(u8 *a, u8 *b);
void fn_803A63D8(u8 *a, u8 *b);
void fn_803A640C(u8 *a, u8 *b);
void fn_803A6444(u8 *a, u8 *b);
void fn_803A647C(u8 *a, u8 *b);
void fn_803A6508(u8 *a, u8 *b);
void fn_803A6540(u8 *a, u8 *b);
void fn_803A6578(u8 *a, u8 *b);
void fn_803A65B0(u8 *a, u8 *b);
void fn_803A65E8(u8 *a, u8 *b);
void fn_803A6620(u8 *a, u8 *b);
void fn_803A6658(u8 *a, u8 *b);
void fn_803A6690(u8 *a, u8 *b);
void fn_803A6738(u8 *a, u8 *b);
void fn_803A6770(u8 *a, u8 *b);
void fn_803A67A8(u8 *a, u8 *b);
void fn_803A67E0(u8 *a, u8 *b);
void fn_803A6818(u8 *a, u8 *b);
void fn_803A684C(u8 *a, u8 *b);
void fn_803A6884(u8 *a, u8 *b);
void fn_803A68BC(u8 *a, u8 *b);
void fn_803A68F4(u8 *a, u8 *b);
void fn_803A692C(u8 *a, u8 *b);
void fn_803A6964(u8 *a, u8 *b);
void fn_803A6998(u8 *a, u8 *b);
void fn_803A69D0(u8 *a, u8 *b);
void fn_803A6A04(u8 *a, u8 *b);
void fn_803A6A3C(u8 *a, u8 *b);
void fn_803A6D0C(u8 *a, u8 *b);
void fn_803A6D44(u8 *a, u8 *b);
void fn_803A6E30(u8 *a, u8 *b);
void fn_803A6E68(u8 *a, u8 *b);
void fn_803A703C(u8 *a, u8 *b);
void fn_803A7070(u8 *a, u8 *b);
void fn_803A70A8(u8 *a, u8 *b);
void fn_803A70DC(u8 *a, u8 *b);
void fn_803A7110(u8 *a, u8 *b);
void fn_803A7144(u8 *a, u8 *b);
void fn_803A717C(u8 *a, u8 *b);
void fn_803A71B0(u8 *a, u8 *b);
void fn_803A71E8(u8 *a, u8 *b);
void fn_803A7220(u8 *a, u8 *b);
void fn_803AADCC(u8 *a, u8 *b);
extern MEMAllocator *lbl_8063E80C;
extern const f32 lbl_80642FC4;
void fn_803A3078(u8 *p);
void fn_803A2E70(u8 *p, u32 a);
void fn_803A5F58(u8 *p, u32 a);
u32 fn_803A60BC(u8 *p, u32 a);
void fn_8039A3F4(void);
void fn_803A5D64(Unk803A5C30 *p);
void *fn_8039A068(u32 size);
void fn_8039A074(void *p);
void fn_8039A3E8(u32 a);
u8 fn_803A3D34(u8 *p, s32 i);
void fn_803A3D6C(u8 *p, s32 i, u8 v);
u8 fn_803A4C6C(u8 *p);
void fn_803A53F4(u8 *p);
void fn_803A5404(u8 *p);
void fn_803A5514(u8 *p);
void fn_803A575C(u8 *p);
struct BF_3_2_3 {
    u8 a : 3;
    u8 b : 2;
    u8 c : 3;
};

void fn_803A53E0(u8 *p);
}
struct VObj {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18(u8 *a);
};

extern "C" {
extern u8 lbl_80472EF0[];
extern u8 lbl_806405B0[4];
extern u32 lbl_806405A8;
struct U8Pair {
    u8 a;
    u8 b;
};

void fn_803A57D4(void *p);
void fn_803A36B8(u8 *p);
void fn_803A58C8(s32 *p);
u32 fn_803A6070(u8 *p, s32 i);
s32 fn_8039A3C8(void);
void fn_803A37FC(u8 *p);
void fn_803A3D44(u8 *p);
void fn_803A44C0(u8 *o, u8 *b);
void fn_803A5888(s32 i, s32 a);
u8 fn_803A58A8(s32 *p);
void fn_8039DE00(OSAlarm *alarm, OSContext *context);
void fn_803a6138(u8 *a, u8 *b);
}
struct VObj2 {
    virtual void v00();
    virtual void v01(u8 *a);
};

extern "C" {
extern const char *lbl_8063E808;
extern MEMAllocator lbl_8063CEC8;
extern u8 *lbl_806405B8;
void fn_8039B474(u8 *p);
void fn_803A357C(u8 *p);
void WPADControlMotor(s32 ch, u32 cmd);
s32 WPADControlSpeaker(s32 ch, u32 cmd, void *cb);
void fn_803A5D9C(s32 a, s32 b);
void fn_803A5E90(s32 a, s32 b);
void fn_8039A22C(void);
void fn_803A3EA4(u8 *p);
u32 fn_803A3F9C(u8 *p, u32 x);
void fn_803A4D68(u8 *p, VObj2 *o);
void fn_8039DEEC(s32 a, s32 b);
void fn_803A4174(u8 *p, u32 m, f32 *v);
void fn_803A5B48(void);
void fn_803A5D6C(OSAlarm *alarm, OSContext *context);
void fn_803A5E60(OSAlarm *alarm, OSContext *context);
u32 fn_803A608C(u8 *p, s32 i, s32 v);
void fn_8039A4EC(void);
void fn_80395B40(u8 **h, s32 i, u16 v);
void fn_80396754(u8 **h, s32 i, u32 v);
void fn_803A37C4(u8 *p, s32 m, f32 a, f32 b, f32 c);
void fn_803A6BA4(u8 *a, u8 *b);
void fn_803A6D7C(u8 *a, u8 *b);
void fn_803A7000(u8 *a, u8 *b);
void fn_803A6DB8(u8 *a, u8 *b);
void fn_803A6DF4(u8 *a, u8 *b);
void fn_803A6F88(u8 *a, u8 *b);
void fn_803A6FC4(u8 *a, u8 *b);
void fn_803A73DC(u8 *a, u8 *b);
u8 *fn_8039B238(u8 *p, s32 del);
u8 *fn_803A36D4(u8 *p, s32 del);
u8 *fn_803A4440(u8 *p, s32 del);
u8 *fn_803A4480(u8 *p, s32 del);
extern Unk8048CE28 lbl_8048CE28;
extern u16 lbl_804732E8[];
void fn_8039BD7C(u8 *p, u32 a);
s32 fn_8039A258(u32 a);
void fn_803a6160(u8 *a, u8 *b, s32 c);
u16 fn_803AF3F0(u32 v);
u8 fn_80390660(u8 **h, s32 i, u32 j);
u16 fn_8039229C(u8 **h, s32 i, u32 j);
u32 fn_80392560(u8 **h, s32 i, u32 j);
u16 fn_80392878(u8 **h, s32 i, u32 j);
u32 fn_80398128(u8 **h, s32 i, u32 j);
u16 fn_80399524(u8 **h, s32 i, u32 j);
u8 fn_80399C58(u8 **h, s32 i, u32 j);
u32 fn_80399F64(u8 **h, s32 i, u32 j);
u32 fn_80399FB8(u8 **h, s32 i, u32 j);
u32 fn_8039A010(u8 **h, s32 i, u32 j);
void WPADSetConnectCallback(s32 ch, void *cb);
void WPADSetExtensionCallback(s32 ch, void *cb);
void fn_803A61AC(u8 *a, u8 *b);
struct Inner18 {
    u32 w[6];
};

void fn_803A5208(s32 *p);
void fn_803A6314(u8 *a, u8 *b);
void fn_803A64B0(u8 *a, u8 *b);
void *memset(void *p, int c, unsigned long n);
void fn_803B2784(u8 *a, u32 b, void *c, u32 d, u8 *e);
void fn_803A6BE0(u8 *a, u8 *b);
u32 fn_803A54B4(s32 *p, s32 v);
u8 *fn_803A60D8(u8 *a, u8 *b);
struct BF_2700 {
    u32 pad0 : 20;
    u32 sel : 1;
    u32 who : 2;
    u32 rest : 9;
};

void fn_803A5770(s32 *p);
struct BF_344 {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
    u32 rest : 23;
};
}
struct VObj3 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
};

extern "C" {
s32 WPADIsSpeakerEnabled(s32 ch);
extern u8 *lbl_8063D070[];
void fn_803A3E3C(u8 *p);
void fn_803A41A4(u8 *p);
void fn_803A420C(u8 *p);
void fn_803A4FC0(OSAlarm *alarm, OSContext *context);
void fn_803A66C8(u8 *a, u8 *b);
extern u8 lbl_8063CED8[];
void fn_80379514(u32 a);
void fn_803A5524(u32 a);
void fn_8016E2E4(u32 a);
void fn_803A6EA0(u8 *a, u8 *b);
void fn_803A6F14(u8 *a, u8 *b);
void fn_8017CED8(u8 *a);
s32 WPADGetInfoAsync(s32 ch, void *info, void *cb);
extern OSAlarm lbl_8063CEF0[];
extern OSAlarm lbl_8063CFB0[];
void fn_8037A9EC(u8 *p);
s32 fn_803A5804(s32 *p, void *info);
u8 *fn_803A50E8(u8 *p, s32 del);
void fn_803A9E68(u8 *a, u8 *m);
extern void (*lbl_80405178[])(u8 *, u8 *);
extern Unk8048CDE8 lbl_8048CDE8;
void fn_8016FA4C(u32 command, Unk8048CDE8 *args);
static inline s32 SelIdx(u8 *p, s32 i) {
    return i;
}

void fn_803A4274(u8 *p, u8 *arg);
u8 *fn_803A476C(u8 *p, u32 key);
struct BF_2DC8 {
    u32 hi : 18;
    u32 k : 3;
    u32 lo : 11;
};

extern u8 lbl_80473058[];
Unk803A5C30 *fn_803A5C30(Unk803A5C30 *p, s32 del);
struct BF_1C4 {
    u32 a : 10;
    u32 y : 2;
    u32 x : 3;
    u32 rest : 17;
};

u32 fn_803DA0C0(TrainerInfo *trInfo);                        // TrainerInfo_ID
u32 fn_803DA0C8(TrainerInfo *trInfo);                        // TrainerInfo_Gender
const u16 *fn_803DA0BC(TrainerInfo *trInfo);                 // TrainerInfo_Name
BOOL fn_803DECAC(const u16 *str1, const u16 *str2, u32 len); // CharCode_CompareNumChars
struct BF_1C8 {
    u32 t : 2;
    u32 u : 2;
    u32 rest : 28;
};

struct BF_1C4b {
    u32 a : 15;
    u32 y : 2;
    u32 x : 3;
    u32 rest : 12;
};

struct BF_1C4c {
    u32 a : 2;
    u32 x : 3;
    u32 b : 2;
    u32 y : 3;
    u32 rest : 22;
};

struct BF_2DC8b {
    u32 t : 3;
    u32 rest : 29;
};

struct BF_2DCC {
    u32 hi : 23;
    u32 k : 4;
    u32 lo : 5;
};
}
