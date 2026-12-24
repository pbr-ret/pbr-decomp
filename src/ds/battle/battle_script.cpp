#include "ds/battle/battle_script.hpp"

#include ".unsorted/8016A25C.hpp"
#include ".unsorted/8016E2B8.hpp"
#include ".unsorted/8016EFCC.hpp"
#include ".unsorted/8017E954.hpp"
#include ".unsorted/8039A068.hpp"
#include ".unsorted/803DEEA4.hpp"
#include "ds/DSbridge.hpp"
#include "ds/battle/battle_common.hpp"
#include "ds/battle/battle_constants.hpp"
#include "ds/battle/battle_context.hpp"
#include "ds/battle/battle_controller.hpp"
#include "ds/battle/battle_controller_player.hpp"
#include "ds/battle/battle_io_command.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/battle/battle_strings.hpp"
#include "ds/battle/battle_system.hpp"
#include "ds/constants/abilities.hpp"
#include "ds/constants/items.hpp"
#include "ds/constants/moves.hpp"
#include "ds/constants/species.hpp"
#include "ds/constants/types.hpp"
#include "ds/move_table.hpp"
#include "ds/party.hpp"
#include "ds/pokemon.hpp"
#include "ds/trainer_data.hpp"
#include "ds/trainer_info.hpp"

#include "common.hpp"

typedef BOOL (*BtlCmd)(BattleSystem *battleSys, BattleContext *battleCtx);

// size: 0x20
struct BattleMessageParams {
    /* 0x0 */ int id;
    /* 0x4 */ int tags;
    /* 0x8 */ int params[6];
};

static BOOL BtlCmd_PlayEncounterAnimation(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_SetPokemonEncounter(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PokemonSlideIn(BattleSystem *battleSys, BattleContext *battleCtx);
static void fn_803C98DC(u8 battler, BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PokemonSendOut(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_RecallPokemon(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_DeletePokemon(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_SetTrainerEncounter(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_ThrowPokeball(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TrainerSlideOut(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TrainerSlideIn(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_BackgroundSlideIn(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_HealthBoxSlideIn(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_HealthBoxSlideInDelay(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_HealthBoxSlideOut(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_Wait(BattleSystem *battleSys, BattleContext *battleCtx);
static void BattleScript_CalcMoveDamage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcDamage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcMaxDamage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PrintAttackMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PrintMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PrintGlobalMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PrintBufferedMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_BufferMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_BufferLocalMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PlayMoveAnimation(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PlayMoveAnimationOnMons(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_FlickerMon(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_UpdateHealthBarValue(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_UpdateHealthBar(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryFaintMon(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PlayFaintAnimation(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_WaitButtonABTime(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PlaySound(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CompareVarToValue(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CompareMonDataToValue(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_FadeOutBattle(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_GoToSubscript(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_GoToEffectScript(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_GoToMoveScript(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcCrit(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcExpGain(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_StartGetExpTask(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_WaitGetExpTask(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_Dummy2A(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_ShowParty(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_WaitMonSelection(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_SwitchAndUpdateMon(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_GoToIfAnySwitches(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_StartCatchMonTask(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_WaitCatchMonTask(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_SetMultiHit(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_UpdateVar(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_ChangeStatStage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_UpdateMonData(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_ClearVolatileStatus(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_ToggleVanish(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckAbility(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_Random(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_UpdateVarFromVar(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_UpdateMonDataFromVar(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_GoTo(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_Call(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CallFromVar(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_SetMirrorMove(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_ResetAllStatChanges(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_LockMoveChoice(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_UnlockMoveChoice(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_SetHealthBoxStatusIcon(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PrintTrainerMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PayPrizeMoney(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PlayBattleAnimation(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PlayBattleAnimationOnMons(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PlayBattleAnimationFromVar(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PrintRecallMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PrintSendOutMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PrintEncounterMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PrintFirstSendOutMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PrintBufferedTrainerMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryConversion(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CompareVarToVar(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CompareMonDataToVar(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_AddPayDayMoney(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryLightScreen(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryReflect(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryMist(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryOHKOMove(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_DivideVarByValue(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_DivideVarByVar(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryMimic(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_Metronome(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryDisable(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_Counter(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_MirrorCoat(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryEncore(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryConversion2(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TrySketch(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TrySleepTalk(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcFlailPower(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TrySpite(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryPartyStatusRefresh(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryStealItem(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryProtection(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TrySubstitute(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryWhirlwind(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_Transform(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TrySpikes(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckSpikes(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryPerishSong(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_GetMonBySpeedOrder(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_GoToIfValidMon(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_EndOfTurnWeatherEffect(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcRolloutPower(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcFuryCutterPower(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryAttract(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TrySafeguard(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_Present(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcMagnitudePower(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryReplaceFaintedMon(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_RapidSpin(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_WeatherHPRecovery(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcHiddenPowerParams(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CopyStatStages(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryFutureSight(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckMoveHit(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryTeleport(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_BeatUp(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_FollowMe(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryHelpingHand(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TrySwapItems(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryWish(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryAssist(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TrySetMagicCoat(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_MagicCoat(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcRevengePowerMul(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryBreakScreens(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryYawn(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryKnockOff(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcHPFalloffPower(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryImprison(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryGrudge(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TrySnatch(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcWeightBasedPower(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcWeatherBallParams(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryPursuit(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_ApplyTypeEffectiveness(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_IfTurnFlag(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_SetTurnFlag(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcGyroBallPower(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryMetalBurst(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcPaybackPower(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcTrumpCardPower(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcWringOutPower(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryMeFirst(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryCopycat(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcPunishmentPower(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TrySuckerPunch(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckSideCondition(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryFeint(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckCanShareStatus(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryLastResort(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryToxicSpikes(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckToxicSpikes(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckIgnorableAbility(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_IfSameSide(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_GenerateEndOfBattleItem(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TrickRoom(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_IfMovedThisTurn(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckItemHoldEffect(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_GetItemHoldEffect(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_GetItemEffectParam(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryCamouflage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_GetTerrainMove(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_GetTerrainSecondaryEffect(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CalcNaturalGiftParams(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryPluck(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryFling(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_YesNoMenu(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_WaitYesNoResult(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_ChoosePokemonMenu(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_WaitPokemonMenuResult(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_SetLinkBattleResult(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckStealthRock(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckEffectActivation(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckChatterActivation(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_GetCurrentMoveData(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_SetMosaic(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_ChangeForm(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_SetBattleBackground(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_UseBagItem(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryEscape(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_ShowBattleStartPartyGauge(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_HideBattleStartPartyGauge(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_ShowPartyGauge(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_HidePartyGauge(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_LoadPartyGaugeGraphics(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_FreePartyGaugeGraphics(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_IncrementGameRecord(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_RestoreSprite(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TriggerAbilityOnHit(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_SpriteToOAM(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_OAMToSprite(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckBlackOut(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_BoostRandomStatBy2(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_RemoveItem(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryRecycle(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TriggerHeldItemOnHit(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PrintBattleResultMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PrintEscapeMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PrintForfeitMessage(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckHoldOnWith1HP(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TryRestoreStatusOnSwitch(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckSubstitute(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckIgnoreWeather(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_SetRandomTarget(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_TriggerHeldItemOnPivotMove(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_RefreshSprite(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PlayMoveHitSound(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_PlayBGM(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_CheckSafariGameDone(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL BtlCmd_End(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL fn_803D6B78(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL fn_803D6BE0(BattleSystem *battleSys, BattleContext *battleCtx);
static BOOL fn_803D6C14(BattleSystem *battleSys, BattleContext *battleCtx);
static int BattleScript_Read(BattleContext *battleCtx);
static void *BattleScript_VarAddress(BattleSystem *battleSys, BattleContext *battleCtx, int var);
static void BattleScript_GetExpTask(Unk8063D230 *task, void *inData);
static void BattleScript_CatchMonTask(Unk8063D230 *task, void *inData);
static int BattleScript_Battler(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn);
static void BattleMessageParams_Make(BattleContext *battleCtx, BattleMessageParams *msgParams);
static void BattleMessage_Make(BattleSystem *battleSys,
                               BattleContext *battleCtx,
                               BattleMessageParams *msgParams,
                               BattleMessage *msg);
static int BattleMessage_NameTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn);
static int BattleMessage_MoveTag(BattleContext *battleCtx, int battlerIn);
static int BattleMessage_ItemTag(BattleContext *battleCtx, int battlerIn);
static int BattleMessage_NumTag(BattleContext *battleCtx, int battlerIn);
static int BattleMessage_TypeTag(BattleContext *battleCtx, int battlerIn);
static int BattleMessage_AbilityTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn);
static int BattleMessage_StatTag(BattleContext *battleCtx, int battlerIn);
static int BattleMessage_StatusTag(BattleContext *battleCtx, int battlerIn);

/* 0x804056D8 */ static const BtlCmd sBattleCommands[] = {
    BtlCmd_PlayEncounterAnimation,
    BtlCmd_SetPokemonEncounter,
    BtlCmd_PokemonSlideIn,
    BtlCmd_PokemonSendOut,
    BtlCmd_RecallPokemon,
    BtlCmd_DeletePokemon,
    BtlCmd_SetTrainerEncounter,
    BtlCmd_ThrowPokeball,
    BtlCmd_TrainerSlideOut,
    BtlCmd_TrainerSlideIn,
    BtlCmd_BackgroundSlideIn,
    BtlCmd_HealthBoxSlideIn,
    BtlCmd_HealthBoxSlideInDelay,
    BtlCmd_HealthBoxSlideOut,
    BtlCmd_Wait,
    BtlCmd_CalcDamage,
    BtlCmd_CalcMaxDamage,
    BtlCmd_PrintAttackMessage,
    BtlCmd_PrintMessage,
    BtlCmd_PrintGlobalMessage,
    BtlCmd_PrintBufferedMessage,
    BtlCmd_BufferMessage,
    BtlCmd_BufferLocalMessage,
    BtlCmd_PlayMoveAnimation,
    BtlCmd_PlayMoveAnimationOnMons,
    BtlCmd_FlickerMon,
    BtlCmd_UpdateHealthBarValue,
    BtlCmd_UpdateHealthBar,
    BtlCmd_TryFaintMon,
    BtlCmd_PlayFaintAnimation,
    BtlCmd_WaitButtonABTime,
    BtlCmd_PlaySound,
    BtlCmd_CompareVarToValue,
    BtlCmd_CompareMonDataToValue,
    BtlCmd_FadeOutBattle,
    BtlCmd_GoToSubscript,
    BtlCmd_GoToEffectScript,
    BtlCmd_GoToMoveScript,
    BtlCmd_CalcCrit,
    BtlCmd_CalcExpGain,
    BtlCmd_StartGetExpTask,
    BtlCmd_WaitGetExpTask,
    BtlCmd_Dummy2A,
    BtlCmd_ShowParty,
    BtlCmd_WaitMonSelection,
    BtlCmd_SwitchAndUpdateMon,
    BtlCmd_GoToIfAnySwitches,
    BtlCmd_StartCatchMonTask,
    BtlCmd_WaitCatchMonTask,
    BtlCmd_SetMultiHit,
    BtlCmd_UpdateVar,
    BtlCmd_ChangeStatStage,
    BtlCmd_UpdateMonData,
    BtlCmd_ClearVolatileStatus,
    BtlCmd_ToggleVanish,
    BtlCmd_CheckAbility,
    BtlCmd_Random,
    BtlCmd_UpdateVarFromVar,
    BtlCmd_UpdateMonDataFromVar,
    BtlCmd_GoTo,
    BtlCmd_Call,
    BtlCmd_CallFromVar,
    BtlCmd_SetMirrorMove,
    BtlCmd_ResetAllStatChanges,
    BtlCmd_LockMoveChoice,
    BtlCmd_UnlockMoveChoice,
    BtlCmd_SetHealthBoxStatusIcon,
    BtlCmd_PrintTrainerMessage,
    BtlCmd_PayPrizeMoney,
    BtlCmd_PlayBattleAnimation,
    BtlCmd_PlayBattleAnimationOnMons,
    BtlCmd_PlayBattleAnimationFromVar,
    BtlCmd_PrintRecallMessage,
    BtlCmd_PrintSendOutMessage,
    BtlCmd_PrintEncounterMessage,
    BtlCmd_PrintFirstSendOutMessage,
    BtlCmd_PrintBufferedTrainerMessage,
    BtlCmd_TryConversion,
    BtlCmd_CompareVarToVar,
    BtlCmd_CompareMonDataToVar,
    BtlCmd_AddPayDayMoney,
    BtlCmd_TryLightScreen,
    BtlCmd_TryReflect,
    BtlCmd_TryMist,
    BtlCmd_TryOHKOMove,
    BtlCmd_DivideVarByValue,
    BtlCmd_DivideVarByVar,
    BtlCmd_TryMimic,
    BtlCmd_Metronome,
    BtlCmd_TryDisable,
    BtlCmd_Counter,
    BtlCmd_MirrorCoat,
    BtlCmd_TryEncore,
    BtlCmd_TryConversion2,
    BtlCmd_TrySketch,
    BtlCmd_TrySleepTalk,
    BtlCmd_CalcFlailPower,
    BtlCmd_TrySpite,
    BtlCmd_TryPartyStatusRefresh,
    BtlCmd_TryStealItem,
    BtlCmd_TryProtection,
    BtlCmd_TrySubstitute,
    BtlCmd_TryWhirlwind,
    BtlCmd_Transform,
    BtlCmd_TrySpikes,
    BtlCmd_CheckSpikes,
    BtlCmd_TryPerishSong,
    BtlCmd_GetMonBySpeedOrder,
    BtlCmd_GoToIfValidMon,
    BtlCmd_EndOfTurnWeatherEffect,
    BtlCmd_CalcRolloutPower,
    BtlCmd_CalcFuryCutterPower,
    BtlCmd_TryAttract,
    BtlCmd_TrySafeguard,
    BtlCmd_Present,
    BtlCmd_CalcMagnitudePower,
    BtlCmd_TryReplaceFaintedMon,
    BtlCmd_RapidSpin,
    BtlCmd_WeatherHPRecovery,
    BtlCmd_CalcHiddenPowerParams,
    BtlCmd_CopyStatStages,
    BtlCmd_TryFutureSight,
    BtlCmd_CheckMoveHit,
    BtlCmd_TryTeleport,
    BtlCmd_BeatUp,
    BtlCmd_FollowMe,
    BtlCmd_TryHelpingHand,
    BtlCmd_TrySwapItems,
    BtlCmd_TryWish,
    BtlCmd_TryAssist,
    BtlCmd_TrySetMagicCoat,
    BtlCmd_MagicCoat,
    BtlCmd_CalcRevengePowerMul,
    BtlCmd_TryBreakScreens,
    BtlCmd_TryYawn,
    BtlCmd_TryKnockOff,
    BtlCmd_CalcHPFalloffPower,
    BtlCmd_TryImprison,
    BtlCmd_TryGrudge,
    BtlCmd_TrySnatch,
    BtlCmd_CalcWeightBasedPower,
    BtlCmd_CalcWeatherBallParams,
    BtlCmd_TryPursuit,
    BtlCmd_ApplyTypeEffectiveness,
    BtlCmd_IfTurnFlag,
    BtlCmd_SetTurnFlag,
    BtlCmd_CalcGyroBallPower,
    BtlCmd_TryMetalBurst,
    BtlCmd_CalcPaybackPower,
    BtlCmd_CalcTrumpCardPower,
    BtlCmd_CalcWringOutPower,
    BtlCmd_TryMeFirst,
    BtlCmd_TryCopycat,
    BtlCmd_CalcPunishmentPower,
    BtlCmd_TrySuckerPunch,
    BtlCmd_CheckSideCondition,
    BtlCmd_TryFeint,
    BtlCmd_CheckCanShareStatus,
    BtlCmd_TryLastResort,
    BtlCmd_TryToxicSpikes,
    BtlCmd_CheckToxicSpikes,
    BtlCmd_CheckIgnorableAbility,
    BtlCmd_IfSameSide,
    BtlCmd_GenerateEndOfBattleItem,
    BtlCmd_TrickRoom,
    BtlCmd_IfMovedThisTurn,
    BtlCmd_CheckItemHoldEffect,
    BtlCmd_GetItemHoldEffect,
    BtlCmd_GetItemEffectParam,
    BtlCmd_TryCamouflage,
    BtlCmd_GetTerrainMove,
    BtlCmd_GetTerrainSecondaryEffect,
    BtlCmd_CalcNaturalGiftParams,
    BtlCmd_TryPluck,
    BtlCmd_TryFling,
    BtlCmd_YesNoMenu,
    BtlCmd_WaitYesNoResult,
    BtlCmd_ChoosePokemonMenu,
    BtlCmd_WaitPokemonMenuResult,
    BtlCmd_SetLinkBattleResult,
    BtlCmd_CheckStealthRock,
    BtlCmd_CheckEffectActivation,
    BtlCmd_CheckChatterActivation,
    BtlCmd_GetCurrentMoveData,
    BtlCmd_SetMosaic,
    BtlCmd_ChangeForm,
    BtlCmd_SetBattleBackground,
    BtlCmd_UseBagItem,
    BtlCmd_TryEscape,
    BtlCmd_ShowBattleStartPartyGauge,
    BtlCmd_HideBattleStartPartyGauge,
    BtlCmd_ShowPartyGauge,
    BtlCmd_HidePartyGauge,
    BtlCmd_LoadPartyGaugeGraphics,
    BtlCmd_FreePartyGaugeGraphics,
    BtlCmd_IncrementGameRecord,
    BtlCmd_RestoreSprite,
    BtlCmd_TriggerAbilityOnHit,
    BtlCmd_SpriteToOAM,
    BtlCmd_OAMToSprite,
    BtlCmd_CheckBlackOut,
    BtlCmd_BoostRandomStatBy2,
    BtlCmd_RemoveItem,
    BtlCmd_TryRecycle,
    BtlCmd_TriggerHeldItemOnHit,
    BtlCmd_PrintBattleResultMessage,
    BtlCmd_PrintEscapeMessage,
    BtlCmd_PrintForfeitMessage,
    BtlCmd_CheckHoldOnWith1HP,
    BtlCmd_TryRestoreStatusOnSwitch,
    BtlCmd_CheckSubstitute,
    BtlCmd_CheckIgnoreWeather,
    BtlCmd_SetRandomTarget,
    BtlCmd_TriggerHeldItemOnPivotMove,
    BtlCmd_RefreshSprite,
    BtlCmd_PlayMoveHitSound,
    BtlCmd_PlayBGM,
    BtlCmd_CheckSafariGameDone,
    BtlCmd_End,
    fn_803D6B78,
    fn_803D6BE0,
    fn_803D6C14,
};

static inline void BattleScript_Iter(BattleContext *battleCtx, int i) {
    battleCtx->scriptCursor += i;
}

BOOL BattleScript_Exec(BattleSystem *battleSys, BattleContext *battleCtx) {
    return sBattleCommands[battleCtx->battleScript[battleCtx->scriptCursor]](battleSys, battleCtx);
}

static inline void BattleAI_SetAbility(BattleContext *battleCtx, u8 battler, u8 ability) {
    battleCtx->aiContext.battlerAbilities[battler] = ability;
}

static BOOL BtlCmd_PlayEncounterAnimation(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BattleController_EmitSetupBattleUI(battleSys, 0);

    return FALSE;
}

static BOOL BtlCmd_SetPokemonEncounter(BattleSystem *battleSys, BattleContext *battleCtx) {
    int i;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    BattlerData *battlerData;

    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);

    switch (battlerIn) {
        default:
        case BTLSCR_ALL_BATTLERS:
            for (i = 0; i < maxBattlers; i++) {
                BattleController_EmitSetEncounter(battleSys, i);
                BattleSystem_DexFlagSeen(battleSys, i);
            }
            break;
        case BTLSCR_PLAYER: break;
        case BTLSCR_ENEMY:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if (battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) {
                    BattleController_EmitSetEncounter(battleSys, i);
                    BattleSystem_DexFlagSeen(battleSys, i);
                }
            }
            break;
    }

    return FALSE;
}

static BOOL BtlCmd_PokemonSlideIn(BattleSystem *battleSys, BattleContext *battleCtx) {
    int i;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    BattlerData *battlerData;

    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);

    switch (battlerIn) {
        default:
        case BTLSCR_ALL_BATTLERS:
            for (i = 0; i < maxBattlers; i++) {
                BattleController_EmitShowEncounter(battleSys, i);
                BattleSystem_DexFlagSeen(battleSys, i);
            }
            break;
        case BTLSCR_PLAYER:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                    BattleController_EmitShowEncounter(battleSys, i);
                    BattleSystem_DexFlagSeen(battleSys, i);
                }
            }

            BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_1);
            BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_2);
            break;
        case BTLSCR_ENEMY:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if (battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) {
                    BattleSystem_ClearSideExpGain(battleCtx, i);
                    BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, i);
                    BattleController_EmitShowEncounter(battleSys, i);
                    BattleSystem_DexFlagSeen(battleSys, i);
                }
            }
            break;
        case BTLSCR_ATTACKER:
            battlerData = BattleSystem_GetBattlerData(battleSys, battleCtx->attacker);

            if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_1);
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_2);
            } else {
                BattleSystem_ClearSideExpGain(battleCtx, battleCtx->attacker);
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, battleCtx->attacker);
            }

            BattleSystem_DexFlagSeen(battleSys, battleCtx->attacker);
            BattleController_EmitShowEncounter(battleSys, battleCtx->attacker);
            break;
        case BTLSCR_DEFENDER:
            battlerData = BattleSystem_GetBattlerData(battleSys, battleCtx->defender);

            if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_1);
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_2);
            } else {
                BattleSystem_ClearSideExpGain(battleCtx, battleCtx->defender);
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, battleCtx->defender);
            }

            BattleSystem_DexFlagSeen(battleSys, battleCtx->defender);
            BattleController_EmitShowEncounter(battleSys, battleCtx->defender);
            break;
        case BTLSCR_SWITCHED_MON:
            battlerData = BattleSystem_GetBattlerData(battleSys, battleCtx->switchedMon);

            if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_1);
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_2);
            } else {
                BattleSystem_ClearSideExpGain(battleCtx, battleCtx->switchedMon);
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, battleCtx->switchedMon);
            }

            BattleSystem_DexFlagSeen(battleSys, battleCtx->switchedMon);
            BattleController_EmitShowEncounter(battleSys, battleCtx->switchedMon);
            break;
    }

    return FALSE;
}

// TODO Command 0x18 of fn_8016FA4C: the Pokemon a battler sends out. Only BtlCmd_PokemonSendOut calls this.
static void fn_803C98DC(u8 battler, BattleSystem *battleSys, BattleContext *battleCtx) {
    u16 nickname[MON_NAME_LEN + 1];
    int partySlot = BattleContext_Get(battleSys, battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, battler);
    Pokemon *mon = BattleSystem_GetPartyPokemon(battleSys, battler, partySlot);

    lbl_8048CDE8.pokemon.battler = battler;
    lbl_8048CDE8.pokemon.species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    Pokemon_GetValue(mon, MON_DATA_NICKNAME, nickname);
    lbl_8048CDE8.pokemon.nickname = nickname;
    lbl_8048CDE8.pokemon.form = Pokemon_GetValue(mon, MON_DATA_FORM, NULL);
    lbl_8048CDE8.pokemon.isShiny = BoxPokemon_IsShiny(&mon->box) != 0;
    lbl_8048CDE8.pokemon._14 = Pokemon_GetValue(mon, MON_DATA_GENDER, NULL) != 0;
    lbl_8048CDE8.pokemon.personality = Pokemon_GetValue(mon, MON_DATA_PERSONALITY, NULL);
    lbl_8048CDE8.pokemon.friendship = Pokemon_GetValue(mon, MON_DATA_FRIENDSHIP, NULL);
    lbl_8048CDE8.pokemon.curHP = Pokemon_GetValue(mon, MON_DATA_HP, NULL);
    lbl_8048CDE8.pokemon.pokeball = Pokemon_GetValue(mon, MON_DATA_POKEBALL, NULL);
    lbl_8048CDE8.pokemon.status = Pokemon_GetValue(mon, MON_DATA_STATUS, NULL);
    lbl_8048CDE8.pokemon.partySlot = partySlot;
    lbl_8048CDE8.pokemon.ability = Pokemon_GetValue(mon, MON_DATA_ABILITY, NULL);

    if (battleCtx->scriptFile == BATTLE_SUBSCRIPT_SWITCH_POKEMON ||
        battleCtx->scriptFile == BATTLE_SUBSCRIPT_FORCE_TARGET_TO_SWITCH_OR_FLEE ||
        (battleCtx->battleStatusMask & SYSCTL_BATON_PASS)) {
        lbl_8048CDE8.pokemon._34 = TRUE;
    } else {
        lbl_8048CDE8.pokemon._34 = FALSE;
    }

    fn_8016FA4C(0x18, &lbl_8048CDE8);
}

static BOOL BtlCmd_PokemonSendOut(BattleSystem *battleSys, BattleContext *battleCtx) {
    int i;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    BattlerData *battlerData;

    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);

    switch (battlerIn) {
        default:
        case BTLSCR_ALL_BATTLERS:
            for (i = 0; i < maxBattlers; i++) {
                BattleController_EmitShowPokemon(battleSys, i, 0, 0);
                BattleSystem_DexFlagSeen(battleSys, i);
                fn_803C98DC(i, battleSys, battleCtx);
            }
            break;
        case BTLSCR_PLAYER:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                    BattleController_EmitShowPokemon(battleSys, i, 0, 0);
                    BattleSystem_DexFlagSeen(battleSys, i);
                    fn_803C98DC(i, battleSys, battleCtx);
                }
            }

            BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_1);
            BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_2);
            break;
        case BTLSCR_ENEMY:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if (battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) {
                    BattleSystem_ClearSideExpGain(battleCtx, i);
                    BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, i);
                    BattleController_EmitShowPokemon(battleSys, i, 0, 0);
                    BattleSystem_DexFlagSeen(battleSys, i);
                    fn_803C98DC(i, battleSys, battleCtx);
                }
            }
            break;
        case BTLSCR_ATTACKER:
            battlerData = BattleSystem_GetBattlerData(battleSys, battleCtx->attacker);

            if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_1);
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_2);
            } else {
                BattleSystem_ClearSideExpGain(battleCtx, battleCtx->attacker);
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, battleCtx->attacker);
            }

            BattleSystem_DexFlagSeen(battleSys, battleCtx->attacker);
            BattleController_EmitShowPokemon(battleSys, battleCtx->attacker, 0, 0);
            fn_803C98DC(battleCtx->attacker, battleSys, battleCtx);
            break;
        case BTLSCR_DEFENDER:
            battlerData = BattleSystem_GetBattlerData(battleSys, battleCtx->defender);

            if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_1);
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_2);
            } else {
                BattleSystem_ClearSideExpGain(battleCtx, battleCtx->defender);
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, battleCtx->defender);
            }

            BattleSystem_DexFlagSeen(battleSys, battleCtx->defender);
            BattleController_EmitShowPokemon(battleSys, battleCtx->defender, 0, 0);
            fn_803C98DC(battleCtx->defender, battleSys, battleCtx);
            break;
        case BTLSCR_SWITCHED_MON:
            battlerData = BattleSystem_GetBattlerData(battleSys, battleCtx->switchedMon);

            if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_1);
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, BATTLER_ENEMY_2);
            } else {
                BattleSystem_ClearSideExpGain(battleCtx, battleCtx->switchedMon);
                BattleSystem_FlagBattlerExpGain(battleSys, battleCtx, battleCtx->switchedMon);
            }

            BattleSystem_DexFlagSeen(battleSys, battleCtx->switchedMon);
            BattleController_EmitShowPokemon(battleSys, battleCtx->switchedMon, 0, 0);
            fn_803C98DC(battleCtx->switchedMon, battleSys, battleCtx);
            break;
    }

    fn_8016E2E4(2);

    return FALSE;
}

static BOOL BtlCmd_RecallPokemon(BattleSystem *battleSys, BattleContext *battleCtx) {
    int i;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    BattlerData *battlerData;

    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);

    switch (battlerIn) {
        case BTLSCR_ALL_BATTLERS:
            for (i = 0; i < maxBattlers; i++) {
                BattleController_EmitReturnPokemon(battleSys, battleCtx, i);
            }
            break;
        case BTLSCR_PLAYER:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                    BattleController_EmitReturnPokemon(battleSys, battleCtx, i);
                }
            }
            break;
        case BTLSCR_ENEMY:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) &&
                    (battleCtx->battlersSwitchingMask & FlagIndex(i)) == FALSE) {
                    BattleController_EmitReturnPokemon(battleSys, battleCtx, i);
                }
            }
            break;
        default:
            i = BattleScript_Battler(battleSys, battleCtx, battlerIn);
            BattleController_EmitReturnPokemon(battleSys, battleCtx, i);
            break;
    }

    return FALSE;
}

static BOOL BtlCmd_DeletePokemon(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);
    int battler = BattleScript_Battler(battleSys, battleCtx, battlerIn);

    BattleController_EmitDeletePokemon(battleSys, battler);

    return FALSE;
}

static BOOL BtlCmd_SetTrainerEncounter(BattleSystem *battleSys, BattleContext *battleCtx) {
    int i;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    BattlerData *battlerData;

    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);

    switch (battlerIn) {
        default:
        case BTLSCR_ALL_BATTLERS:
            if (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_TAG) {
                for (i = 0; i < maxBattlers; i++) {
                    battlerData = BattleSystem_GetBattlerData(battleSys, i);

                    if (battlerData->battlerType != BATTLER_TYPE_PLAYER_SIDE_SLOT_2) {
                        BattleController_EmitSetTrainerEncounter(battleSys, i);
                    }
                }
            } else {
                for (i = 0; i < maxBattlers; i++) {
                    if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_2vs2) == FALSE &&
                        (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES) && i > 1) {
                        break;
                    }

                    BattleController_EmitSetTrainerEncounter(battleSys, i);
                }
            }
            break;
        case BTLSCR_PLAYER:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                    BattleController_EmitSetTrainerEncounter(battleSys, i);

                    if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_2vs2) == FALSE &&
                        (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES)) {
                        break;
                    }
                }
            }
            break;
        case BTLSCR_ENEMY:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if (battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) {
                    BattleController_EmitSetTrainerEncounter(battleSys, i);

                    if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_2vs2) == FALSE &&
                        (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_TAG) == FALSE &&
                        (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES)) {
                        break;
                    }
                }
            }
            break;
    }

    return FALSE;
}

static BOOL BtlCmd_ThrowPokeball(BattleSystem *battleSys, BattleContext *battleCtx) {
    int i;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    BattlerData *battlerData;

    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);
    int ballTypeIn = BattleScript_Read(battleCtx);

    switch (battlerIn) {
        default:
        case BTLSCR_ALL_BATTLERS:
            for (i = 0; i < maxBattlers; i++) {
                if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_2vs2) == FALSE &&
                    (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES) && i > 1) {
                    break;
                }

                BattleController_EmitThrowTrainerBall(battleSys, i, ballTypeIn);
            }
            break;
        case BTLSCR_PLAYER:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                    BattleController_EmitThrowTrainerBall(battleSys, i, ballTypeIn);

                    if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_2vs2) == FALSE &&
                        (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES)) {
                        break;
                    }
                }
            }
            break;
        case BTLSCR_ENEMY:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if (battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) {
                    BattleController_EmitThrowTrainerBall(battleSys, i, ballTypeIn);

                    if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_2vs2) == FALSE &&
                        (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_TAG) == FALSE &&
                        (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES)) {
                        break;
                    }
                }
            }
            break;
    }

    return FALSE;
}

static BOOL BtlCmd_TrainerSlideOut(BattleSystem *battleSys, BattleContext *battleCtx) {
    int i;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    BattlerData *battlerData;

    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);

    switch (battlerIn) {
        default:
        case BTLSCR_ALL_BATTLERS:
            for (i = 0; i < maxBattlers; i++) {
                if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_2vs2) == FALSE &&
                    (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES) && i > 1) {
                    break;
                }

                BattleController_EmitSlideTrainerOut(battleSys, i);
            }
            break;
        case BTLSCR_PLAYER:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                    BattleController_EmitSlideTrainerOut(battleSys, i);

                    if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_2vs2) == FALSE &&
                        (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES)) {
                        break;
                    }
                }
            }
            break;
        case BTLSCR_ENEMY:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if (battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) {
                    BattleController_EmitSlideTrainerOut(battleSys, i);

                    if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_2vs2) == FALSE &&
                        (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_TAG) == FALSE &&
                        (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES)) {
                        break;
                    }
                }
            }
            break;
        case BTLSCR_PLAYER_SLOT_1:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if (battlerData->battlerType == BATTLER_TYPE_SOLO_PLAYER ||
                    battlerData->battlerType == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
                    BattleController_EmitSlideTrainerOut(battleSys, i);
                    break;
                }
            }
            break;
        case BTLSCR_ENEMY_SLOT_1:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if (battlerData->battlerType == BATTLER_TYPE_SOLO_ENEMY ||
                    battlerData->battlerType == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
                    BattleController_EmitSlideTrainerOut(battleSys, i);
                    break;
                }
            }
            break;
        case BTLSCR_PLAYER_SLOT_2:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if (battlerData->battlerType == BATTLER_TYPE_PLAYER_SIDE_SLOT_2) {
                    BattleController_EmitSlideTrainerOut(battleSys, i);
                    break;
                }
            }
            break;
        case BTLSCR_ENEMY_SLOT_2:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if (battlerData->battlerType == BATTLER_TYPE_ENEMY_SIDE_SLOT_2) {
                    BattleController_EmitSlideTrainerOut(battleSys, i);
                    break;
                }
            }
            break;
    }

    return FALSE;
}

static BOOL BtlCmd_TrainerSlideIn(BattleSystem *battleSys, BattleContext *battleCtx) {
    int i;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    BattlerData *battlerData;

    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);
    int posIn = BattleScript_Read(battleCtx);

    switch (battlerIn) {
        default:
        case BTLSCR_ALL_BATTLERS:
            for (i = 0; i < maxBattlers; i++) {
                if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES) && i > 1) {
                    break;
                }

                BattleController_EmitSlideTrainerIn(battleSys, i, posIn);
            }
            break;
        case BTLSCR_PLAYER:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                    BattleController_EmitSlideTrainerIn(battleSys, i, posIn);

                    if (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES) {
                        break;
                    }
                }
            }
            break;
        case BTLSCR_ENEMY:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if (battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) {
                    BattleController_EmitSlideTrainerIn(battleSys, i, posIn);

                    if (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES) {
                        break;
                    }
                }
            }
            break;
        case BTLSCR_PLAYER_SLOT_1:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if (battlerData->battlerType == BATTLER_TYPE_SOLO_PLAYER ||
                    battlerData->battlerType == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
                    BattleController_EmitSlideTrainerIn(battleSys, i, posIn);
                    break;
                }
            }
            break;
        case BTLSCR_ENEMY_SLOT_1:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if (battlerData->battlerType == BATTLER_TYPE_SOLO_ENEMY ||
                    battlerData->battlerType == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
                    BattleController_EmitSlideTrainerIn(battleSys, i, posIn);
                    break;
                }
            }
            break;
        case BTLSCR_PLAYER_SLOT_2:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if (battlerData->battlerType == BATTLER_TYPE_PLAYER_SIDE_SLOT_2) {
                    BattleController_EmitSlideTrainerIn(battleSys, i, posIn);
                    break;
                }
            }
            break;
        case BTLSCR_ENEMY_SLOT_2:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);

                if (battlerData->battlerType == BATTLER_TYPE_ENEMY_SIDE_SLOT_2) {
                    BattleController_EmitSlideTrainerIn(battleSys, i, posIn);
                    break;
                }
            }
            break;
    }

    return FALSE;
}

static BOOL BtlCmd_BackgroundSlideIn(BattleSystem *battleSys, BattleContext *battleCtx) {
    int i;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

    BattleScript_Iter(battleCtx, 1);

    for (i = 0; i < maxBattlers; i++) {
        BattleController_EmitSlideInPanel(battleSys, i);
    }

    return FALSE;
}

static BOOL BtlCmd_HealthBoxSlideIn(BattleSystem *battleSys, BattleContext *battleCtx) {
    int i;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    BattlerData *battlerData;

    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);

    switch (battlerIn) {
        case BTLSCR_ALL_BATTLERS:
            for (i = 0; i < maxBattlers; i++) {
                BattleController_EmitSlideHealthBoxIn(battleSys, battleCtx, i, 0);
            }
            break;
        case BTLSCR_PLAYER:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                    BattleController_EmitSlideHealthBoxIn(battleSys, battleCtx, i, 0);
                }
            }
            break;
        case BTLSCR_ENEMY:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if (battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) {
                    BattleController_EmitSlideHealthBoxIn(battleSys, battleCtx, i, 0);
                }
            }
            break;
        default:
            i = BattleScript_Battler(battleSys, battleCtx, battlerIn);
            BattleController_EmitSlideHealthBoxIn(battleSys, battleCtx, i, 0);
            break;
    }

    return FALSE;
}

static BOOL BtlCmd_HealthBoxSlideInDelay(BattleSystem *battleSys, BattleContext *battleCtx) {
    int i;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    BattlerData *battlerData;

    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);
    u8 wait = 0;

    switch (battlerIn) {
        case BTLSCR_ALL_BATTLERS:
            for (i = 0; i < maxBattlers; i++) {
                BattleController_EmitSlideHealthBoxIn(battleSys, battleCtx, i, 0);
            }
            break;
        case BTLSCR_PLAYER:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                    BattleController_EmitSlideHealthBoxIn(battleSys, battleCtx, i, wait);
                    wait += 4;
                }
            }
            break;
        case BTLSCR_ENEMY:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if (battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) {
                    BattleController_EmitSlideHealthBoxIn(battleSys, battleCtx, i, wait);
                    wait += 4;
                }
            }
            break;
        default:
            i = BattleScript_Battler(battleSys, battleCtx, battlerIn);
            BattleController_EmitSlideHealthBoxIn(battleSys, battleCtx, i, 0);
            break;
    }

    return FALSE;
}

static BOOL BtlCmd_HealthBoxSlideOut(BattleSystem *battleSys, BattleContext *battleCtx) {
    int i;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    BattlerData *battlerData;

    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);

    switch (battlerIn) {
        case BTLSCR_ALL_BATTLERS:
            for (i = 0; i < maxBattlers; i++) {
                BattleController_EmitSlideHealthBoxOut(battleSys, i);
            }
            break;
        case BTLSCR_PLAYER:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE &&
                    (battleCtx->battlersSwitchingMask & FlagIndex(i)) == FALSE) {
                    BattleController_EmitSlideHealthBoxOut(battleSys, i);
                }
            }
            break;
        case BTLSCR_ENEMY:
            for (i = 0; i < maxBattlers; i++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if (battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) {
                    BattleController_EmitSlideHealthBoxOut(battleSys, i);
                }
            }
            break;
        default:
            i = BattleScript_Battler(battleSys, battleCtx, battlerIn);
            BattleController_EmitSlideHealthBoxOut(battleSys, i);
            break;
    }

    return FALSE;
}

static BOOL BtlCmd_Wait(BattleSystem *battleSys, BattleContext *battleCtx) {
    if (BattleIO_QueueIsEmpty(battleCtx)) {
        BattleScript_Iter(battleCtx, 1);
    } else {
        BattleIO_UpdateTimeout(battleCtx);
    }

    return FALSE;
}

// Stores the damage of the current move in the battle context, with the bonuses of Life Orb, Metronome and Me First.
static void BattleScript_CalcMoveDamage(BattleSystem *battleSys, BattleContext *battleCtx) {
    int moveType;

    if (Battler_Ability(battleCtx, battleCtx->attacker) == ABILITY_NORMALIZE) {
        moveType = TYPE_NORMAL;
    } else if (battleCtx->moveType) {
        moveType = battleCtx->moveType;
    } else {
        moveType = CURRENT_MOVE_DATA.type;
    }

    battleCtx->damage = BattleSystem_CalcMoveDamage(
        battleSys,
        battleCtx,
        battleCtx->moveCur,
        battleCtx->sideConditionsMask[BattleSystem_GetBattlerSide(battleSys, battleCtx->defender)],
        battleCtx->fieldConditionsMask,
        battleCtx->movePower,
        moveType,
        battleCtx->attacker,
        battleCtx->defender,
        battleCtx->criticalMul);
    battleCtx->damage *= battleCtx->criticalMul;

    if (Battler_HeldItemEffect(battleCtx, battleCtx->attacker) == HOLD_EFFECT_HP_DRAIN_ON_ATK) {
        battleCtx->damage = battleCtx->damage *
                            (100 + Battler_HeldItemPower(battleCtx, battleCtx->attacker, ITEM_POWER_CHECK_ALL)) / 100;
    }

    if (Battler_HeldItemEffect(battleCtx, battleCtx->attacker) == HOLD_EFFECT_BOOST_REPEATED) {
        battleCtx->damage = battleCtx->damage * (10 + ATTACKING_MON.moveEffectsData.metronomeTurns) / 10;
    }

    if (ATTACKING_MON.moveEffectsData.meFirst) {
        if (battleCtx->meFirstTurnOrder == ATTACKING_MON.moveEffectsData.meFirstTurnNumber) {
            ATTACKING_MON.moveEffectsData.meFirstTurnNumber--;
        }

        if (battleCtx->meFirstTurnOrder - ATTACKING_MON.moveEffectsData.meFirstTurnNumber < 2) {
            battleCtx->damage = battleCtx->damage * 15 / 10;
        } else {
            ATTACKING_MON.moveEffectsData.meFirst = FALSE;
        }
    }
}

static BOOL BtlCmd_CalcDamage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    if (battleCtx->defender == BATTLER_NONE) {
        battleCtx->damage = 1;
    } else {
        BattleScript_CalcMoveDamage(battleSys, battleCtx);
        battleCtx->damage = BattleSystem_CalcDamageVariance(battleCtx, battleCtx->damage);
        battleCtx->damage *= -1;
    }

    return FALSE;
}

static BOOL BtlCmd_CalcMaxDamage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BattleScript_CalcMoveDamage(battleSys, battleCtx);
    battleCtx->damage *= -1;

    return FALSE;
}

static BOOL BtlCmd_PrintAttackMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    if ((battleCtx->battleStatusMask & SYSCTL_SKIP_ATTACK_MESSAGE) == FALSE) {
        BattleController_EmitPrintAttackMessage(battleSys, battleCtx);
        lbl_8048CE28.pendingCommand = 7;
        lbl_8048CE28._0C = battleCtx->attacker;
    }

    battleCtx->battleStatusMask |= SYSCTL_SKIP_ATTACK_MESSAGE;
    battleCtx->battleStatusMask2 |= SYSCTL_ATTACK_MESSAGE_SHOWN;

    return FALSE;
}

static BOOL BtlCmd_PrintMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleMessageParams msgParams;
    BattleMessage msg;

    BattleScript_Iter(battleCtx, 1);
    BattleMessageParams_Make(battleCtx, &msgParams);
    BattleMessage_Make(battleSys, battleCtx, &msgParams, &msg);
    BattleController_EmitPrintMessage(battleSys, battleCtx, &msg);

    if (lbl_8048CE28.pendingCommand == 0) {
        lbl_8048CE28.pendingCommand = 10;
    }

    return FALSE;
}

static BOOL BtlCmd_PrintGlobalMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleMessageParams msgParams;
    BattleMessage msg;

    BattleScript_Iter(battleCtx, 1);
    BattleMessageParams_Make(battleCtx, &msgParams);
    BattleMessage_Make(battleSys, battleCtx, &msgParams, &msg);
    msg.tags |= TAG_GLOBAL_MESSAGE;
    BattleController_EmitPrintMessage(battleSys, battleCtx, &msg);
    lbl_8048CE28.pendingCommand = 10;

    return FALSE;
}

static BOOL BtlCmd_PrintBufferedMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BattleController_EmitPrintMessage(battleSys, battleCtx, &battleCtx->msgBuffer);
    lbl_8048CE28.pendingCommand = 10;

    return FALSE;
}

static BOOL BtlCmd_BufferMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleMessageParams msgParams;

    BattleScript_Iter(battleCtx, 1);
    BattleMessageParams_Make(battleCtx, &msgParams);
    BattleMessage_Make(battleSys, battleCtx, &msgParams, &battleCtx->msgBuffer);

    return FALSE;
}

static BOOL BtlCmd_BufferLocalMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleMessageParams msgParams;
    BattleMessage msg;

    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);

    BattleMessageParams_Make(battleCtx, &msgParams);
    BattleMessage_Make(battleSys, battleCtx, &msgParams, &msg);
    msg.tags |= TAG_SIDE_LOCAL_MESSAGE;
    msg.battler = BattleScript_Battler(battleSys, battleCtx, battlerIn);
    BattleController_EmitPrintMessage(battleSys, battleCtx, &msg);
    lbl_8048CE28.pendingCommand = 10;

    return FALSE;
}

static BOOL BtlCmd_PlayMoveAnimation(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int moveSourceIn = BattleScript_Read(battleCtx);
    u16 move;

    if (moveSourceIn == BTLSCR_MSG_TEMP) {
        move = battleCtx->msgMoveTemp;
    } else {
        move = battleCtx->moveCur;
    }

    if (((battleCtx->battleStatusMask & SYSCTL_PLAYED_MOVE_ANIMATION) == FALSE &&
         BattleSystem_AreAnimationsOn(battleSys) == TRUE) ||
        move == MOVE_TRANSFORM) {
        battleCtx->battleStatusMask |= SYSCTL_PLAYED_MOVE_ANIMATION;
        BattleController_EmitPlayMoveAnimation(battleSys, battleCtx, move);

        // The target of the animation is a battler, or one of these codes for the moves that hit several
        int range = MoveTable_LoadParam(move, MOVEATTRIBUTE_RANGE);
        switch (range) {
            case RANGE_ALL_ADJACENT:          lbl_8048CDE8.args[0] = 0x200; break;
            case RANGE_ADJACENT_OPPONENTS:    lbl_8048CDE8.args[0] = 0x100; break;
            case RANGE_SINGLE_TARGET_SPECIAL: lbl_8048CDE8.args[0] = 0x300; break;
            default:
                if (battleCtx->moveCur == MOVE_CURSE) {
                    if (Move_IsGhostCurse(battleCtx, battleCtx->moveCur, battleCtx->attacker)) {
                        lbl_8048CDE8.args[0] = battleCtx->defender;
                    } else {
                        lbl_8048CDE8.args[0] = battleCtx->attacker;
                    }
                } else {
                    lbl_8048CDE8.args[0] = battleCtx->defender;
                }
                break;
        }

        lbl_8048CDE8.args[1] = battleCtx->multiHitCounter;
        lbl_8048CDE8.args[3] = lbl_8048CE28._20;

        if (battleCtx->battleStatusMask & SYSCTL_LAST_OF_MULTI_TURN) {
            lbl_8048CDE8.args[2] = TRUE;
        } else {
            lbl_8048CDE8.args[2] = FALSE;
        }

        fn_8016FA4C(0xC, &lbl_8048CDE8);
        fn_803C92C8(BattleSystem_GetBattleType(battleSys), battleCtx->attacker);

        for (u32 i = 0; i < MAX_BATTLERS; i++) {
            fn_8018273C(battleCtx->attacker, i, move);
        }
    }

    return FALSE;
}

static BOOL BtlCmd_PlayMoveAnimationOnMons(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int moveSourceIn = BattleScript_Read(battleCtx);
    int attackerIn = BattleScript_Read(battleCtx);
    int defenderIn = BattleScript_Read(battleCtx);
    u16 move;

    if (moveSourceIn == BTLSCR_MSG_TEMP) {
        move = battleCtx->msgMoveTemp;
    } else {
        move = battleCtx->moveCur;
    }

    u32 attacker = BattleScript_Battler(battleSys, battleCtx, attackerIn);
    u32 defender = BattleScript_Battler(battleSys, battleCtx, defenderIn);

    if (((battleCtx->battleStatusMask & SYSCTL_PLAYED_MOVE_ANIMATION) == FALSE &&
         BattleSystem_AreAnimationsOn(battleSys) == TRUE) ||
        move == MOVE_TRANSFORM) {
        battleCtx->battleStatusMask |= SYSCTL_PLAYED_MOVE_ANIMATION;
        BattleController_EmitPlayMoveAnimationA2D(battleSys, battleCtx, move, attacker, defender);
        lbl_8048CDE8.args[0] = defender;
        lbl_8048CDE8.args[1] = attacker;
        lbl_8048CDE8.args[2] = move;
        fn_8016FA4C(0x10, &lbl_8048CDE8);
    }

    return FALSE;
}

static BOOL BtlCmd_FlickerMon(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);
    int battler = BattleScript_Battler(battleSys, battleCtx, battlerIn);

    BattleController_EmitFlickerBattlerSprite(battleSys, battler, battleCtx->moveStatusFlags);

    return FALSE;
}

static BOOL BtlCmd_UpdateHealthBarValue(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);
    int battler = BattleScript_Battler(battleSys, battleCtx, battlerIn);

    // The hit damage is at most the current HP
    if (battleCtx->battleMons[battler].curHP + battleCtx->hpCalcTemp <= 0) {
        battleCtx->hitDamage = battleCtx->battleMons[battler].curHP * -1;
    } else {
        battleCtx->hitDamage = battleCtx->hpCalcTemp;
    }

    if (battleCtx->hitDamage < 0) {
        battleCtx->totalDamage[battler] += (battleCtx->hitDamage * -1);
    }

    battleCtx->battleMons[battler].curHP += battleCtx->hpCalcTemp;

    if (battleCtx->battleMons[battler].curHP < 0) {
        battleCtx->battleMons[battler].curHP = 0;
    } else if (battleCtx->battleMons[battler].curHP > battleCtx->battleMons[battler].maxHP) {
        battleCtx->battleMons[battler].curHP = battleCtx->battleMons[battler].maxHP;
    }

    BattleMon_CopyToParty(battleSys, battleCtx, battler);

    return FALSE;
}

// Whether the HP being updated is the recoil of a move: the UPDATE_HP subscript, called from a recoil subscript.
static inline BOOL BattleScript_IsRecoilDamage(BattleContext *battleCtx) {
    if (battleCtx->scriptNarc != NARC_BATTLE_SUB_SEQ) {
        return FALSE;
    }

    if (battleCtx->scriptFile != BATTLE_SUBSCRIPT_UPDATE_HP) {
        return FALSE;
    }

    if (battleCtx->scriptStackPointer == 0) {
        return FALSE;
    }

    int caller = battleCtx->scriptStackPointer - 1;
    int callerNarc = battleCtx->scriptStackNarc[caller];
    int callerFile = battleCtx->scriptStackFile[caller];

    if (callerNarc != NARC_BATTLE_SUB_SEQ) {
        return FALSE;
    }

    if (callerFile == BATTLE_SUBSCRIPT_STRUGGLE || callerFile == BATTLE_SUBSCRIPT_RECOIL_1_4 ||
        callerFile == BATTLE_SUBSCRIPT_RECOIL_1_3 || callerFile == BATTLE_SUBSCRIPT_RECOIL_1_2) {
        return TRUE;
    }

    return FALSE;
}

static BOOL BtlCmd_UpdateHealthBar(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);
    int battler = BattleScript_Battler(battleSys, battleCtx, battlerIn);

    BattleController_EmitUpdateHPGauge(battleSys, battleCtx, battler);

    if (battleCtx->hpCalcTemp != HP_CALC_INSTANT_ZERO) {
        lbl_8048CDE8.args[0] = battler;
        lbl_8048CDE8.args[1] = battleCtx->battleMons[battler].curHP;
        lbl_8048CDE8.args[2] = battleCtx->battleMons[battler].maxHP;

        // A change of 0 HP is shown as damage only for a hit or a recoil
        if (battleCtx->hpCalcTemp == 0 && (lbl_8048CE28._1C == 1 || BattleScript_IsRecoilDamage(battleCtx))) {
            lbl_8048CDE8.args[3] = -battleCtx->hpCalcTemp;
            fn_8016FA4C(0x11, &lbl_8048CDE8);
        } else if (battleCtx->hpCalcTemp >= 0) {
            lbl_8048CDE8.args[3] = battleCtx->hpCalcTemp;
            fn_8016FA4C(0x12, &lbl_8048CDE8);
        } else {
            lbl_8048CDE8.args[3] = -battleCtx->hpCalcTemp;
            fn_8016FA4C(0x11, &lbl_8048CDE8);
        }
    }

    lbl_8048CE28._1C = 0;

    return FALSE;
}

// Lowers the friendship of a fainted Pokemon of the player.
static inline void
BattleScript_UpdateFriendship(BattleSystem *battleSys, BattleContext *battleCtx, int faintingBattler) {
    Pokemon *mon;

    if (BattleSystem_GetBattlerSide(battleSys, faintingBattler)) {
        return;
    }

    u8 battler;
    if (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES) {
        battler = BattleSystem_GetBattlerOfType(battleSys, BATTLER_TYPE_ENEMY_SIDE_SLOT_1);
        u8 battler2 = BattleSystem_GetBattlerOfType(battleSys, BATTLER_TYPE_ENEMY_SIDE_SLOT_2);

        if (battleCtx->battleMons[battler2].level > battleCtx->battleMons[battler].level) {
            battler = battler2;
        }
    } else {
        battler = BattleSystem_GetBattlerOfType(battleSys, BATTLER_TYPE_SOLO_ENEMY);
    }

    mon = BattleSystem_GetPartyPokemon(battleSys, faintingBattler, battleCtx->selectedPartySlot[faintingBattler]);

    if (battleCtx->battleMons[battler].level > battleCtx->battleMons[faintingBattler].level) {
        if (battleCtx->battleMons[battler].level - battleCtx->battleMons[faintingBattler].level >= 30) {
            Pokemon_UpdateFriendship(mon,
                                     FRIENDSHIP_EVENT_BATTLE_FAINT_HIGH_LVL_DIFF,
                                     BattleSystem_GetMapHeader(battleSys));
        } else {
            Pokemon_UpdateFriendship(mon, FRIENDSHIP_EVENT_BATTLE_FAINT, BattleSystem_GetMapHeader(battleSys));
        }
    } else {
        Pokemon_UpdateFriendship(mon, FRIENDSHIP_EVENT_BATTLE_FAINT, BattleSystem_GetMapHeader(battleSys));
    }
}

static BOOL BtlCmd_TryFaintMon(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);
    int battler = BattleScript_Battler(battleSys, battleCtx, battlerIn);

    if (battleCtx->battleMons[battler].curHP == 0) {
        battleCtx->faintedMon = battler;
        battleCtx->battleStatusMask |= FlagIndex(battler) << SYSCTL_MON_FAINTED_SHIFT;
        battleCtx->totalFainted[battler]++;
        BattleScript_UpdateFriendship(battleSys, battleCtx, battler);
    }

    return FALSE;
}

static BOOL BtlCmd_PlayFaintAnimation(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BattleController_EmitPlayFaintingSequence(battleSys, battleCtx, battleCtx->faintedMon);
    battleCtx->battleStatusMask &= FLAG_NEGATE(FlagIndex(battleCtx->faintedMon) << SYSCTL_MON_FAINTED_SHIFT);
    battleCtx->battleStatusMask2 |= FlagIndex(battleCtx->faintedMon) << SYSCTL_PAYOUT_EXP_SHIFT;
    battleCtx->battlerActions[battleCtx->faintedMon][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_MOVE_END;
    BattleSystem_CleanupFaintedMon(battleSys, battleCtx, battleCtx->faintedMon);
    fn_8016E2E4(2);
    lbl_8048CDE8.args[0] = battleCtx->faintedMon;
    fn_8016FA4C(0xF, &lbl_8048CDE8);

    return FALSE;
}

// The number of frames is read but this game does not wait here.
static BOOL BtlCmd_WaitButtonABTime(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BattleScript_Read(battleCtx);
    battleCtx->waitCounter = 0;

    return FALSE;
}

static BOOL BtlCmd_PlaySound(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);
    int sdatID = BattleScript_Read(battleCtx);

    BattleController_EmitPlaySound(battleSys, battleCtx, sdatID, BattleScript_Battler(battleSys, battleCtx, battlerIn));

    return FALSE;
}

static BOOL BtlCmd_CompareVarToValue(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int op = BattleScript_Read(battleCtx);
    int srcVar = BattleScript_Read(battleCtx);
    int compareTo = BattleScript_Read(battleCtx);
    int jump = BattleScript_Read(battleCtx);
    int *data = (int *)BattleScript_VarAddress(battleSys, battleCtx, srcVar);

    switch (op) {
        case OPCODE_EQU:
            if (*data != compareTo) {
                jump = 0;
            }
            break;
        case OPCODE_NEQ:
            if (*data == compareTo) {
                jump = 0;
            }
            break;
        case OPCODE_GT:
            if (*data <= compareTo) {
                jump = 0;
            }
            break;
        case OPCODE_LTE:
            if (*data > compareTo) {
                jump = 0;
            }
            break;
        case OPCODE_FLAG_SET:
            if ((*data & compareTo) == FALSE) {
                jump = 0;
            }
            break;
        case OPCODE_FLAG_NOT:
            if (*data & compareTo) {
                jump = 0;
            }
            break;
        case OPCODE_AND:
            if ((*data & compareTo) != compareTo) {
                jump = 0;
            }
            break;
        default: fn_803D989C(TRUE, "\x95\x73\x90\xB3\x82\xC8\x92\xE8\x8B\x60\x82\xC5\x82\xB7\n"); break;
    }

    if (jump) {
        BattleScript_Iter(battleCtx, jump);
    }

    return FALSE;
}

static BOOL BtlCmd_CompareMonDataToValue(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int op = BattleScript_Read(battleCtx);
    int battlerIn = BattleScript_Read(battleCtx);
    int paramID = BattleScript_Read(battleCtx);
    int compareTo = BattleScript_Read(battleCtx);
    int jump = BattleScript_Read(battleCtx);
    int battler = BattleScript_Battler(battleSys, battleCtx, battlerIn);
    int data = BattleMon_Get(battleCtx, battler, (BattleMonParam)paramID, NULL);

    switch (op) {
        case OPCODE_EQU:
            if (data != compareTo) {
                jump = 0;
            }
            break;
        case OPCODE_NEQ:
            if (data == compareTo) {
                jump = 0;
            }
            break;
        case OPCODE_GT:
            if (data <= compareTo) {
                jump = 0;
            }
            break;
        case OPCODE_LTE:
            if (data > compareTo) {
                jump = 0;
            }
            break;
        case OPCODE_FLAG_SET:
            if ((data & compareTo) == FALSE) {
                jump = 0;
            }
            break;
        case OPCODE_FLAG_NOT:
            if (data & compareTo) {
                jump = 0;
            }
            break;
        case OPCODE_AND:
            if ((data & compareTo) != compareTo) {
                jump = 0;
            }
            break;
        default: fn_803D989C(TRUE, "\x95\x73\x90\xB3\x82\xC8\x92\xE8\x8B\x60\x82\xC5\x82\xB7\n"); break;
    }

    if (jump) {
        BattleScript_Iter(battleCtx, jump);
    }

    return FALSE;
}

static BOOL BtlCmd_FadeOutBattle(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BattleController_EmitFadeOut(battleSys);

    return FALSE;
}

static BOOL BtlCmd_GoToSubscript(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int subscript = BattleScript_Read(battleCtx);

    BattleSystem_LoadScript(battleCtx, NARC_BATTLE_SUB_SEQ, subscript);

    return FALSE;
}

static BOOL BtlCmd_GoToEffectScript(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BattleSystem_LoadScript(battleCtx, NARC_INDEX_BATTLE__SKILL__BE_SEQ, CURRENT_MOVE_DATA.effect);

    return FALSE;
}

static BOOL BtlCmd_GoToMoveScript(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BOOL targetIsSet = BattleScript_Read(battleCtx);

    battleCtx->battleStatusMask &= ~SYSCTL_SKIP_ATTACK_MESSAGE;
    battleCtx->battleStatusMask &= ~SYSCTL_PLAYED_MOVE_ANIMATION;
    battleCtx->moveCur = battleCtx->msgMoveTemp;

    if (targetIsSet == FALSE) {
        battleCtx->defender =
            BattleSystem_Defender(battleSys, battleCtx, battleCtx->attacker, battleCtx->moveCur, TRUE, 0);
        BattleSystem_CheckRedirectionAbilities(battleSys, battleCtx, battleCtx->attacker, battleCtx->msgMoveTemp);
        battleCtx->battlerActions[battleCtx->attacker][BATTLE_ACTION_CHOOSE_TARGET] = battleCtx->defender;
    }

    if (battleCtx->defender == BATTLER_NONE) {
        battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;
        BattleSystem_LoadScript(battleCtx, NARC_BATTLE_SUB_SEQ, BATTLE_SUBSCRIPT_NO_TARGET);
    } else {
        BattleSystem_LoadScript(battleCtx, NARC_INDEX_BATTLE__SKILL__WAZA_SEQ, battleCtx->moveCur);
    }

    lbl_8048CDE8.args[0] = battleCtx->attacker;
    lbl_8048CDE8.args[1] = battleCtx->moveCur;
    fn_8016FA4C(0x19, &lbl_8048CDE8);

    return FALSE;
}

static BOOL BtlCmd_CalcCrit(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_CATCH_TUTORIAL) ||
        (BattleSystem_GetBattleStatusMask(battleSys) & BATTLE_STATUS_FIRST_BATTLE)) {
        battleCtx->criticalMul = 1;
    } else if (battleCtx->defender == BATTLER_NONE) {
        battleCtx->criticalMul = 1;
    } else {
        battleCtx->criticalMul = BattleSystem_CalcCriticalMulti(
            battleCtx,
            battleCtx->attacker,
            battleCtx->defender,
            battleCtx->criticalBoosts,
            BattleContext_Get(battleSys, battleCtx, BATTLECTX_SIDE_CONDITIONS_MASK, battleCtx->defender));
    }

    return FALSE;
}

// No experience is given in this game: the script always takes the jump.
static BOOL BtlCmd_CalcExpGain(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleSystem_GetBattleType(battleSys);
    BattleSystem_GetBattlerData(battleSys, battleCtx->faintedMon);

    BattleScript_Iter(battleCtx, 1);
    int jump = BattleScript_Read(battleCtx);
    BattleScript_Iter(battleCtx, jump);

    return FALSE;
}

static BOOL BtlCmd_StartGetExpTask(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    battleCtx->taskData = (BattleScriptTaskData *)fn_8016DF70(HEAP_ID_BATTLE, sizeof(BattleScriptTaskData));
    battleCtx->taskData->battleSys = battleSys;
    battleCtx->taskData->battleCtx = battleCtx;
    battleCtx->taskData->seqNum = SEQ_GET_EXP_START;
    battleCtx->taskData->tmpData[GET_EXP_PARTY_SLOT] = 0;
    fn_803DEF00(BattleScript_GetExpTask, battleCtx->taskData, 0);

    return FALSE;
}

static BOOL BtlCmd_WaitGetExpTask(BattleSystem *battleSys, BattleContext *battleCtx) {
    if (battleCtx->taskData == NULL) {
        BattleScript_Iter(battleCtx, 1);
    }

    return FALSE;
}

static BOOL BtlCmd_Dummy2A(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BattleScript_Read(battleCtx);

    return FALSE;
}

static BOOL BtlCmd_ShowParty(BattleSystem *battleSys, BattleContext *battleCtx) {
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    BattleScript_Iter(battleCtx, 1);
    int battler;
    int switchingMask = 0;

    for (battler = 0; battler < maxBattlers; battler++) {
        if (battleCtx->battlerStatusFlags[battler] & BATTLER_STATUS_SWITCHING) {
            switchingMask |= FlagIndex(battler);
            BattleController_EmitShowPartyMenu(battleSys, battleCtx, battler, 1, 0, MAX_PARTY_SIZE);
        }
    }

    for (battler = 0; battler < maxBattlers; battler++) {
        if (BattleSystem_GetBattleType(battleSys) == BATTLE_TYPE_LINK_DOUBLES) {
            int partner = BattleSystem_GetPartner(battleSys, battler);

            if ((switchingMask & FlagIndex(battler)) == FALSE && (switchingMask & FlagIndex(partner)) == FALSE) {
                switchingMask |= FlagIndex(battler);
                BattleController_EmitPrintLinkWaitMessage(battleSys, battler);
            }
        } else if ((switchingMask & FlagIndex(battler)) == FALSE) {
            BattleController_EmitPrintLinkWaitMessage(battleSys, battler);
        }
    }

    for (battler = 0; battler < maxBattlers; battler++) {
        if (battleCtx->battlerStatusFlags[battler] & BATTLER_STATUS_SWITCHING) {
            battleCtx->switchedMon = battler;
            break;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_WaitMonSelection(BattleSystem *battleSys, BattleContext *battleCtx) {
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    int totalSwitching = 0;
    int battler;

    for (battler = 0; battler < maxBattlers; battler++) {
        if (battleCtx->battlerStatusFlags[battler] & BATTLER_STATUS_SWITCHING) {
            totalSwitching++;
        }
    }

    for (battler = 0; battler < maxBattlers; battler++) {
        if ((battleCtx->battlerStatusFlags[battler] & BATTLER_STATUS_SWITCHING) &&
            BattleContext_IOBufferVal(battleCtx, battler)) {
            battleCtx->switchedPartySlot[battler] = battleCtx->ioBuffer[battler][0] - 1;
            totalSwitching--;

            if ((battleCtx->battleStatusMask2 & (FlagIndex(battler) << SYSCTL_LINK_WAITING_SHIFT)) == FALSE) {
                battleCtx->battleStatusMask2 |= FlagIndex(battler) << SYSCTL_LINK_WAITING_SHIFT;
                BattleController_EmitPrintLinkWaitMessage(battleSys, battler);
            }
        }
    }

    if (totalSwitching == 0) {
        battleCtx->battleStatusMask2 &= ~SYSCTL_LINK_WAITING;
        BattleScript_Iter(battleCtx, 1);
    }

    return FALSE;
}

static BOOL BtlCmd_SwitchAndUpdateMon(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int battlerIn = BattleScript_Read(battleCtx);
    int battler;

    switch (battlerIn) {
        case BTLSCR_ATTACKER:     battler = battleCtx->attacker; break;
        case BTLSCR_SWITCHED_MON: battler = battleCtx->switchedMon; break;
        case BTLSCR_FORCED_OUT:   battler = battleCtx->defender; break;
    }

    battleCtx->battlerStatusFlags[battler] &= ~BATTLER_STATUS_SWITCHING;
    battleCtx->battlersSwitchingMask &= FLAG_NEGATE(FlagIndex(battler));
    battleCtx->selectedPartySlot[battler] = battleCtx->switchedPartySlot[battler];
    battleCtx->switchedPartySlot[battler] = MAX_PARTY_SIZE;
    BattleSystem_InitBattleMon(battleSys, battleCtx, battler, battleCtx->selectedPartySlot[battler]);
    BattleSystem_SwitchSlots(battleSys, battleCtx, battler, battleCtx->selectedPartySlot[battler]);
    battleCtx->hpTemp = battleCtx->battleMons[BATTLER_ENEMY_1].curHP;
    BattleSystem_UpdateAfterSwitch(battleSys, battleCtx, battler);

    return FALSE;
}

static BOOL BtlCmd_GoToIfAnySwitches(BattleSystem *battleSys, BattleContext *battleCtx) {
    int i;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    BattleScript_Iter(battleCtx, 1);
    int jump = BattleScript_Read(battleCtx);

    for (i = 0; i < maxBattlers; i++) {
        if (battleCtx->battlerStatusFlags[i] & BATTLER_STATUS_SWITCHING) {
            battleCtx->switchedMon = i;
            BattleScript_Iter(battleCtx, jump);
            break;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_StartCatchMonTask(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BOOL safariCapture = BattleScript_Read(battleCtx);

    battleCtx->taskData = (BattleScriptTaskData *)fn_8016DF70(HEAP_ID_BATTLE, sizeof(BattleScriptTaskData));
    battleCtx->taskData->battleSys = battleSys;
    battleCtx->taskData->battleCtx = battleCtx;
    battleCtx->taskData->seqNum = 0;
    battleCtx->taskData->flag = safariCapture;
    battleCtx->taskData->ball = battleCtx->msgItemTemp;
    fn_803DEF00(BattleScript_CatchMonTask, battleCtx->taskData, 0);

    return FALSE;
}

static BOOL BtlCmd_WaitCatchMonTask(BattleSystem *battleSys, BattleContext *battleCtx) {
    if (battleCtx->taskData == NULL) {
        BattleScript_Iter(battleCtx, 1);
    }

    return FALSE;
}

static BOOL BtlCmd_SetMultiHit(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int hits = BattleScript_Read(battleCtx);
    int flags = BattleScript_Read(battleCtx);

    if (battleCtx->multiHitNumHits == 0) {
        if (hits == 0) {
            if (Battler_Ability(battleCtx, battleCtx->attacker) == ABILITY_SKILL_LINK) {
                hits = 5;
            } else {
                hits = LCRNG_Next() & 3;

                if (hits < 2) {
                    hits += 2;
                } else {
                    hits = (LCRNG_Next() & 3) + 2;
                }
            }
        }

        battleCtx->multiHitCounter = hits;
        battleCtx->multiHitNumHits = hits;
        battleCtx->multiHitAccuracyCheck = flags;
    }

    return FALSE;
}

static BOOL BtlCmd_UpdateVar(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int op = BattleScript_Read(battleCtx);
    int dstVar = BattleScript_Read(battleCtx);
    int srcVal = BattleScript_Read(battleCtx);
    int *var = (int *)BattleScript_VarAddress(battleSys, battleCtx, dstVar);

    switch (op) {
        case OPCODE_SET:         *var = srcVal; break;
        case OPCODE_ADD:         *var += srcVal; break;
        case OPCODE_SUB:         *var -= srcVal; break;
        case OPCODE_FLAG_ON:     *var |= srcVal; break;
        case OPCODE_FLAG_OFF:    *var &= FLAG_NEGATE(srcVal); break;
        case OPCODE_MUL:         *var *= srcVal; break;
        case OPCODE_DIV:         *var /= srcVal; break;
        case OPCODE_LEFT_SHIFT:  *var = *var << srcVal; break;
        case OPCODE_RIGHT_SHIFT: *var = *var >> srcVal; break;
        case OPCODE_FLAG_INDEX:  *var = FlagIndex(srcVal); break;
        case OPCODE_GET:
            fn_803D989C(FALSE, "VAL_GET\x82\xCD\x8E\x77\x92\xE8\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1");
            break;
        case OPCODE_SUB_TO_ZERO:
            *var -= srcVal;

            if (*var < 0) {
                *var = 0;
            }
            break;
        case OPCODE_BITWISE_XOR: *var ^= srcVal; break;
        case OPCODE_BITWISE_AND: *var &= srcVal; break;
        default: fn_803D989C(FALSE, "\x95\x73\x90\xB3\x82\xC8\x92\xE8\x8B\x60\x82\xC5\x82\xB7\n"); break;
    }

    return FALSE;
}

static BOOL BtlCmd_ChangeStatStage(BattleSystem *battleSys, BattleContext *battleCtx) {
    int jumpNoChange;
    int jumpBlocked;
    int jumpBlockedBySubstitute;
    int statOffset;
    int stageChange;
    int result;
    BattleMon *mon = &battleCtx->battleMons[battleCtx->sideEffectMon];

    BattleScript_Iter(battleCtx, 1);
    jumpNoChange = BattleScript_Read(battleCtx);
    jumpBlocked = BattleScript_Read(battleCtx);
    jumpBlockedBySubstitute = BattleScript_Read(battleCtx);

    result = 0;
    battleCtx->battleStatusMask &= ~SYSCTL_FAIL_STAT_STAGE_CHANGE;

    if (battleCtx->sideEffectParam >= MOVE_SUBSCRIPT_PTR_ATTACK_DOWN_2_STAGES) {
        statOffset = battleCtx->sideEffectParam - MOVE_SUBSCRIPT_PTR_ATTACK_DOWN_2_STAGES;
        stageChange = -2;
        battleCtx->scriptTemp = BATTLE_ANIMATION_STAT_DROP;
    } else if (battleCtx->sideEffectParam >= MOVE_SUBSCRIPT_PTR_ATTACK_UP_2_STAGES) {
        statOffset = battleCtx->sideEffectParam - MOVE_SUBSCRIPT_PTR_ATTACK_UP_2_STAGES;
        stageChange = 2;
        battleCtx->scriptTemp = BATTLE_ANIMATION_STAT_BOOST;
    } else if (battleCtx->sideEffectParam >= MOVE_SUBSCRIPT_PTR_ATTACK_DOWN_1_STAGE) {
        statOffset = battleCtx->sideEffectParam - MOVE_SUBSCRIPT_PTR_ATTACK_DOWN_1_STAGE;
        stageChange = -1;
        battleCtx->scriptTemp = BATTLE_ANIMATION_STAT_DROP;
    } else {
        statOffset = battleCtx->sideEffectParam - MOVE_SUBSCRIPT_PTR_ATTACK_UP_1_STAGE;
        stageChange = 1;
        battleCtx->scriptTemp = BATTLE_ANIMATION_STAT_BOOST;
    }

    lbl_8048CE28._10 = BATTLE_STAT_ATTACK + statOffset;

    if (stageChange > 0) {
        if (mon->statBoosts[BATTLE_STAT_ATTACK + statOffset] == MAX_STAT_STAGE) {
            battleCtx->battleStatusMask |= SYSCTL_FAIL_STAT_STAGE_CHANGE;
            lbl_8048CE28._0C = battleCtx->sideEffectMon;

            if (battleCtx->sideEffectType == SIDE_EFFECT_TYPE_INDIRECT ||
                battleCtx->sideEffectType == SIDE_EFFECT_TYPE_ABILITY) {
                BattleScript_Iter(battleCtx, jumpBlocked);
            } else {
                battleCtx->msgBuffer.id = BATTLE_STRING_POKEMONS_STAT_WONT_GO_HIGHER;
                battleCtx->msgBuffer.tags = TAG_NICKNAME_STAT;
                battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
                battleCtx->msgBuffer.params[1] = BATTLE_STAT_ATTACK + statOffset;
                BattleScript_Iter(battleCtx, jumpNoChange);
            }
        } else {
            if (battleCtx->sideEffectType == SIDE_EFFECT_TYPE_ABILITY) {
                battleCtx->msgBuffer.id = BATTLE_STRING_POKEMONS_ABILITY_RAISED_ITS_STAT;
                battleCtx->msgBuffer.tags = TAG_NICKNAME_ABILITY_STAT;
                battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
                battleCtx->msgBuffer.params[1] = battleCtx->battleMons[battleCtx->sideEffectMon].ability;
                battleCtx->msgBuffer.params[2] = BATTLE_STAT_ATTACK + statOffset;
                lbl_8048CE28._18 = battleCtx->sideEffectMon;
            } else if (battleCtx->sideEffectType == SIDE_EFFECT_TYPE_HELD_ITEM) {
                battleCtx->msgBuffer.id = BATTLE_STRING_THE_ITEM_RAISED_POKEMONS_STAT;
                battleCtx->msgBuffer.tags = TAG_NICKNAME_ITEM_STAT;
                battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
                battleCtx->msgBuffer.params[1] = battleCtx->msgItemTemp;
                battleCtx->msgBuffer.params[2] = BATTLE_STAT_ATTACK + statOffset;
            } else {
                battleCtx->msgBuffer.id =
                    stageChange == 1 ? BATTLE_STRING_POKEMONS_STAT_ROSE : BATTLE_STRING_POKEMONS_STAT_SHARPLY_ROSE;
                battleCtx->msgBuffer.tags = TAG_NICKNAME_STAT;
                battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
                battleCtx->msgBuffer.params[1] = BATTLE_STAT_ATTACK + statOffset;
            }

            mon->statBoosts[BATTLE_STAT_ATTACK + statOffset] += stageChange;

            if (mon->statBoosts[BATTLE_STAT_ATTACK + statOffset] > MAX_STAT_STAGE) {
                mon->statBoosts[BATTLE_STAT_ATTACK + statOffset] = MAX_STAT_STAGE;
            }
        }
    } else {
        if ((battleCtx->sideEffectFlags & MOVE_SIDE_EFFECT_CANNOT_PREVENT) == FALSE) {
            if (battleCtx->attacker != battleCtx->sideEffectMon) {
                if (battleCtx->sideConditions[BattleSystem_GetBattlerSide(battleSys, battleCtx->sideEffectMon)]
                        .mistTurns) {
                    battleCtx->msgBuffer.id = BATTLE_STRING_POKEMON_IS_PROTECTED_BY_MIST;
                    battleCtx->msgBuffer.tags = TAG_NICKNAME;
                    battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
                    result = 1;
                } else if (Battler_IgnorableAbility(battleCtx,
                                                    battleCtx->attacker,
                                                    battleCtx->sideEffectMon,
                                                    ABILITY_CLEAR_BODY) == TRUE ||
                           Battler_IgnorableAbility(battleCtx,
                                                    battleCtx->attacker,
                                                    battleCtx->sideEffectMon,
                                                    ABILITY_WHITE_SMOKE) == TRUE) {
                    if (battleCtx->sideEffectType == SIDE_EFFECT_TYPE_ABILITY) {
                        battleCtx->msgBuffer.id = BATTLE_STRING_POKEMONS_ABILITY_SUPPRESSED_POKEMONS_ABILITY;
                        battleCtx->msgBuffer.tags = TAG_NICKNAME_ABILITY_NICKNAME_ABILITY;
                        battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
                        battleCtx->msgBuffer.params[1] = battleCtx->battleMons[battleCtx->sideEffectMon].ability;
                        battleCtx->msgBuffer.params[2] = BattleSystem_NicknameTag(battleCtx, battleCtx->attacker);
                        battleCtx->msgBuffer.params[3] = battleCtx->battleMons[battleCtx->attacker].ability;
                    } else {
                        battleCtx->msgBuffer.id = BATTLE_STRING_POKEMONS_ABILITY_PREVENTS_STAT_LOSS;
                        battleCtx->msgBuffer.tags = TAG_NICKNAME_ABILITY;
                        battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
                        battleCtx->msgBuffer.params[1] = battleCtx->battleMons[battleCtx->sideEffectMon].ability;
                    }

                    result = 1;
                } else if ((Battler_IgnorableAbility(battleCtx,
                                                     battleCtx->attacker,
                                                     battleCtx->sideEffectMon,
                                                     ABILITY_KEEN_EYE) == TRUE &&
                            BATTLE_STAT_ATTACK + statOffset == BATTLE_STAT_ACCURACY) ||
                           (Battler_IgnorableAbility(battleCtx,
                                                     battleCtx->attacker,
                                                     battleCtx->sideEffectMon,
                                                     ABILITY_HYPER_CUTTER) == TRUE &&
                            BATTLE_STAT_ATTACK + statOffset == BATTLE_STAT_ATTACK)) {
                    if (battleCtx->sideEffectType == SIDE_EFFECT_TYPE_ABILITY) {
                        battleCtx->msgBuffer.id = BATTLE_STRING_POKEMONS_ABILITY_SUPPRESSED_POKEMONS_ABILITY;
                        battleCtx->msgBuffer.tags = TAG_NICKNAME_ABILITY_NICKNAME_ABILITY;
                        battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
                        battleCtx->msgBuffer.params[1] = battleCtx->battleMons[battleCtx->sideEffectMon].ability;
                        battleCtx->msgBuffer.params[2] = BattleSystem_NicknameTag(battleCtx, battleCtx->attacker);
                        battleCtx->msgBuffer.params[3] = battleCtx->battleMons[battleCtx->attacker].ability;
                    } else {
                        battleCtx->msgBuffer.id = BATTLE_STRING_POKEMONS_ABILITY_PREVENTS_BUFFER_STAT_LOSS;
                        battleCtx->msgBuffer.tags = TAG_NICKNAME_ABILITY_STAT;
                        battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
                        battleCtx->msgBuffer.params[1] = battleCtx->battleMons[battleCtx->sideEffectMon].ability;
                        battleCtx->msgBuffer.params[2] = BATTLE_STAT_ATTACK + statOffset;
                        lbl_8048CE28._18 = battleCtx->sideEffectMon;
                    }

                    result = 1;
                } else if (mon->statBoosts[BATTLE_STAT_ATTACK + statOffset] == MIN_STAT_STAGE) {
                    battleCtx->battleStatusMask |= SYSCTL_FAIL_STAT_STAGE_CHANGE;
                    lbl_8048CE28._0C = battleCtx->sideEffectMon;

                    if (battleCtx->sideEffectType == SIDE_EFFECT_TYPE_INDIRECT ||
                        battleCtx->sideEffectType == SIDE_EFFECT_TYPE_ABILITY) {
                        BattleScript_Iter(battleCtx, jumpBlocked);
                        return FALSE;
                    } else {
                        battleCtx->msgBuffer.id = BATTLE_STRING_POKEMONS_STAT_WONT_GO_LOWER;
                        battleCtx->msgBuffer.tags = TAG_NICKNAME_STAT;
                        battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
                        battleCtx->msgBuffer.params[1] = BATTLE_STAT_ATTACK + statOffset;
                        BattleScript_Iter(battleCtx, jumpNoChange);
                        return FALSE;
                    }
                } else if (Battler_IgnorableAbility(battleCtx,
                                                    battleCtx->attacker,
                                                    battleCtx->sideEffectMon,
                                                    ABILITY_SHIELD_DUST) == TRUE &&
                           battleCtx->sideEffectType == SIDE_EFFECT_TYPE_INDIRECT) {
                    result = 1;
                } else if (battleCtx->battleMons[battleCtx->sideEffectMon].statusVolatile &
                           VOLATILE_CONDITION_SUBSTITUTE) {
                    result = 2;
                }
            } else if (mon->statBoosts[BATTLE_STAT_ATTACK + statOffset] == MIN_STAT_STAGE) {
                battleCtx->battleStatusMask |= SYSCTL_FAIL_STAT_STAGE_CHANGE;
                lbl_8048CE28._0C = battleCtx->sideEffectMon;

                if (battleCtx->sideEffectType == SIDE_EFFECT_TYPE_INDIRECT ||
                    battleCtx->sideEffectType == SIDE_EFFECT_TYPE_ABILITY) {
                    BattleScript_Iter(battleCtx, jumpBlocked);
                    return FALSE;
                } else {
                    battleCtx->msgBuffer.id = BATTLE_STRING_POKEMONS_STAT_WONT_GO_LOWER;
                    battleCtx->msgBuffer.tags = TAG_NICKNAME_STAT;
                    battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
                    battleCtx->msgBuffer.params[1] = BATTLE_STAT_ATTACK + statOffset;
                    BattleScript_Iter(battleCtx, jumpNoChange);
                    return FALSE;
                }
            }

            if (result == 2 && battleCtx->sideEffectType == SIDE_EFFECT_TYPE_DIRECT) {
                BattleScript_Iter(battleCtx, jumpBlockedBySubstitute);
                return FALSE;
            } else if (result && battleCtx->sideEffectType == SIDE_EFFECT_TYPE_INDIRECT) {
                BattleScript_Iter(battleCtx, jumpBlocked);
                return FALSE;
            } else if (result) {
                BattleScript_Iter(battleCtx, jumpNoChange);
                return FALSE;
            }
        }

        if (battleCtx->sideEffectType == SIDE_EFFECT_TYPE_ABILITY) {
            battleCtx->msgBuffer.id = BATTLE_STRING_POKEMONS_ABILITY_CUTS_POKEMONS_STAT;
            battleCtx->msgBuffer.tags = TAG_NICKNAME_ABILITY_NICKNAME_STAT;
            battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->attacker);
            battleCtx->msgBuffer.params[1] = battleCtx->battleMons[battleCtx->attacker].ability;
            battleCtx->msgBuffer.params[2] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
            battleCtx->msgBuffer.params[3] = BATTLE_STAT_ATTACK + statOffset;
        } else {
            battleCtx->msgBuffer.id =
                stageChange == -1 ? BATTLE_STRING_POKEMONS_STAT_FELL : BATTLE_STRING_POKEMONS_STAT_HARSHLY_FELL;
            battleCtx->msgBuffer.tags = TAG_NICKNAME_STAT;
            battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->sideEffectMon);
            battleCtx->msgBuffer.params[1] = BATTLE_STAT_ATTACK + statOffset;
        }

        mon->statBoosts[BATTLE_STAT_ATTACK + statOffset] += stageChange;

        if (mon->statBoosts[BATTLE_STAT_ATTACK + statOffset] < MIN_STAT_STAGE) {
            mon->statBoosts[BATTLE_STAT_ATTACK + statOffset] = MIN_STAT_STAGE;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_UpdateMonData(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int op = BattleScript_Read(battleCtx);
    int inBattler = BattleScript_Read(battleCtx);
    int paramID = BattleScript_Read(battleCtx);
    int srcVal = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    int monData = BattleMon_Get(battleCtx, battler, (enum BattleMonParam)paramID, NULL);

    switch (op) {
        case OPCODE_SET:         monData = srcVal; break;
        case OPCODE_ADD:         monData += srcVal; break;
        case OPCODE_SUB:         monData -= srcVal; break;
        case OPCODE_FLAG_ON:     monData |= srcVal; break;
        case OPCODE_FLAG_OFF:    monData &= FLAG_NEGATE(srcVal); break;
        case OPCODE_MUL:         monData *= srcVal; break;
        case OPCODE_DIV:         monData /= srcVal; break;
        case OPCODE_LEFT_SHIFT:  monData <<= srcVal; break;
        case OPCODE_RIGHT_SHIFT: monData >>= srcVal; break;
        case OPCODE_FLAG_INDEX:  monData = FlagIndex(srcVal); break;
        case OPCODE_GET:
            fn_803D989C(FALSE, "VAL_GET\x82\xCD\x8E\x77\x92\xE8\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1");
            break;
        case OPCODE_SUB_TO_ZERO:
            monData -= srcVal;
            if (monData < 0) {
                monData = 0;
            }
            break;
        case OPCODE_BITWISE_XOR: monData ^= srcVal; break;
        case OPCODE_BITWISE_AND: monData &= srcVal; break;
        default: fn_803D989C(FALSE, "\x95\x73\x90\xB3\x82\xC8\x92\xE8\x8B\x60\x82\xC5\x82\xB7\n"); break;
    }

    if (paramID == BATTLEMON_ABILITY) {
        BattleAI_SetAbility(battleCtx, battler, monData);
    }

    BattleMon_Set(battleCtx, battler, (enum BattleMonParam)paramID, &monData);
    BattleMon_CopyToParty(battleSys, battleCtx, battler);

    return FALSE;
}

static BOOL BtlCmd_ClearVolatileStatus(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int volStatus = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    battleCtx->clearVolatileStatus[battler] |= volStatus;

    return FALSE;
}

static BOOL BtlCmd_ToggleVanish(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int toggle = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitToggleVanish(battleSys, battler, toggle);

    return FALSE;
}

static BOOL BtlCmd_CheckAbility(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int op = BattleScript_Read(battleCtx);
    int inBattler = BattleScript_Read(battleCtx);
    int ability = BattleScript_Read(battleCtx);
    int jump = BattleScript_Read(battleCtx);

    int battler;
    if (inBattler == BTLSCR_ALL_BATTLERS) {
        int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

        for (battler = 0; battler < maxBattlers; battler++) {
            if (op == CHECK_HAVE) {
                if (Battler_Ability(battleCtx, battler) == ability) {
                    BattleScript_Iter(battleCtx, jump);
                    battleCtx->abilityMon = battler;
                    lbl_8048CE28._18 = battler;
                    break;
                }
            } else if (Battler_Ability(battleCtx, battler) == ability) {
                break;
            }
        }
    } else {
        battler = BattleScript_Battler(battleSys, battleCtx, inBattler);

        if (op == CHECK_HAVE) {
            if (Battler_Ability(battleCtx, battler) == ability) {
                BattleScript_Iter(battleCtx, jump);
                battleCtx->abilityMon = battler;
                lbl_8048CE28._18 = battler;
            }
        } else if (Battler_Ability(battleCtx, battler) != ability) {
            BattleScript_Iter(battleCtx, jump);
            battleCtx->abilityMon = battler;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_Random(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int range = BattleScript_Read(battleCtx);
    range += 1;
    int offset = BattleScript_Read(battleCtx);

    battleCtx->calcTemp = (LCRNG_Next() % range) + offset;

    return FALSE;
}

static BOOL BtlCmd_UpdateVarFromVar(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int op = BattleScript_Read(battleCtx);
    int dstVar = BattleScript_Read(battleCtx);
    int srcVar = BattleScript_Read(battleCtx);

    int *dstData = (int *)BattleScript_VarAddress(battleSys, battleCtx, dstVar);
    int *srcData = (int *)BattleScript_VarAddress(battleSys, battleCtx, srcVar);

    switch (op) {
        case OPCODE_SET:         *dstData = *srcData; break;
        case OPCODE_ADD:         *dstData += *srcData; break;
        case OPCODE_SUB:         *dstData -= *srcData; break;
        case OPCODE_FLAG_ON:     *dstData |= *srcData; break;
        case OPCODE_FLAG_OFF:    *dstData &= FLAG_NEGATE(*srcData); break;
        case OPCODE_MUL:         *dstData *= *srcData; break;
        case OPCODE_DIV:         *dstData /= *srcData; break;
        case OPCODE_LEFT_SHIFT:  *dstData <<= *srcData; break;
        case OPCODE_RIGHT_SHIFT: *dstData >>= *srcData; break;
        case OPCODE_FLAG_INDEX:  *dstData = FlagIndex(*srcData); break;
        case OPCODE_GET:         *srcData = *dstData; break;
        case OPCODE_SUB_TO_ZERO:
            *dstData -= *srcData;
            if (*dstData < 0) {
                *dstData = 0;
            }
            break;
        case OPCODE_BITWISE_XOR: *dstData ^= *srcData; break;
        case OPCODE_BITWISE_AND: *dstData &= *srcData; break;
        default: fn_803D989C(FALSE, "\x95\x73\x90\xB3\x82\xC8\x92\xE8\x8B\x60\x82\xC5\x82\xB7\n"); break;
    }

    return FALSE;
}

static BOOL BtlCmd_UpdateMonDataFromVar(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int op = BattleScript_Read(battleCtx);
    int inBattler = BattleScript_Read(battleCtx);
    int paramID = BattleScript_Read(battleCtx);
    int var = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    int monData = BattleMon_Get(battleCtx, battler, (enum BattleMonParam)paramID, NULL);
    int *varData = (int *)BattleScript_VarAddress(battleSys, battleCtx, var);

    switch (op) {
        case OPCODE_SET:         monData = *varData; break;
        case OPCODE_ADD:         monData += *varData; break;
        case OPCODE_SUB:         monData -= *varData; break;
        case OPCODE_FLAG_ON:     monData |= *varData; break;
        case OPCODE_FLAG_OFF:    monData &= FLAG_NEGATE(*varData); break;
        case OPCODE_MUL:         monData *= *varData; break;
        case OPCODE_DIV:         monData /= *varData; break;
        case OPCODE_LEFT_SHIFT:  monData <<= *varData; break;
        case OPCODE_RIGHT_SHIFT: monData >>= *varData; break;
        case OPCODE_FLAG_INDEX:  monData = FlagIndex(*varData); break;
        case OPCODE_GET:         *varData = monData; break;
        case OPCODE_SUB_TO_ZERO:
            monData -= *varData;
            if (monData < 0) {
                monData = 0;
            }
            break;
        case OPCODE_BITWISE_XOR: monData ^= *varData; break;
        case OPCODE_BITWISE_AND: monData &= *varData; break;
        default: fn_803D989C(FALSE, "\x95\x73\x90\xB3\x82\xC8\x92\xE8\x8B\x60\x82\xC5\x82\xB7\n"); break;
    }

    if (op != OPCODE_GET) {
        if (paramID == BATTLEMON_ABILITY) {
            BattleAI_SetAbility(battleCtx, battler, monData);
        }

        BattleMon_Set(battleCtx, battler, (enum BattleMonParam)paramID, &monData);
        BattleMon_CopyToParty(battleSys, battleCtx, battler);
    }

    return FALSE;
}

static BOOL BtlCmd_GoTo(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jump = BattleScript_Read(battleCtx);

    BattleScript_Iter(battleCtx, jump);

    return FALSE;
}

static BOOL BtlCmd_Call(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int subseq = BattleScript_Read(battleCtx);

    BattleSystem_CallScript(battleCtx, NARC_BATTLE_SUB_SEQ, subseq);

    return FALSE;
}

static BOOL BtlCmd_CallFromVar(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int var = BattleScript_Read(battleCtx);

    int *subseq = (int *)BattleScript_VarAddress(battleSys, battleCtx, var);
    BattleSystem_CallScript(battleCtx, NARC_BATTLE_SUB_SEQ, *subseq);

    return FALSE;
}

static BOOL BtlCmd_SetMirrorMove(BattleSystem *battleSys, BattleContext *battleCtx) {
    int move = MOVE_NONE;
    int battleType = BattleSystem_GetBattleType(battleSys);

    BattleScript_Iter(battleCtx, 1);

    if (battleCtx->moveCopied[battleCtx->attacker]) {
        move = battleCtx->moveCopied[battleCtx->attacker];
    } else if (battleType & BATTLE_TYPE_DOUBLES) {
        move = battleCtx->moveCopiedHit[battleCtx->attacker][0] + battleCtx->moveCopiedHit[battleCtx->attacker][1] +
               battleCtx->moveCopiedHit[battleCtx->attacker][2] + battleCtx->moveCopiedHit[battleCtx->attacker][3];

        if (move) {
            do {
                move = battleCtx->moveCopiedHit[battleCtx->attacker][LCRNG_Next() % MAX_BATTLERS];
            } while (move == MOVE_NONE);
        }
    }

    // Mirror Move shares a legality table with Encore
    if (move && Move_CanBeEncored(battleCtx, move) == TRUE) {
        battleCtx->battleStatusMask &= ~SYSCTL_SKIP_ATTACK_MESSAGE;
        battleCtx->battleStatusMask &= ~SYSCTL_PLAYED_MOVE_ANIMATION;
        battleCtx->moveCur = move;
        battleCtx->defender =
            BattleSystem_Defender(battleSys, battleCtx, battleCtx->attacker, move, TRUE, RANGE_SINGLE_TARGET);

        if (battleCtx->defender == BATTLER_NONE) {
            battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;
            LOAD_SUBSEQ(BATTLE_SUBSCRIPT_NO_TARGET);
        } else {
            ATTACKER_ACTION[BATTLE_ACTION_CHOOSE_TARGET] = battleCtx->defender;
            BattleSystem_LoadScript(battleCtx, NARC_INDEX_BATTLE__SKILL__WAZA_SEQ, move);
            lbl_8048CDE8.args[0] = battleCtx->attacker;
            lbl_8048CDE8.args[1] = battleCtx->moveCur;
            fn_8016FA4C(0x19, &lbl_8048CDE8);
        }
    } else {
        ATTACKER_SELF_TURN_FLAGS.skipPressureCheck = TRUE;
    }

    return FALSE;
}

static BOOL BtlCmd_ResetAllStatChanges(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    int j, i;
    for (i = 0; i < maxBattlers; i++) {
        for (j = BATTLE_STAT_HP; j < BATTLE_STAT_MAX; j++) {
            battleCtx->battleMons[i].statBoosts[j] = DEFAULT_STAT_STAGE;
        }

        battleCtx->battleMons[i].statusVolatile &= ~VOLATILE_CONDITION_FOCUS_ENERGY;
    }

    return FALSE;
}

static BOOL BtlCmd_LockMoveChoice(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    Battler_LockMoveChoice(battleSys, battleCtx, battler);

    return FALSE;
}

static BOOL BtlCmd_UnlockMoveChoice(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    Battler_UnlockMoveChoice(battleSys, battleCtx, battler);

    return FALSE;
}

static BOOL BtlCmd_SetHealthBoxStatusIcon(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int status = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitSetStatusIcon(battleSys, battler, status);

    return FALSE;
}

static BOOL BtlCmd_PrintTrainerMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int msgType = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitTrainerMessage(battleSys, battler, msgType);

    return FALSE;
}

// Indexed by trainer class
/* 0x80474040 */ static u8 sTrainerClassPrizeMul[] = {
    0,  0,  4,  4,  4,  4, 4,  8,  4,  8,  4,  8,  8,  8,  6,  12, 12, 12, 4,  8,  16, 16, 2,  16, 15,
    15, 8,  20, 2,  8,  8, 30, 40, 40, 50, 50, 14, 16, 10, 15, 15, 12, 4,  4,  1,  1,  8,  5,  12, 8,
    8,  30, 6,  15, 15, 8, 8,  6,  6,  10, 5,  5,  30, 25, 30, 30, 30, 30, 30, 50, 14, 10, 20, 10, 30,
    30, 30, 30, 30, 30, 8, 8,  18, 8,  10, 18, 45, 20, 20, 10, 30, 30, 30, 30, 30, 25, 25, 0,
};

static u32 BattleScript_CalcPrizeMoney(BattleSystem *battleSys, BattleContext *battleCtx, int battler) {
    u8 lastLevel = 0;
    void *rawParty = fn_8016DF70(HEAP_ID_BATTLE, sizeof(TrainerMonWithMovesAndItem) * MAX_PARTY_SIZE);

    Trainer trainer;
    Trainer_Load(battleSys->trainerIDs[battler], &trainer);
    Trainer_LoadParty(battleSys->trainerIDs[battler], rawParty);

    switch (trainer.monDataType) {
        default:
        case TRDATATYPE_BASE: {
            TrainerMonBase *party = (TrainerMonBase *)rawParty;
            lastLevel = party[trainer.partySize - 1].level;
            break;
        }
        case TRDATATYPE_WITH_MOVES: {
            TrainerMonWithMoves *party = (TrainerMonWithMoves *)rawParty;
            lastLevel = party[trainer.partySize - 1].level;
            break;
        }
        case TRDATATYPE_WITH_ITEM: {
            TrainerMonWithItem *party = (TrainerMonWithItem *)rawParty;
            lastLevel = party[trainer.partySize - 1].level;
            break;
        }
        case TRDATATYPE_WITH_MOVES_AND_ITEM: {
            TrainerMonWithMovesAndItem *party = (TrainerMonWithMovesAndItem *)rawParty;
            lastLevel = party[trainer.partySize - 1].level;
            break;
        }
    }

    u32 prize;
    if ((battleSys->battleType & BATTLE_TYPE_TAG) || battleSys->battleType == BATTLE_TYPE_TRAINER_WITH_AI_PARTNER) {
        prize = lastLevel * 4 * battleCtx->prizeMoneyMul * sTrainerClassPrizeMul[trainer.trainerType];
    } else if (battleSys->battleType & BATTLE_TYPE_DOUBLES) {
        prize = lastLevel * 4 * battleCtx->prizeMoneyMul * 2 * sTrainerClassPrizeMul[trainer.trainerType];
    } else {
        prize = lastLevel * 4 * battleCtx->prizeMoneyMul * sTrainerClassPrizeMul[trainer.trainerType];
    }

    fn_8016E0A0(rawParty);
    return prize;
}

static BOOL BtlCmd_PayPrizeMoney(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    u32 money;
    if (battleSys->resultMask == BATTLE_RESULT_WIN) {
        money = BattleScript_CalcPrizeMoney(battleSys, battleCtx, BATTLER_ENEMY_1);

        if ((battleSys->battleType & BATTLE_TYPE_TAG) || battleSys->battleType == BATTLE_TYPE_TRAINER_WITH_AI_PARTNER) {
            money += BattleScript_CalcPrizeMoney(battleSys, battleCtx, BATTLER_ENEMY_2);
        }

        TrainerInfo_GiveMoney(BattleSystem_GetTrainerInfo(battleSys, BATTLER_US), money);
    } else {
        money = BattleSystem_CalcMoneyPenalty(battleSys->parties[BATTLER_US], battleSys->trainerInfo[BATTLER_US]);
        TrainerInfo_TakeMoney(BattleSystem_GetTrainerInfo(battleSys, BATTLER_US), money);
    }

    if (money) {
        battleCtx->msgTemp = money;
    } else {
        battleCtx->msgTemp = 0;
    }

    return FALSE;
}

// Whether the current script is the one Fling chose for the thrown item, or was called from it.
static inline BOOL BattleScript_IsInFlingScript(BattleContext *battleCtx) {
    int narc;
    int file;
    int callerNarc = -1;
    int callerFile = -1;

    if (battleCtx->scriptStackPointer == 0) {
        return FALSE;
    }

    narc = battleCtx->scriptStackNarc[battleCtx->scriptStackPointer - 1];
    file = battleCtx->scriptStackFile[battleCtx->scriptStackPointer - 1];
    if (battleCtx->scriptStackPointer > 1) {
        callerNarc = battleCtx->scriptStackNarc[battleCtx->scriptStackPointer - 2];
        callerFile = battleCtx->scriptStackFile[battleCtx->scriptStackPointer - 2];
    }

    if ((narc == NARC_BATTLE_SUB_SEQ && file == BATTLE_SUBSCRIPT_FLING) ||
        (callerNarc == NARC_BATTLE_SUB_SEQ && callerFile == BATTLE_SUBSCRIPT_FLING)) {
        if (battleCtx->flingScript == battleCtx->scriptFile) {
            return TRUE;
        }
        if (narc == NARC_BATTLE_SUB_SEQ && file == battleCtx->flingScript) {
            return TRUE;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_PlayBattleAnimation(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int effect = BattleScript_Read(battleCtx);

    if (BattleSystem_AreAnimationsOn(battleSys) == TRUE || effect == BATTLE_ANIMATION_SUB_OUT ||
        effect == BATTLE_ANIMATION_SUB_IN || effect == BATTLE_ANIMATION_SUBSTITUTE_OUT ||
        effect == BATTLE_ANIMATION_SUBSTITUTE_IN) {
        int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
        if (BattleSystem_ShouldShowStatusEffect(battleCtx, battler, effect) == TRUE) {
            BattleController_EmitPlayStatusEffect(battleSys, battleCtx, battler, effect);

            lbl_8048CDE8.args[0] = battler;
            lbl_8048CDE8.args[1] = effect;
            lbl_8048CDE8.args[2] = 0;
            if (effect == BATTLE_ANIMATION_HELD_ITEM) {
                // Fling, Pluck and Bug Bite leave the effect of the item they use in _14.
                if (((battleCtx->moveCur == MOVE_FLING && BattleScript_IsInFlingScript(battleCtx)) ||
                     battleCtx->moveCur == MOVE_PLUCK || battleCtx->moveCur == MOVE_BUG_BITE) &&
                    lbl_8048CE28._14) {
                    lbl_8048CDE8.args[3] = lbl_8048CE28._14;
                    lbl_8048CE28._14 = 0;
                } else if (lbl_8048CDE8.args[3] == 0) {
                    lbl_8048CDE8.args[3] = Battler_HeldItemEffect(battleCtx, battler);
                }
            } else {
                lbl_8048CDE8.args[3] = 0;
            }
            fn_8016FA4C(0xE, &lbl_8048CDE8);
        }
    }

    return FALSE;
}

static BOOL BtlCmd_PlayBattleAnimationOnMons(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int attacker = BattleScript_Read(battleCtx);
    int defender = BattleScript_Read(battleCtx);
    int effect = BattleScript_Read(battleCtx);

    if (BattleSystem_AreAnimationsOn(battleSys) == TRUE || effect == BATTLE_ANIMATION_SUB_OUT ||
        effect == BATTLE_ANIMATION_SUB_IN || effect == BATTLE_ANIMATION_SUBSTITUTE_OUT ||
        effect == BATTLE_ANIMATION_SUBSTITUTE_IN) {
        attacker = BattleScript_Battler(battleSys, battleCtx, attacker);
        defender = BattleScript_Battler(battleSys, battleCtx, defender);

        if (BattleSystem_ShouldShowStatusEffect(battleCtx, attacker, effect) == TRUE &&
            BattleSystem_ShouldShowStatusEffect(battleCtx, defender, effect) == TRUE) {
            BattleController_EmitPlayStatusEffectAToD(battleSys, battleCtx, attacker, defender, effect);

            lbl_8048CDE8.args[0] = defender;
            lbl_8048CDE8.args[1] = effect;
            lbl_8048CDE8.args[2] = attacker;
            lbl_8048CDE8.args[3] = 0;
            fn_8016FA4C(0xE, &lbl_8048CDE8);
        }
    }

    return FALSE;
}

static BOOL BtlCmd_PlayBattleAnimationFromVar(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int battler = BattleScript_Read(battleCtx);
    int var = BattleScript_Read(battleCtx);

    battler = BattleScript_Battler(battleSys, battleCtx, battler);
    int *effect = (int *)BattleScript_VarAddress(battleSys, battleCtx, var);

    // The first two effects are compared with var instead of *effect, as in the DS games.
    if ((BattleSystem_AreAnimationsOn(battleSys) == TRUE || var == BATTLE_ANIMATION_SUB_OUT ||
         var == BATTLE_ANIMATION_SUB_IN || *effect == BATTLE_ANIMATION_SUBSTITUTE_OUT ||
         *effect == BATTLE_ANIMATION_SUBSTITUTE_IN) &&
        BattleSystem_ShouldShowStatusEffect(battleCtx, battler, *effect) == TRUE) {
        BattleController_EmitPlayStatusEffect(battleSys, battleCtx, battler, *effect);

        lbl_8048CDE8.args[0] = battler;
        lbl_8048CDE8.args[1] = *effect;
        lbl_8048CDE8.args[2] = 0;
        if (*effect == BATTLE_ANIMATION_STAT_BOOST || *effect == BATTLE_ANIMATION_STAT_DROP) {
            lbl_8048CDE8.args[3] = lbl_8048CE28._10;
            lbl_8048CE28._10 = 0;
        } else {
            lbl_8048CDE8.args[3] = 0;
        }
        fn_8016FA4C(0xE, &lbl_8048CDE8);
    }

    return FALSE;
}

static BOOL BtlCmd_PrintRecallMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitRecallMessage(battleSys, battleCtx, battler, battleCtx->selectedPartySlot[battler]);

    return FALSE;
}

static BOOL BtlCmd_PrintSendOutMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitSendOutMessage(battleSys, battleCtx, battler, battleCtx->selectedPartySlot[battler]);

    return FALSE;
}

static BOOL BtlCmd_PrintEncounterMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitBattleStartMessage(battleSys, battleCtx, battler);

    return FALSE;
}

static BOOL BtlCmd_PrintFirstSendOutMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitLeadMonMessage(battleSys, battleCtx, battler);

    return FALSE;
}

static BOOL BtlCmd_PrintBufferedTrainerMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitTrainerMessage(battleSys, battler, battleCtx->msgTemp);

    return FALSE;
}

static BOOL BtlCmd_TryConversion(BattleSystem *battleSys, BattleContext *battleCtx) {
    int numMoves, i, moveType;

    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if (Battler_Ability(battleCtx, battleCtx->attacker) == ABILITY_MULTITYPE) {
        BattleScript_Iter(battleCtx, jumpOnFail);
        return FALSE;
    }

    for (numMoves = 0; numMoves < LEARNED_MOVES_MAX; numMoves++) {
        if (ATTACKING_MON.moves[numMoves] == MOVE_NONE) {
            break;
        }
    }

    // First, check if there are any non-Conversion moves which have a type different from the
    // source Pokemon's types.
    for (i = 0; i < numMoves; i++) {
        if (ATTACKING_MON.moves[i] == MOVE_CONVERSION) {
            continue;
        }

        moveType = MOVE_DATA(ATTACKING_MON.moves[i]).type;
        if (moveType == TYPE_MYSTERY) {
            if (MON_HAS_TYPE(battleCtx->attacker, TYPE_GHOST)) {
                moveType = TYPE_GHOST;
            } else {
                moveType = TYPE_NORMAL;
            }
        }

        if (MON_IS_NOT_TYPE(battleCtx->attacker, moveType)) {
            break;
        }
    }

    if (i == numMoves) { // no such moves
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else {
        do {
            // Get a random non-Conversion move
            do {
                i = LCRNG_Next() % numMoves;
            } while (ATTACKING_MON.moves[i] == MOVE_CONVERSION);

            moveType = MOVE_DATA(ATTACKING_MON.moves[i]).type;

            // Handle Curse as a Ghost-type move for Ghost-type Pokemon
            if (moveType == TYPE_MYSTERY) {
                if (MON_HAS_TYPE(battleCtx->attacker, TYPE_GHOST)) {
                    moveType = TYPE_GHOST;
                } else {
                    moveType = TYPE_NORMAL;
                }
            }
        } while (MON_HAS_TYPE(battleCtx->attacker, moveType));

        ATTACKING_MON.type1 = moveType;
        ATTACKING_MON.type2 = moveType;
        battleCtx->msgTemp = moveType;
    }

    return FALSE;
}

static BOOL BtlCmd_CompareVarToVar(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int op = BattleScript_Read(battleCtx);
    int lhsVar = BattleScript_Read(battleCtx);
    int rhsVar = BattleScript_Read(battleCtx);
    int jump = BattleScript_Read(battleCtx);

    u32 *lhs = (u32 *)BattleScript_VarAddress(battleSys, battleCtx, lhsVar);
    u32 *rhs = (u32 *)BattleScript_VarAddress(battleSys, battleCtx, rhsVar);

    switch (op) {
        case OPCODE_EQU:
            if (*lhs != *rhs) {
                jump = 0;
            }
            break;
        case OPCODE_NEQ:
            if (*lhs == *rhs) {
                jump = 0;
            }
            break;
        case OPCODE_GT:
            if (*lhs <= *rhs) {
                jump = 0;
            }
            break;
        case OPCODE_LTE:
            if (*lhs > *rhs) {
                jump = 0;
            }
            break;
        case OPCODE_FLAG_SET:
            if ((*lhs & *rhs) == FALSE) {
                jump = 0;
            }
            break;
        case OPCODE_FLAG_NOT:
            if (*lhs & *rhs) {
                jump = 0;
            }
            break;
        case OPCODE_AND:
            if ((*lhs & *rhs) != *rhs) {
                jump = 0;
            }
            break;
        default: fn_803D989C(TRUE, "\x95\x73\x90\xB3\x82\xC8\x92\xE8\x8B\x60\x82\xC5\x82\xB7\n"); break;
    }

    if (jump) {
        BattleScript_Iter(battleCtx, jump);
    }

    return FALSE;
}

static BOOL BtlCmd_CompareMonDataToVar(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int op = BattleScript_Read(battleCtx);
    int battler = BattleScript_Read(battleCtx);
    int paramID = BattleScript_Read(battleCtx);
    int rhsVar = BattleScript_Read(battleCtx);
    int jump = BattleScript_Read(battleCtx);

    u32 lhs = BattleMon_Get(battleCtx,
                            BattleScript_Battler(battleSys, battleCtx, battler),
                            (enum BattleMonParam)paramID,
                            NULL);
    u32 *rhs = (u32 *)BattleScript_VarAddress(battleSys, battleCtx, rhsVar);

    switch (op) {
        case OPCODE_EQU:
            if (lhs != *rhs) {
                jump = 0;
            }
            break;
        case OPCODE_NEQ:
            if (lhs == *rhs) {
                jump = 0;
            }
            break;
        case OPCODE_GT:
            if (lhs <= *rhs) {
                jump = 0;
            }
            break;
        case OPCODE_LTE:
            if (lhs > *rhs) {
                jump = 0;
            }
            break;
        case OPCODE_FLAG_SET:
            if ((lhs & *rhs) == FALSE) {
                jump = 0;
            }
            break;
        case OPCODE_FLAG_NOT:
            if (lhs & *rhs) {
                jump = 0;
            }
            break;
        case OPCODE_AND:
            if ((lhs & *rhs) != *rhs) {
                jump = 0;
            }
            break;
        default: fn_803D989C(TRUE, "\x95\x73\x90\xB3\x82\xC8\x92\xE8\x8B\x60\x82\xC5\x82\xB7\n"); break;
    }

    if (jump) {
        BattleScript_Iter(battleCtx, jump);
    }

    return FALSE;
}

static BOOL BtlCmd_AddPayDayMoney(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    battleCtx->msgTemp = battleCtx->payDayCount * battleCtx->prizeMoneyMul;
    if (battleCtx->msgTemp > PAYDAY_MAX) {
        battleCtx->msgTemp = PAYDAY_MAX;
    }

    TrainerInfo_GiveMoney(BattleSystem_GetTrainerInfo(battleSys, BATTLER_US), battleCtx->msgTemp);

    return FALSE;
}

static BOOL BtlCmd_TryLightScreen(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jump = BattleScript_Read(battleCtx);

    int side = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker);

    if (battleCtx->sideConditionsMask[side] & SIDE_CONDITION_LIGHT_SCREEN) {
        BattleScript_Iter(battleCtx, jump);
        battleCtx->moveStatusFlags |= MOVE_STATUS_FAILED;
    } else {
        battleCtx->sideConditionsMask[side] |= SIDE_CONDITION_LIGHT_SCREEN;
        battleCtx->sideConditions[side].lightScreenTurns = NUM_SCREEN_TURNS;
        battleCtx->sideConditions[side].lightScreenUser = battleCtx->attacker;

        if (Battler_HeldItemEffect(battleCtx, battleCtx->attacker) == HOLD_EFFECT_EXTEND_SCREENS) {
            battleCtx->sideConditions[side].lightScreenTurns +=
                Battler_HeldItemPower(battleCtx, battleCtx->attacker, ITEM_POWER_CHECK_ALL);
        }

        battleCtx->msgBuffer.tags = TAG_MOVE_SIDE;
        battleCtx->msgBuffer.params[0] = battleCtx->moveCur;
        battleCtx->msgBuffer.params[1] = battleCtx->attacker;

        if (BattleSystem_CountAliveBattlers(battleSys, battleCtx, TRUE, battleCtx->attacker) == 2) {
            battleCtx->msgBuffer.id = BATTLE_STRING_MOVE_RAISED_YOUR_TEAMS_SPECIAL_DEFENSE_SLIGHTLY;
        } else {
            battleCtx->msgBuffer.id = BATTLE_STRING_MOVE_RAISED_YOUR_TEAMS_SPECIAL_DEFENSE;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_TryReflect(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jump = BattleScript_Read(battleCtx);

    int side = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker);

    if (battleCtx->sideConditionsMask[side] & SIDE_CONDITION_REFLECT) {
        BattleScript_Iter(battleCtx, jump);
        battleCtx->moveStatusFlags |= MOVE_STATUS_FAILED;
    } else {
        battleCtx->sideConditionsMask[side] |= SIDE_CONDITION_REFLECT;
        battleCtx->sideConditions[side].reflectTurns = NUM_SCREEN_TURNS;
        battleCtx->sideConditions[side].reflectUser = battleCtx->attacker;

        if (Battler_HeldItemEffect(battleCtx, battleCtx->attacker) == HOLD_EFFECT_EXTEND_SCREENS) {
            battleCtx->sideConditions[side].reflectTurns +=
                Battler_HeldItemPower(battleCtx, battleCtx->attacker, ITEM_POWER_CHECK_ALL);
        }

        battleCtx->msgBuffer.tags = TAG_MOVE_SIDE;
        battleCtx->msgBuffer.params[0] = battleCtx->moveCur;
        battleCtx->msgBuffer.params[1] = battleCtx->attacker;

        if (BattleSystem_CountAliveBattlers(battleSys, battleCtx, TRUE, battleCtx->attacker) == 2) {
            battleCtx->msgBuffer.id = BATTLE_STRING_MOVE_RAISED_YOUR_TEAMS_DEFENSE_SLIGHTLY;
        } else {
            battleCtx->msgBuffer.id = BATTLE_STRING_MOVE_RAISED_YOUR_TEAMS_DEFENSE;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_TryMist(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jump = BattleScript_Read(battleCtx);

    int side = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker);

    if (battleCtx->sideConditionsMask[side] & SIDE_CONDITION_MIST) {
        BattleScript_Iter(battleCtx, jump);
        battleCtx->moveStatusFlags |= MOVE_STATUS_FAILED;
    } else {
        battleCtx->sideConditionsMask[side] |= SIDE_CONDITION_MIST;
        battleCtx->sideConditions[side].mistTurns = NUM_SCREEN_TURNS;
        battleCtx->sideConditions[side].mistUser = battleCtx->attacker;
    }

    return FALSE;
}

static BOOL BtlCmd_TryOHKOMove(BattleSystem *battleSys, BattleContext *battleCtx) {
    u16 hit;

    BattleScript_Iter(battleCtx, 1);
    battleCtx->battleStatusMask |= SYSCTL_NONSTANDARD_ACC_CHECK;

    if (Battler_IgnorableAbility(battleCtx, battleCtx->attacker, battleCtx->defender, ABILITY_STURDY) == TRUE) {
        battleCtx->moveStatusFlags |= MOVE_STATUS_STURDY;
        lbl_8048CE28._18 = battleCtx->sideEffectMon;
    } else {
        if ((DEFENDING_MON.moveEffectsMask & MOVE_EFFECT_LOCK_ON) == FALSE &&
            Battler_Ability(battleCtx, battleCtx->attacker) != ABILITY_NO_GUARD &&
            Battler_Ability(battleCtx, battleCtx->defender) != ABILITY_NO_GUARD) {
            // The accuracy grows with the level difference.
            hit = CURRENT_MOVE_DATA.accuracy + (ATTACKING_MON.level - DEFENDING_MON.level);

            if (LCRNG_Next() % 100 < hit && ATTACKING_MON.level >= DEFENDING_MON.level) {
                hit = TRUE;
            } else {
                hit = FALSE;
            }
        } else {
            if (((DEFENDING_MON.moveEffectsData.lockOnTarget == battleCtx->attacker &&
                  (DEFENDING_MON.moveEffectsMask & MOVE_EFFECT_LOCK_ON)) ||
                 Battler_Ability(battleCtx, battleCtx->attacker) == ABILITY_NO_GUARD ||
                 Battler_Ability(battleCtx, battleCtx->defender) == ABILITY_NO_GUARD) &&
                ATTACKING_MON.level >= DEFENDING_MON.level) {
                hit = TRUE;
            } else {
                hit = CURRENT_MOVE_DATA.accuracy + (ATTACKING_MON.level - DEFENDING_MON.level);

                if (LCRNG_Next() % 100 < hit && ATTACKING_MON.level >= DEFENDING_MON.level) {
                    hit = TRUE;
                } else {
                    hit = FALSE;
                }
            }

            battleCtx->moveStatusFlags |= MOVE_STATUS_BYPASSED_ACCURACY;
        }

        if (hit) {
            battleCtx->damage = DEFENDING_MON.curHP * -1;
            battleCtx->moveStatusFlags |= MOVE_STATUS_ONE_HIT_KO;
        } else if (ATTACKING_MON.level >= DEFENDING_MON.level) {
            battleCtx->moveStatusFlags |= MOVE_STATUS_MISSED;
        } else {
            battleCtx->moveStatusFlags |= MOVE_STATUS_ONE_HIT_KO_FAILED;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_DivideVarByValue(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int srcVar = BattleScript_Read(battleCtx);
    int divBy = BattleScript_Read(battleCtx);

    int *var = (int *)BattleScript_VarAddress(battleSys, battleCtx, srcVar);
    *var = BattleSystem_Divide(*var, divBy);

    return FALSE;
}

static BOOL BtlCmd_DivideVarByVar(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int srcVar = BattleScript_Read(battleCtx);
    int divVar = BattleScript_Read(battleCtx);

    int *src = (int *)BattleScript_VarAddress(battleSys, battleCtx, srcVar);
    int *div = (int *)BattleScript_VarAddress(battleSys, battleCtx, divVar);

    int signedFloor;
    if (*src < 0) {
        signedFloor = -1;
    } else {
        signedFloor = 1;
    }

    *src /= *div;

    if (*src == 0) {
        *src = signedFloor;
    }

    return FALSE;
}

static BOOL BtlCmd_TryMimic(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if (Move_CanBeMimicked(DEFENDER_LAST_MOVE) == FALSE ||
        (ATTACKING_MON.statusVolatile & VOLATILE_CONDITION_TRANSFORM) ||
        (DEFENDING_MON.statusVolatile & VOLATILE_CONDITION_SUBSTITUTE) || DEFENDER_LAST_MOVE == MOVE_NONE) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else {
        int i;
        int mimicSlot = -1;
        for (i = 0; i < LEARNED_MOVES_MAX; i++) {
            if (ATTACKING_MON.moves[i] == DEFENDER_LAST_MOVE) {
                break;
            }

            if (ATTACKING_MON.moves[i] == MOVE_MIMIC && mimicSlot == -1) {
                mimicSlot = i;
            }
        }

        if (i == LEARNED_MOVES_MAX) {
            battleCtx->msgMoveTemp = DEFENDER_LAST_MOVE;
            ATTACKING_MON.moves[mimicSlot] = battleCtx->msgMoveTemp;

            if (MOVE_DATA(battleCtx->msgMoveTemp).pp < 5) {
                ATTACKING_MON.ppCur[mimicSlot] = MOVE_DATA(battleCtx->msgMoveTemp).pp;
            } else {
                ATTACKING_MON.ppCur[mimicSlot] = 5;
            }

            ATTACKING_MON.moveEffectsData.mimickedMoveSlot |= FlagIndex(mimicSlot);

            if (battleCtx->msgMoveTemp == MOVE_LAST_RESORT) {
                ATTACKING_MON.moveEffectsData.lastResortCount = 0;
            }
        } else {
            BattleScript_Iter(battleCtx, jumpOnFail);
        }
    }

    return FALSE;
}

static BOOL BtlCmd_Metronome(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    while (TRUE) {
        int i;
        u16 move = LCRNG_Next() % NUM_VALID_MOVES + 1;

        for (i = 0; i < LEARNED_MOVES_MAX; i++) {
            if (ATTACKING_MON.moves[i] == move) {
                break;
            }
        }
        if (i != LEARNED_MOVES_MAX) {
            continue;
        }

        if (Move_CanBeMetronomed(move) == FALSE) {
            continue;
        }

        battleCtx->msgMoveTemp = move;
        break;
    }

    return FALSE;
}

static BOOL BtlCmd_TryDisable(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    int moveSlot = Battler_SlotForMove(&DEFENDING_MON, DEFENDER_LAST_MOVE);

    if (DEFENDING_MON.moveEffectsData.disabledMove == MOVE_NONE && moveSlot != LEARNED_MOVES_MAX &&
        DEFENDING_MON.ppCur[moveSlot] && DEFENDER_LAST_MOVE) {
        battleCtx->msgMoveTemp = DEFENDER_LAST_MOVE;
        DEFENDING_MON.moveEffectsData.disabledMove = battleCtx->msgMoveTemp;
        DEFENDING_MON.moveEffectsData.disabledTurns = LCRNG_Next() % 4 + 3;
    } else {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_Counter(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    int lastAttacker = ATTACKER_TURN_FLAGS.physicalDamageLastAttacker;
    int attackingSide = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker);
    int defendingSide = BattleSystem_GetBattlerSide(battleSys, lastAttacker);

    if (ATTACKER_TURN_FLAGS.physicalDamageTakenFrom[lastAttacker] && attackingSide != defendingSide &&
        battleCtx->battleMons[lastAttacker].curHP) {
        battleCtx->damage = ATTACKER_TURN_FLAGS.physicalDamageTakenFrom[lastAttacker] * 2;

        if (battleCtx->sideConditions[defendingSide].followMe && FOLLOW_ME_MON(defendingSide).curHP) {
            battleCtx->defender = FOLLOW_ME_USER(defendingSide);
        } else {
            battleCtx->defender = lastAttacker;
        }

        if (DEFENDING_MON.curHP == 0) {
            battleCtx->defender = BattleSystem_RandomOpponent(battleSys, battleCtx, battleCtx->attacker);

            if (DEFENDING_MON.curHP == 0) {
                battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;
                LOAD_SUBSEQ(BATTLE_SUBSCRIPT_NO_TARGET);
            }
        }

        BattleSystem_DecPPForPressure(battleCtx, battleCtx->attacker, battleCtx->defender);
    } else {
        ATTACKER_SELF_TURN_FLAGS.skipPressureCheck = TRUE;
        battleCtx->moveStatusFlags |= MOVE_STATUS_FAILED;
    }

    return FALSE;
}

static BOOL BtlCmd_MirrorCoat(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    int lastAttacker = ATTACKER_TURN_FLAGS.specialDamageLastAttacker;
    int attackingSide = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker);
    int defendingSide = BattleSystem_GetBattlerSide(battleSys, lastAttacker);

    if (ATTACKER_TURN_FLAGS.specialDamageTakenFrom[lastAttacker] && attackingSide != defendingSide &&
        battleCtx->battleMons[lastAttacker].curHP) {
        battleCtx->damage = ATTACKER_TURN_FLAGS.specialDamageTakenFrom[lastAttacker] * 2;

        if (battleCtx->sideConditions[defendingSide].followMe && FOLLOW_ME_MON(defendingSide).curHP) {
            battleCtx->defender = FOLLOW_ME_USER(defendingSide);
        } else {
            battleCtx->defender = lastAttacker;
        }

        if (DEFENDING_MON.curHP == 0) {
            battleCtx->defender = BattleSystem_RandomOpponent(battleSys, battleCtx, battleCtx->attacker);

            if (DEFENDING_MON.curHP == 0) {
                battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;
                LOAD_SUBSEQ(BATTLE_SUBSCRIPT_NO_TARGET);
            }
        }

        BattleSystem_DecPPForPressure(battleCtx, battleCtx->attacker, battleCtx->defender);
    } else {
        ATTACKER_SELF_TURN_FLAGS.skipPressureCheck = TRUE;
        battleCtx->moveStatusFlags |= MOVE_STATUS_FAILED;
    }

    return FALSE;
}

static BOOL BtlCmd_TryEncore(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    int moveSlot = Battler_SlotForMove(&DEFENDING_MON, DEFENDER_LAST_MOVE);
    if (Move_CanBeEncored(battleCtx, DEFENDER_LAST_MOVE) == FALSE) {
        moveSlot = LEARNED_MOVES_MAX;
    }

    if (DEFENDING_MON.moveEffectsData.encoredMove == MOVE_NONE && moveSlot != LEARNED_MOVES_MAX &&
        DEFENDING_MON.ppCur[moveSlot] && DEFENDER_LAST_MOVE) {
        battleCtx->msgMoveTemp = DEFENDER_LAST_MOVE;
        DEFENDING_MON.moveEffectsData.encoredMove = battleCtx->msgMoveTemp;
        DEFENDING_MON.moveEffectsData.encoredMoveSlot = moveSlot;
        DEFENDING_MON.moveEffectsData.encoredTurns = LCRNG_Next() % 5 + 3;
    } else {
        battleCtx->moveStatusFlags |= MOVE_STATUS_FAILED;
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_TryConversion2(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if (Battler_Ability(battleCtx, battleCtx->attacker) == ABILITY_MULTITYPE) {
        BattleScript_Iter(battleCtx, jumpOnFail);
        return FALSE;
    }

    if (battleCtx->conversion2Move[battleCtx->attacker] &&
        battleCtx->conversion2Battler[battleCtx->attacker] != BATTLER_NONE) {
        // The user of the move must not be locked in a move of several turns.
        if (Move_IsMultiTurn(battleCtx, battleCtx->conversion2Move[battleCtx->attacker]) &&
            (battleCtx->battleMons[battleCtx->conversion2Battler[battleCtx->attacker]].statusVolatile &
             VOLATILE_CONDITION_MOVE_LOCKED)) {
            BattleScript_Iter(battleCtx, jumpOnFail);
            return FALSE;
        }

        u8 atkType, defType, typeMulti;
        int i;
        int moveType = battleCtx->conversion2Type[battleCtx->attacker];
        for (i = 0; i < 1000; i++) {
            // 0xFFFF picks a random entry.
            BattleSystem_TypeMatchup(0xFFFF, &atkType, &defType, &typeMulti);

            if (atkType == moveType && typeMulti <= TYPE_MULTI_NOT_VERY_EFF &&
                MON_IS_NOT_TYPE(battleCtx->attacker, defType)) {
                ATTACKING_MON.type1 = defType;
                ATTACKING_MON.type2 = defType;
                battleCtx->msgTemp = defType;
                return FALSE;
            }
        }

        // The random draws can miss, so go through the whole table.
        i = 0;
        while (BattleSystem_TypeMatchup(i, &atkType, &defType, &typeMulti) == TRUE) {
            if (atkType == moveType && typeMulti <= TYPE_MULTI_NOT_VERY_EFF &&
                MON_IS_NOT_TYPE(battleCtx->attacker, defType)) {
                ATTACKING_MON.type1 = defType;
                ATTACKING_MON.type2 = defType;
                battleCtx->msgTemp = defType;
                return FALSE;
            }

            i++;
        }
    }

    BattleScript_Iter(battleCtx, jumpOnFail);
    return FALSE;
}

static BOOL BtlCmd_TrySketch(BattleSystem *battleSys, BattleContext *battleCtx) {
    int sketchSlot = -1;

    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if ((ATTACKING_MON.statusVolatile & VOLATILE_CONDITION_TRANSFORM) ||
        battleCtx->moveSketched[battleCtx->defender] == MOVE_STRUGGLE ||
        battleCtx->moveSketched[battleCtx->defender] == MOVE_SKETCH ||
        battleCtx->moveSketched[battleCtx->defender] == MOVE_CHATTER ||
        battleCtx->moveSketched[battleCtx->defender] == MOVE_NONE) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else {
        int i;
        for (i = 0; i < LEARNED_MOVES_MAX; i++) {
            if (ATTACKING_MON.moves[i] != MOVE_SKETCH &&
                ATTACKING_MON.moves[i] == battleCtx->moveSketched[battleCtx->defender]) {
                break;
            }

            if (ATTACKING_MON.moves[i] == MOVE_SKETCH && sketchSlot == -1) {
                sketchSlot = i;
            }
        }

        if (i == LEARNED_MOVES_MAX) {
            ATTACKING_MON.moves[sketchSlot] = battleCtx->moveSketched[battleCtx->defender];
            ATTACKING_MON.ppCur[sketchSlot] = MOVE_DATA(battleCtx->moveSketched[battleCtx->defender]).pp;

            BattleController_EmitUpdatePartyMon(battleSys, battleCtx, battleCtx->attacker);
            battleCtx->msgMoveTemp = battleCtx->moveSketched[battleCtx->defender];

            if (battleCtx->msgMoveTemp == MOVE_LAST_RESORT) {
                ATTACKING_MON.moveEffectsData.lastResortCount = 0;
            }
        } else {
            BattleScript_Iter(battleCtx, jumpOnFail);
        }
    }

    return FALSE;
}

static BOOL BtlCmd_TrySleepTalk(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    int jumpOnFail = BattleScript_Read(battleCtx);
    int i;
    int invalidMovesMask = 0;

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (Move_IsInvoker(ATTACKING_MON.moves[i]) || ATTACKING_MON.moves[i] == MOVE_FOCUS_PUNCH ||
            ATTACKING_MON.moves[i] == MOVE_UPROAR || ATTACKING_MON.moves[i] == MOVE_CHATTER ||
            Move_IsMultiTurn(battleCtx, ATTACKING_MON.moves[i])) {
            invalidMovesMask |= FlagIndex(i);
        }
    }

    // A move without PP can still be called.
    invalidMovesMask = BattleSystem_CheckInvalidMoves(battleSys,
                                                      battleCtx,
                                                      battleCtx->attacker,
                                                      invalidMovesMask,
                                                      ~CHECK_INVALID_NO_PP);
    if (invalidMovesMask == STRUGGLING_ALL) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else {
        do {
            i = LCRNG_Next() % LEARNED_MOVES_MAX;
        } while (invalidMovesMask & FlagIndex(i));

        battleCtx->msgMoveTemp = ATTACKING_MON.moves[i];
    }

    return FALSE;
}

// Power of Flail for a number of HP bar pixels, out of 64
/* 0x80405A50 */ static const u8 sHPPixelsToFlailPower[][2] = {
    { 1, 200},
    { 5, 150},
    {12, 100},
    {21,  80},
    {42,  40},
    {64,  20},
};

// TODO Name. The power of Flail and Reversal for the given HP, as in BtlCmd_CalcFlailPower.
s32 fn_803D01BC(u16 curHP, u16 maxHP) {
    int i;
    int curHPPixels = App_PixelCount(curHP, maxHP, 64);
    for (i = 0; i < ARRAY_LENGTH(sHPPixelsToFlailPower); i++) {
        if (curHPPixels <= sHPPixelsToFlailPower[i][0]) {
            break;
        }
    }

    return sHPPixelsToFlailPower[i][1];
}

static BOOL BtlCmd_CalcFlailPower(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    int i;
    int curHPPixels = App_PixelCount(ATTACKING_MON.curHP, ATTACKING_MON.maxHP, 64);
    for (i = 0; i < ARRAY_LENGTH(sHPPixelsToFlailPower); i++) {
        if (curHPPixels <= sHPPixelsToFlailPower[i][0]) {
            break;
        }
    }

    battleCtx->movePower = sHPPixelsToFlailPower[i][1];

    return FALSE;
}

static BOOL BtlCmd_TrySpite(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if (DEFENDER_LAST_MOVE) {
        int moveSlot = Battler_SlotForMove(&DEFENDING_MON, DEFENDER_LAST_MOVE);
        if (moveSlot == LEARNED_MOVES_MAX || DEFENDING_MON.ppCur[moveSlot] == 0) {
            BattleScript_Iter(battleCtx, jumpOnFail);
        } else {
            int dec = 4;
            if (DEFENDING_MON.ppCur[moveSlot] < dec) {
                dec = DEFENDING_MON.ppCur[moveSlot];
            }

            battleCtx->msgMoveTemp = DEFENDER_LAST_MOVE;
            battleCtx->msgTemp = dec;
            DEFENDING_MON.ppCur[moveSlot] -= dec;

            BattleMon_CopyToParty(battleSys, battleCtx, battleCtx->defender);
        }
    } else {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_TryPartyStatusRefresh(BattleSystem *battleSys, BattleContext *battleCtx) {
    u32 battleType = BattleSystem_GetBattleType(battleSys);
    BattleScript_Iter(battleCtx, 1);

    battleCtx->calcTemp = 0;
    if (battleCtx->moveCur == MOVE_HEAL_BELL) {
        battleCtx->msgMoveTemp = battleCtx->moveCur;

        if (Battler_Ability(battleCtx, battleCtx->attacker) != ABILITY_SOUNDPROOF) {
            ATTACKING_MON.status = MON_CONDITION_NONE;
            ATTACKING_MON.statusVolatile &= ~VOLATILE_CONDITION_NIGHTMARE;
        } else {
            battleCtx->calcTemp |= (SOUNDPROOF_SLOT_1 | NO_PARTNER_SLOT_1);
        }

        if (battleType & BATTLE_TYPE_DOUBLES) {
            int partner = BattleScript_Battler(battleSys, battleCtx, BTLSCR_ATTACKER_PARTNER);

            if ((battleCtx->battlersSwitchingMask & FlagIndex(partner)) == FALSE) {
                if (Battler_IgnorableAbility(battleCtx, battleCtx->attacker, partner, ABILITY_SOUNDPROOF) == FALSE) {
                    battleCtx->battleMons[partner].status = MON_CONDITION_NONE;
                    battleCtx->battleMons[partner].statusVolatile &= ~VOLATILE_CONDITION_NIGHTMARE;
                } else {
                    battleCtx->msgBattlerTemp = partner;
                    battleCtx->calcTemp |= (SOUNDPROOF_SLOT_2 | NO_PARTNER_SLOT_2);
                }
            }
        } else {
            battleCtx->calcTemp |= NO_PARTNER_SLOT_2;
        }
    } else {
        ATTACKING_MON.status = MON_CONDITION_NONE;
        ATTACKING_MON.statusVolatile &= ~VOLATILE_CONDITION_NIGHTMARE;

        if (battleType & BATTLE_TYPE_DOUBLES) {
            int partner = BattleScript_Battler(battleSys, battleCtx, BTLSCR_ATTACKER_PARTNER);

            if ((battleCtx->battlersSwitchingMask & FlagIndex(partner)) == FALSE) {
                battleCtx->battleMons[partner].status = MON_CONDITION_NONE;
                battleCtx->battleMons[partner].statusVolatile &= ~VOLATILE_CONDITION_NIGHTMARE;
            }
        } else {
            battleCtx->calcTemp |= NO_PARTNER_SLOT_2;
        }
    }

    BattleController_EmitRefreshPartyStatus(battleSys, battleCtx, battleCtx->attacker, battleCtx->moveCur);

    return FALSE;
}

static BOOL BtlCmd_TryStealItem(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    int jumpStickyHold = BattleScript_Read(battleCtx);

    int battleType = BattleSystem_GetBattleType(battleSys);
    int attackingSide = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker);

    if (BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker) && battleType == BATTLE_TYPE_WILD_MON) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else if (battleCtx->sideConditions[attackingSide].knockedOffItemsMask &
               FlagIndex(battleCtx->selectedPartySlot[battleCtx->attacker])) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else if (Battler_Ability(battleCtx, battleCtx->attacker) == ABILITY_MULTITYPE ||
               Battler_Ability(battleCtx, battleCtx->defender) == ABILITY_MULTITYPE) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else if (DEFENDING_MON.heldItem &&
               Battler_IgnorableAbility(battleCtx, battleCtx->attacker, battleCtx->defender, ABILITY_STICKY_HOLD) ==
                   TRUE) {
        BattleScript_Iter(battleCtx, jumpStickyHold);
    } else if (ATTACKING_MON.heldItem ||
               BattleSystem_CanStealItem(battleSys, battleCtx, battleCtx->defender) == FALSE) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

// The chance of success halves with each use in a row.
/* 0x80642FF8 */ static const u16 sProtectSuccessRate[] = {0xFFFF, 0x7FFF, 0x3FFF, 0x1FFF};

static BOOL BtlCmd_TryProtection(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if (battleCtx->moveProtect[battleCtx->attacker] != MOVE_PROTECT &&
        battleCtx->moveProtect[battleCtx->attacker] != MOVE_DETECT &&
        battleCtx->moveProtect[battleCtx->attacker] != MOVE_ENDURE) {
        ATTACKING_MON.moveEffectsData.protectSuccessTurns = 0;
    }

    int waitingBattlers = 0;
    for (int i = 0; i < BattleSystem_GetMaxBattlers(battleSys); i++) {
        if (battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] != BATTLE_CONTROL_MOVE_END) {
            waitingBattlers++;
        }
    }

    BOOL moreBattlersThisTurn;
    if (waitingBattlers == 1) {
        moreBattlersThisTurn = FALSE;
    } else {
        moreBattlersThisTurn = TRUE;
    }

    if (sProtectSuccessRate[ATTACKING_MON.moveEffectsData.protectSuccessTurns] >= LCRNG_Next() &&
        moreBattlersThisTurn) {
        if (CURRENT_MOVE_DATA.effect == BATTLE_EFFECT_PROTECT) {
            ATTACKER_TURN_FLAGS.protecting = TRUE;
            battleCtx->msgBuffer.id = BATTLE_STRING_POKEMON_PROTECTED_ITSELF_2;
        }

        if (CURRENT_MOVE_DATA.effect == BATTLE_EFFECT_SURVIVE_WITH_1_HP) {
            ATTACKER_TURN_FLAGS.enduring = TRUE;
            battleCtx->msgBuffer.id = BATTLE_STRING_POKEMON_BRACED_ITSELF;
        }

        battleCtx->msgBuffer.tags = TAG_NICKNAME;
        battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->attacker);

        if (ATTACKING_MON.moveEffectsData.protectSuccessTurns < ARRAY_LENGTH(sProtectSuccessRate) - 1) {
            ATTACKING_MON.moveEffectsData.protectSuccessTurns++;
        }
    } else {
        ATTACKING_MON.moveEffectsData.protectSuccessTurns = 0;
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_TrySubstitute(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    int subHP = BattleSystem_Divide(ATTACKING_MON.maxHP, 4);

    if (ATTACKING_MON.curHP <= subHP) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else {
        battleCtx->hpCalcTemp = subHP * -1;
        ATTACKING_MON.moveEffectsData.substituteHP = subHP;
        ATTACKING_MON.statusVolatile &= ~VOLATILE_CONDITION_BIND;
    }

    return FALSE;
}

static BOOL BtlCmd_TryWhirlwind(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    u32 battleType = BattleSystem_GetBattleType(battleSys);

    if (battleType & BATTLE_TYPE_TRAINER) {
        Party *defenderParty;
        Pokemon *mon;
        int defenderPartyCount;
        int eligibleMons = 0;
        int maxActiveMons;
        int i;
        int partyStart;
        int partyEnd;
        int max;
        int selectedSlot1;
        int selectedSlot2;

        defenderParty = BattleSystem_GetParty(battleSys, battleCtx->defender);
        defenderPartyCount = BattleSystem_GetPartyCount(battleSys, battleCtx->defender);

        if ((battleType & BATTLE_TYPE_2vs2) ||
            ((battleType & BATTLE_TYPE_TAG) && BattleSystem_GetBattlerSide(battleSys, battleCtx->defender))) {
            // Two battlers on the side, each with its own trainer.
            partyStart = 0;
            partyEnd = defenderPartyCount;
            max = defenderPartyCount;
            maxActiveMons = 1;
            selectedSlot1 = battleCtx->selectedPartySlot[battleCtx->defender];
            selectedSlot2 = battleCtx->selectedPartySlot[battleCtx->defender];
        } else if (battleType & BATTLE_TYPE_DOUBLES) {
            // Two battlers on the side, both from the same trainer.
            partyStart = 0;
            partyEnd = defenderPartyCount;
            max = defenderPartyCount;
            maxActiveMons = 2;
            selectedSlot1 = battleCtx->selectedPartySlot[battleCtx->defender];
            selectedSlot2 = battleCtx->selectedPartySlot[BattleSystem_GetPartner(battleSys, battleCtx->defender)];
        } else {
            partyStart = 0;
            partyEnd = defenderPartyCount;
            max = defenderPartyCount;
            maxActiveMons = 1;
            selectedSlot1 = battleCtx->selectedPartySlot[battleCtx->defender];
            selectedSlot2 = battleCtx->selectedPartySlot[battleCtx->defender];
        }

        for (i = partyStart; i < partyEnd; i++) {
            mon = Party_GetPokemonBySlotIndex(defenderParty, i);

            if (Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL) &&
                Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == FALSE && Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                eligibleMons++;
            }
        }

        if (eligibleMons <= maxActiveMons) {
            BattleScript_Iter(battleCtx, jumpOnFail);
        } else if (BattleSystem_CanWhirlwind(battleCtx)) {
            do {
                do {
                    i = LCRNG_Next() % max;
                    i += partyStart;
                } while (i == selectedSlot1 || i == selectedSlot2);

                mon = Party_GetPokemonBySlotIndex(defenderParty, i);
            } while (Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL) == SPECIES_NONE ||
                     Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == TRUE ||
                     Pokemon_GetValue(mon, MON_DATA_HP, NULL) == 0);

            battleCtx->switchedPartySlot[battleCtx->defender] = i;
        } else {
            BattleScript_Iter(battleCtx, jumpOnFail);
        }
    } else if (BattleSystem_CanWhirlwind(battleCtx) == FALSE) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_Transform(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    ATTACKING_MON.statusVolatile |= VOLATILE_CONDITION_TRANSFORM;
    ATTACKING_MON.moveEffectsData.disabledMove = MOVE_NONE;
    ATTACKING_MON.moveEffectsData.disabledTurns = 0;
    ATTACKING_MON.moveEffectsData.transformedPID = DEFENDING_MON.personality;
    ATTACKING_MON.moveEffectsData.transformedGender = DEFENDING_MON.gender;
    ATTACKING_MON.moveEffectsData.mimickedMoveSlot = 0;
    ATTACKING_MON.moveEffectsData.lastResortCount = 0;

    u8 *attackerData = (u8 *)&ATTACKING_MON;
    u8 *defenderData = (u8 *)&DEFENDING_MON;

    // Copies the fields up to the ability.
    int i;
    for (i = 0; i < offsetof(BattleMon, ability) + 1; i++) {
        attackerData[i] = defenderData[i];
    }

    ATTACKING_MON.weatherAbilityAnnounced = FALSE;
    ATTACKING_MON.intimidateAnnounced = FALSE;
    ATTACKING_MON.traceAnnounced = FALSE;
    ATTACKING_MON.downloadAnnounced = FALSE;
    ATTACKING_MON.anticipationAnnounced = FALSE;
    ATTACKING_MON.forewarnAnnounced = FALSE;
    ATTACKING_MON.friskAnnounced = FALSE;
    ATTACKING_MON.moldBreakerAnnounced = FALSE;
    ATTACKING_MON.pressureAnnounced = FALSE;
    ATTACKING_MON.moveEffectsData.truant = battleCtx->totalTurns & 1;
    ATTACKING_MON.moveEffectsData.slowStartTurnNumber = battleCtx->totalTurns + 1;
    ATTACKING_MON.slowStartAnnounced = FALSE;
    ATTACKING_MON.slowStartFinished = FALSE;

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (MOVE_DATA(ATTACKING_MON.moves[i]).pp < 5) {
            ATTACKING_MON.ppCur[i] = MOVE_DATA(ATTACKING_MON.moves[i]).pp;
        } else {
            ATTACKING_MON.ppCur[i] = 5;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_TrySpikes(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    int defendingSide = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker) ^ 1;

    if (battleCtx->sideConditions[defendingSide].spikesLayers == 3) {
        ATTACKER_SELF_TURN_FLAGS.skipPressureCheck = TRUE;
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else {
        battleCtx->sideConditionsMask[defendingSide] |= SIDE_CONDITION_SPIKES;
        battleCtx->sideConditions[defendingSide].spikesLayers++;
    }

    return FALSE;
}

static BOOL BtlCmd_CheckSpikes(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int jumpOnFail = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    int side = BattleSystem_GetBattlerSide(battleSys, battler);

    if (battleCtx->sideConditions[side].spikesLayers && battleCtx->battleMons[battler].curHP) {
        battleCtx->hpCalcTemp = (5 - battleCtx->sideConditions[side].spikesLayers) * 2;
        battleCtx->hpCalcTemp = BattleSystem_Divide(battleCtx->battleMons[battler].maxHP * -1, battleCtx->hpCalcTemp);
    } else {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_TryPerishSong(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

    battleCtx->calcTemp = maxBattlers;

    int i;
    int ineligibleBattlers = 0;
    for (i = 0; i < maxBattlers; i++) {
        if ((battleCtx->battleMons[i].moveEffectsMask & MOVE_EFFECT_PERISH_SONG) ||
            battleCtx->battleMons[i].curHP == 0 ||
            Battler_IgnorableAbility(battleCtx, battleCtx->attacker, i, ABILITY_SOUNDPROOF) == TRUE) {
            ineligibleBattlers++;
        } else {
            battleCtx->battleMons[i].moveEffectsMask |= MOVE_EFFECT_PERISH_SONG;
            battleCtx->battleMons[i].moveEffectsData.perishSongTurns = 3;
        }
    }

    if (ineligibleBattlers == maxBattlers) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_GetMonBySpeedOrder(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int dstVar = BattleScript_Read(battleCtx);

    u32 *var = (u32 *)BattleScript_VarAddress(battleSys, battleCtx, dstVar);
    *var = battleCtx->monSpeedOrder[battleCtx->battlerSpeedTemp];

    return FALSE;
}

static BOOL BtlCmd_GoToIfValidMon(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int srcVar = BattleScript_Read(battleCtx);
    int jump = BattleScript_Read(battleCtx);

    u32 *var = (u32 *)BattleScript_VarAddress(battleSys, battleCtx, srcVar);
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

    if (*var < maxBattlers) {
        BattleScript_Iter(battleCtx, jump);
    }

    return FALSE;
}

static BOOL BtlCmd_EndOfTurnWeatherEffect(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);

    battleCtx->scriptTemp = 0;
    battleCtx->hpCalcTemp = 0;

    int type1 = BattleMon_Get(battleCtx, battler, BATTLEMON_TYPE_1, NULL);
    int type2 = BattleMon_Get(battleCtx, battler, BATTLEMON_TYPE_2, NULL);

    if (NO_CLOUD_NINE) {
        if (WEATHER_IS_SAND && type1 != TYPE_ROCK && type2 != TYPE_ROCK && type1 != TYPE_STEEL && type2 != TYPE_STEEL &&
            type1 != TYPE_GROUND && type2 != TYPE_GROUND && battleCtx->battleMons[battler].curHP &&
            Battler_Ability(battleCtx, battler) != ABILITY_SAND_VEIL &&
            (battleCtx->battleMons[battler].moveEffectsMask & MOVE_EFFECT_NO_WEATHER_DAMAGE) == FALSE) {
            battleCtx->msgMoveTemp = MOVE_SANDSTORM;
            battleCtx->hpCalcTemp = BattleSystem_Divide(battleCtx->battleMons[battler].maxHP * -1, 16);
        }

        if (WEATHER_IS_SUN && battleCtx->battleMons[battler].curHP &&
            (battleCtx->battleMons[battler].moveEffectsMask & MOVE_EFFECT_NO_WEATHER_DAMAGE) == FALSE) {
            if (Battler_Ability(battleCtx, battler) == ABILITY_DRY_SKIN ||
                Battler_Ability(battleCtx, battler) == ABILITY_SOLAR_POWER) {
                battleCtx->hpCalcTemp = BattleSystem_Divide(battleCtx->battleMons[battler].maxHP * -1, 8);
            }

            if (Battler_Ability(battleCtx, battler) == ABILITY_SOLAR_POWER) {
                battleCtx->scriptTemp = WEATHER_EFFECT_SOLAR_POWER;
            }
        }

        if (WEATHER_IS_HAIL && battleCtx->battleMons[battler].curHP &&
            (battleCtx->battleMons[battler].moveEffectsMask & MOVE_EFFECT_NO_WEATHER_DAMAGE) == FALSE) {
            if (Battler_Ability(battleCtx, battler) == ABILITY_ICE_BODY) {
                if (battleCtx->battleMons[battler].curHP < battleCtx->battleMons[battler].maxHP) {
                    battleCtx->hpCalcTemp = BattleSystem_Divide(battleCtx->battleMons[battler].maxHP, 16);
                }
            } else if (type1 != TYPE_ICE && type2 != TYPE_ICE &&
                       Battler_Ability(battleCtx, battler) != ABILITY_SNOW_CLOAK) {
                battleCtx->msgMoveTemp = MOVE_HAIL;
                battleCtx->hpCalcTemp = BattleSystem_Divide(battleCtx->battleMons[battler].maxHP * -1, 16);
            }
        }

        if (WEATHER_IS_RAIN) {
            if (battleCtx->battleMons[battler].curHP &&
                battleCtx->battleMons[battler].curHP < battleCtx->battleMons[battler].maxHP &&
                Battler_Ability(battleCtx, battler) == ABILITY_RAIN_DISH) {
                battleCtx->hpCalcTemp = BattleSystem_Divide(battleCtx->battleMons[battler].maxHP, 16);
            }

            if (battleCtx->battleMons[battler].curHP &&
                battleCtx->battleMons[battler].curHP < battleCtx->battleMons[battler].maxHP &&
                Battler_Ability(battleCtx, battler) == ABILITY_DRY_SKIN) {
                battleCtx->hpCalcTemp = BattleSystem_Divide(battleCtx->battleMons[battler].maxHP, 8);
            }

            if (battleCtx->battleMons[battler].curHP && (battleCtx->battleMons[battler].status & MON_CONDITION_ANY) &&
                Battler_Ability(battleCtx, battler) == ABILITY_HYDRATION) {
                if (battleCtx->battleMons[battler].status & MON_CONDITION_SLEEP) {
                    battleCtx->msgTemp = MSGCOND_SLEEP;
                } else if (battleCtx->battleMons[battler].status & MON_CONDITION_ANY_POISON) {
                    battleCtx->msgTemp = MSGCOND_POISON;
                } else if (battleCtx->battleMons[battler].status & MON_CONDITION_BURN) {
                    battleCtx->msgTemp = MSGCOND_BURN;
                } else if (battleCtx->battleMons[battler].status & MON_CONDITION_PARALYSIS) {
                    battleCtx->msgTemp = MSGCOND_PARALYSIS;
                } else {
                    battleCtx->msgTemp = MSGCOND_FREEZE;
                }

                battleCtx->scriptTemp = WEATHER_EFFECT_HYDRATION;
                lbl_8048CE28._0C = battler;
            }
        }
    }

    return FALSE;
}

static BOOL BtlCmd_CalcRolloutPower(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    ATTACKER_SELF_TURN_FLAGS.repeatedMoveCount = ATTACKING_MON.moveEffectsData.rolloutCount;

    if ((ATTACKING_MON.statusVolatile & VOLATILE_CONDITION_MOVE_LOCKED) == FALSE) {
        Battler_LockMoveChoice(battleSys, battleCtx, battleCtx->attacker);
        ATTACKING_MON.moveEffectsData.rolloutCount = 5;
    }

    if (--ATTACKING_MON.moveEffectsData.rolloutCount == 0) {
        Battler_UnlockMoveChoice(battleSys, battleCtx, battleCtx->attacker);
    }

    battleCtx->movePower = CURRENT_MOVE_DATA.power;

    int i, exponent = 5 - ATTACKING_MON.moveEffectsData.rolloutCount;
    for (i = 1; i < exponent; i++) {
        battleCtx->movePower *= 2;
    }

    if (ATTACKING_MON.statusVolatile & VOLATILE_CONDITION_DEFENSE_CURL) {
        battleCtx->movePower *= 2;
    }

    return FALSE;
}

static BOOL BtlCmd_CalcFuryCutterPower(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    if (ATTACKING_MON.moveEffectsData.furyCutterCount < 5) {
        ATTACKING_MON.moveEffectsData.furyCutterCount++;
    }

    battleCtx->movePower = CURRENT_MOVE_DATA.power;

    for (int i = 1; i < ATTACKING_MON.moveEffectsData.furyCutterCount; i++) {
        battleCtx->movePower *= 2;
    }

    return FALSE;
}

static BOOL BtlCmd_TryAttract(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if (battleCtx->battleMons[battleCtx->msgBattlerTemp].gender ==
            battleCtx->battleMons[battleCtx->sideEffectMon].gender ||
        (battleCtx->battleMons[battleCtx->sideEffectMon].statusVolatile & VOLATILE_CONDITION_ATTRACT) ||
        battleCtx->battleMons[battleCtx->msgBattlerTemp].gender == GENDER_NONE ||
        battleCtx->battleMons[battleCtx->sideEffectMon].gender == GENDER_NONE) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else {
        battleCtx->battleMons[battleCtx->sideEffectMon].statusVolatile |= FlagIndex(battleCtx->msgBattlerTemp)
                                                                       << VOLATILE_CONDITION_ATTRACT_SHIFT;
    }

    return FALSE;
}

static BOOL BtlCmd_TrySafeguard(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    int side = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker);

    if (battleCtx->sideConditionsMask[side] & SIDE_CONDITION_SAFEGUARD) {
        BattleScript_Iter(battleCtx, jumpOnFail);
        battleCtx->moveStatusFlags |= MOVE_STATUS_FAILED;
    } else {
        battleCtx->sideConditionsMask[side] |= SIDE_CONDITION_SAFEGUARD;
        battleCtx->sideConditions[side].safeguardTurns = 5;
        battleCtx->sideConditions[side].safeguardUser = battleCtx->attacker;
        battleCtx->msgBuffer.tags = TAG_NONE_SIDE_CONSCIOUS;
        battleCtx->msgBuffer.params[0] = battleCtx->attacker;
        battleCtx->msgBuffer.id = BATTLE_STRING_YOUR_TEAM_BECAME_CLOAKED_IN_A_MYSTICAL_VEIL;
    }

    return FALSE;
}

static BOOL BtlCmd_Present(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpIfHeal = BattleScript_Read(battleCtx);
    int rnd = LCRNG_Next() & 0xFF;

    if (rnd < (255 * 40 / 100)) {
        battleCtx->movePower = 40;
    } else if (rnd < (255 * 70 / 100)) {
        battleCtx->movePower = 80;
    } else if (rnd < (255 * 80 / 100)) {
        battleCtx->movePower = 120;
    } else {
        battleCtx->hpCalcTemp = BattleSystem_Divide(DEFENDING_MON.maxHP, 4);
        BattleScript_Iter(battleCtx, jumpIfHeal);
    }

    return FALSE;
}

static BOOL BtlCmd_CalcMagnitudePower(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    if (battleCtx->magnitude == 0) {
        battleCtx->magnitude = LCRNG_Next() % 100;

        if (battleCtx->magnitude < 5) {
            battleCtx->movePower = 10;
            battleCtx->magnitude = 4;
        } else if (battleCtx->magnitude < 15) {
            battleCtx->movePower = 30;
            battleCtx->magnitude = 5;
        } else if (battleCtx->magnitude < 35) {
            battleCtx->movePower = 50;
            battleCtx->magnitude = 6;
        } else if (battleCtx->magnitude < 65) {
            battleCtx->movePower = 70;
            battleCtx->magnitude = 7;
        } else if (battleCtx->magnitude < 85) {
            battleCtx->movePower = 90;
            battleCtx->magnitude = 8;
        } else if (battleCtx->magnitude < 95) {
            battleCtx->movePower = 110;
            battleCtx->magnitude = 9;
        } else {
            battleCtx->movePower = 150;
            battleCtx->magnitude = 10;
        }
    }

    battleCtx->msgTemp = battleCtx->magnitude;

    return FALSE;
}

static BOOL BtlCmd_TryReplaceFaintedMon(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    BOOL openPartyList = BattleScript_Read(battleCtx);
    int jumpOnFail = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);

    if (BattleSystem_AnyReplacementMons(battleSys, battleCtx, battler) == FALSE) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else if (openPartyList == TRUE) {
        battleCtx->battlerStatusFlags[battler] |= BATTLER_STATUS_SWITCHING;
    }

    return FALSE;
}

static BOOL BtlCmd_RapidSpin(BattleSystem *battleSys, BattleContext *battleCtx) {
    int side = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker);

    if (ATTACKING_MON.statusVolatile & VOLATILE_CONDITION_BIND) {
        ATTACKING_MON.statusVolatile &= ~VOLATILE_CONDITION_BIND;
        battleCtx->msgBattlerTemp = ATTACKING_MON.moveEffectsData.bindTarget;
        battleCtx->msgMoveTemp = ATTACKING_MON.moveEffectsData.bindingMove;
        BattleSystem_CallScript(battleCtx, NARC_BATTLE_SUB_SEQ, BATTLE_SUBSCRIPT_BREAK_BIND_EFFECT);

        return FALSE;
    }

    if (ATTACKING_MON.moveEffectsMask & MOVE_EFFECT_LEECH_SEED) {
        ATTACKING_MON.moveEffectsMask &= ~MOVE_EFFECT_LEECH_SEED;
        ATTACKING_MON.moveEffectsMask &= ~MOVE_EFFECT_LEECH_SEED_RECIPIENT;
        battleCtx->msgMoveTemp = MOVE_LEECH_SEED;
        BattleSystem_CallScript(battleCtx, NARC_BATTLE_SUB_SEQ, BATTLE_SUBSCRIPT_BLOW_AWAY_HAZARDS);

        return FALSE;
    }

    if (battleCtx->sideConditions[side].spikesLayers) {
        battleCtx->sideConditionsMask[side] &= ~SIDE_CONDITION_SPIKES;
        battleCtx->sideConditions[side].spikesLayers = 0;
        battleCtx->msgMoveTemp = MOVE_SPIKES;
        BattleSystem_CallScript(battleCtx, NARC_BATTLE_SUB_SEQ, BATTLE_SUBSCRIPT_BLOW_AWAY_HAZARDS);

        return FALSE;
    }

    if (battleCtx->sideConditions[side].toxicSpikesLayers) {
        battleCtx->sideConditionsMask[side] &= ~SIDE_CONDITION_TOXIC_SPIKES;
        battleCtx->sideConditions[side].toxicSpikesLayers = 0;
        battleCtx->msgMoveTemp = MOVE_TOXIC_SPIKES;
        BattleSystem_CallScript(battleCtx, NARC_BATTLE_SUB_SEQ, BATTLE_SUBSCRIPT_BLOW_AWAY_HAZARDS);

        return FALSE;
    }

    if (battleCtx->sideConditionsMask[side] & SIDE_CONDITION_STEALTH_ROCK) {
        battleCtx->sideConditionsMask[side] &= ~SIDE_CONDITION_STEALTH_ROCK;
        battleCtx->msgMoveTemp = MOVE_STEALTH_ROCK;
        BattleSystem_CallScript(battleCtx, NARC_BATTLE_SUB_SEQ, BATTLE_SUBSCRIPT_BLOW_AWAY_HAZARDS);

        return FALSE;
    }

    BattleScript_Iter(battleCtx, 1);

    return FALSE;
}

static BOOL BtlCmd_WeatherHPRecovery(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    if (NO_WEATHER) {
        battleCtx->hpCalcTemp = ATTACKING_MON.maxHP / 2;
    } else if (WEATHER_IS_SUN) {
        battleCtx->hpCalcTemp = BattleSystem_Divide(ATTACKING_MON.maxHP * 20, 30);
    } else {
        battleCtx->hpCalcTemp = BattleSystem_Divide(ATTACKING_MON.maxHP, 4);
    }

    return FALSE;
}

static BOOL BtlCmd_CalcHiddenPowerParams(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    battleCtx->movePower = ((ATTACKING_MON.hpIV & 2) >> 1) | (ATTACKING_MON.attackIV & 2) |
                           ((ATTACKING_MON.defenseIV & 2) << 1) | ((ATTACKING_MON.speedIV & 2) << 2) |
                           ((ATTACKING_MON.spAttackIV & 2) << 3) | ((ATTACKING_MON.spDefenseIV & 2) << 4);

    battleCtx->moveType = (ATTACKING_MON.hpIV & 1) | ((ATTACKING_MON.attackIV & 1) << 1) |
                          ((ATTACKING_MON.defenseIV & 1) << 2) | ((ATTACKING_MON.speedIV & 1) << 3) |
                          ((ATTACKING_MON.spAttackIV & 1) << 4) | ((ATTACKING_MON.spDefenseIV & 1) << 5);

    battleCtx->movePower = battleCtx->movePower * 40 / 63 + 30;
    battleCtx->moveType = battleCtx->moveType * 15 / 63 + 1;

    if (battleCtx->moveType >= TYPE_MYSTERY) {
        battleCtx->moveType++;
    }

    return FALSE;
}

static BOOL BtlCmd_CopyStatStages(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    for (int i = BATTLE_STAT_HP; i < BATTLE_STAT_MAX; i++) {
        ATTACKING_MON.statBoosts[i] = DEFENDING_MON.statBoosts[i];
    }

    ATTACKING_MON.statusVolatile |= (DEFENDING_MON.statusVolatile & VOLATILE_CONDITION_FOCUS_ENERGY);

    return FALSE;
}

static BOOL BtlCmd_TryFutureSight(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if (battleCtx->fieldConditions.futureSightTurns[battleCtx->defender] == 0) {
        int side = BattleSystem_GetBattlerSide(battleSys, battleCtx->defender);
        battleCtx->sideConditionsMask[side] |= SIDE_CONDITION_FUTURE_SIGHT;
        battleCtx->fieldConditions.futureSightTurns[battleCtx->defender] = 3;
        battleCtx->fieldConditions.futureSightMove[battleCtx->defender] = battleCtx->moveCur;
        battleCtx->fieldConditions.futureSightAttacker[battleCtx->defender] = battleCtx->attacker;

        // The damage is set now, without type effectiveness nor critical hit.
        int damage = BattleSystem_CalcMoveDamage(battleSys,
                                                 battleCtx,
                                                 battleCtx->moveCur,
                                                 battleCtx->sideConditionsMask[side],
                                                 battleCtx->fieldConditionsMask,
                                                 0,
                                                 0,
                                                 battleCtx->attacker,
                                                 battleCtx->defender,
                                                 1) *
                   -1;
        battleCtx->fieldConditions.futureSightDamage[battleCtx->defender] =
            BattleSystem_CalcDamageVariance(battleCtx, damage);

        if (ATTACKER_TURN_FLAGS.helpingHand) {
            battleCtx->fieldConditions.futureSightDamage[battleCtx->defender] =
                battleCtx->fieldConditions.futureSightDamage[battleCtx->defender] * 15 / 10;
        }
    } else {
        lbl_8048CDE8.args[0] = battleCtx->defender;
        fn_8016FA4C(0x14, &lbl_8048CDE8);
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_CheckMoveHit(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inAttacker = BattleScript_Read(battleCtx);
    int inDefender = BattleScript_Read(battleCtx);
    int inMoveSrc = BattleScript_Read(battleCtx);
    int jumpOnMiss = BattleScript_Read(battleCtx);

    int attacker = BattleScript_Battler(battleSys, battleCtx, inAttacker);
    int defender = BattleScript_Battler(battleSys, battleCtx, inDefender);
    int move = BattleMessage_MoveTag(battleCtx, inMoveSrc);

    BattleControllerPlayer_CheckMoveHit(battleSys, battleCtx, attacker, defender, move);
    if (battleCtx->moveStatusFlags & MOVE_STATUS_DID_NOT_HIT) {
        BattleScript_Iter(battleCtx, jumpOnMiss);
        lbl_8048CDE8.args[0] = defender;
        fn_8016FA4C(0xB, &lbl_8048CDE8);
    }

    return FALSE;
}

static BOOL BtlCmd_TryTeleport(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpIfTrapped = BattleScript_Read(battleCtx);

    if (Battler_IsTrappedMsg(battleSys, battleCtx, battleCtx->attacker, NULL)) {
        BattleScript_Iter(battleCtx, jumpIfTrapped);
    }

    return FALSE;
}

// Whether a party member takes part in Beat Up: the one in battle, or one that has HP, is no egg and has no status.
#define BEAT_UP_ELIGIBLE_MON(mon)                                                                                      \
    (battleCtx->beatUpCounter == battleCtx->selectedPartySlot[battleCtx->attacker] ||                                  \
     (Pokemon_GetValue(mon, MON_DATA_HP, NULL) != 0 &&                                                                 \
      Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_NONE &&                                          \
      Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_EGG &&                                           \
      Pokemon_GetValue(mon, MON_DATA_STATUS, NULL) == MON_CONDITION_NONE))

static BOOL BtlCmd_BeatUp(BattleSystem *battleSys, BattleContext *battleCtx) {
    int partyCount;
    int species;
    int form;
    int level;
    Pokemon *mon;

    BattleScript_Iter(battleCtx, 1);

    partyCount = BattleSystem_GetPartyCount(battleSys, battleCtx->attacker);

    if (battleCtx->multiHitNumHits == 0) {
        battleCtx->multiHitNumHits = 2;
        battleCtx->multiHitAccuracyCheck = SYSCTL_MULTI_HIT_MOVE;
        battleCtx->beatUpCounter = 0;

        while (TRUE) {
            mon = BattleSystem_GetPartyPokemon(battleSys, battleCtx->attacker, battleCtx->beatUpCounter);
            if (BEAT_UP_ELIGIBLE_MON(mon)) {
                break;
            }

            battleCtx->beatUpCounter++;
        }
    }

    mon = BattleSystem_GetPartyPokemon(battleSys, battleCtx->attacker, battleCtx->beatUpCounter);
    species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    form = Pokemon_GetValue(mon, MON_DATA_FORM, NULL);
    level = Pokemon_GetValue(mon, MON_DATA_LEVEL, NULL);

    battleCtx->damage = SpeciesData_GetFormValue(species, form, SPECIES_DATA_BASE_ATK);
    battleCtx->damage *= CURRENT_MOVE_DATA.power;
    battleCtx->damage *= (level * 2 / 5) + 2;
    battleCtx->damage /= SpeciesData_GetFormValue(DEFENDING_MON.species, DEFENDING_MON.formNum, SPECIES_DATA_BASE_DEF);
    battleCtx->damage /= 50;
    battleCtx->damage += 2;
    battleCtx->damage *= battleCtx->criticalMul;

    if (ATTACKER_TURN_FLAGS.helpingHand) {
        battleCtx->damage = battleCtx->damage * 15 / 10;
    }

    battleCtx->damage = BattleSystem_CalcDamageVariance(battleCtx, battleCtx->damage);
    battleCtx->damage *= -1;

    battleCtx->msgBuffer.id = BATTLE_STRING_POKEMONS_BEAT_UP_ATTACK;
    battleCtx->msgBuffer.tags = TAG_NICKNAME;
    battleCtx->msgBuffer.params[0] = battleCtx->attacker | (battleCtx->beatUpCounter << 8);

    battleCtx->beatUpCounter++;
    battleCtx->multiHitCounter = 2;

    if (battleCtx->beatUpCounter < partyCount) {
        while (TRUE) {
            mon = BattleSystem_GetPartyPokemon(battleSys, battleCtx->attacker, battleCtx->beatUpCounter);
            if (BEAT_UP_ELIGIBLE_MON(mon)) {
                break;
            }

            battleCtx->beatUpCounter++;

            if (battleCtx->beatUpCounter >= partyCount) {
                battleCtx->multiHitCounter = 1;
                break;
            }
        }
    } else {
        battleCtx->multiHitCounter = 1;
    }

    return FALSE;
}

static BOOL BtlCmd_FollowMe(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    int side = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker);
    battleCtx->sideConditions[side].followMe = TRUE;
    FOLLOW_ME_USER(side) = battleCtx->attacker;

    return FALSE;
}

static BOOL BtlCmd_TryHelpingHand(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    int battleType = BattleSystem_GetBattleType(battleSys);

    if (battleType & BATTLE_TYPE_DOUBLES) {
        int partner = BattleScript_Battler(battleSys, battleCtx, BTLSCR_ATTACKER_PARTNER);
        if ((battleCtx->battlersSwitchingMask & FlagIndex(partner)) == FALSE &&
            battleCtx->battlerActions[partner][BATTLE_ACTION_PICK_COMMAND] != BATTLE_CONTROL_MOVE_END &&
            battleCtx->battleMons[partner].curHP && ATTACKER_TURN_FLAGS.helpingHand == FALSE &&
            battleCtx->turnFlags[partner].helpingHand == FALSE) {
            battleCtx->msgBattlerTemp = partner;
            battleCtx->turnFlags[partner].helpingHand = TRUE;
        } else {
            BattleScript_Iter(battleCtx, jumpOnFail);
        }
    } else {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_TrySwapItems(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    int jumpStickyHold = BattleScript_Read(battleCtx);

    u32 battleType = BattleSystem_GetBattleType(battleSys);
    int attacking = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker);
    int defending = BattleSystem_GetBattlerSide(battleSys, battleCtx->defender);

    if (BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker) && battleType == BATTLE_TYPE_WILD_MON) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else if ((battleCtx->sideConditions[attacking].knockedOffItemsMask &
                FlagIndex(battleCtx->selectedPartySlot[battleCtx->attacker])) ||
               (battleCtx->sideConditions[defending].knockedOffItemsMask &
                FlagIndex(battleCtx->selectedPartySlot[battleCtx->defender]))) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else if ((ATTACKING_MON.heldItem == ITEM_NONE && DEFENDING_MON.heldItem == ITEM_NONE) ||
               BattleSystem_NotHoldingMail(battleCtx, battleCtx->attacker) == FALSE ||
               BattleSystem_NotHoldingMail(battleCtx, battleCtx->defender) == FALSE) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else if (Battler_IgnorableAbility(battleCtx, battleCtx->attacker, battleCtx->defender, ABILITY_STICKY_HOLD) ==
               TRUE) {
        BattleScript_Iter(battleCtx, jumpStickyHold);
    }

    return FALSE;
}

static BOOL BtlCmd_TryWish(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if (battleCtx->fieldConditions.wishTurns[battleCtx->attacker]) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else {
        battleCtx->fieldConditions.wishTurns[battleCtx->attacker] = 2;
        battleCtx->fieldConditions.wishTarget[battleCtx->attacker] = battleCtx->selectedPartySlot[battleCtx->attacker];
    }

    return FALSE;
}

static BOOL BtlCmd_TryAssist(BattleSystem *battleSys, BattleContext *battleCtx) {
    int jumpOnFail;
    u16 moves[MAX_PARTY_SIZE * LEARNED_MOVES_MAX], move;
    int i, j;
    int partyCount;
    int numMoves;
    Pokemon *mon;

    BattleScript_Iter(battleCtx, 1);
    jumpOnFail = BattleScript_Read(battleCtx);
    numMoves = 0;
    partyCount = BattleSystem_GetPartyCount(battleSys, battleCtx->attacker);

    for (i = 0; i < partyCount; i++) {
        if (i == battleCtx->selectedPartySlot[battleCtx->attacker]) {
            continue;
        }

        mon = BattleSystem_GetPartyPokemon(battleSys, battleCtx->attacker, i);
        if (Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_NONE &&
            Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_EGG) {
            for (j = 0; j < LEARNED_MOVES_MAX; j++) {
                move = Pokemon_GetValue(mon, MON_DATA_MOVE1 + j, NULL);
                if (Move_IsInvoker(move) == FALSE && Move_CanBeMetronomed(move) == TRUE) {
                    moves[numMoves] = move;
                    numMoves++;
                }
            }
        }
    }

    if (numMoves) {
        battleCtx->msgMoveTemp = moves[LCRNG_Next() % numMoves];
    } else {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_TrySetMagicCoat(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    int i;
    u32 numBattlers = 0;

    for (i = 0; i < BattleSystem_GetMaxBattlers(battleSys); i++) {
        if (battleCtx->battleMons[i].curHP) {
            numBattlers++;
        }
    }

    if (battleCtx->turnOrderCounter == numBattlers - 1) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else {
        ATTACKER_TURN_FLAGS.magicCoat = TRUE;
    }

    return FALSE;
}

static BOOL BtlCmd_MagicCoat(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    int target = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker);
    int attacker = battleCtx->attacker;

    battleCtx->magicCoatMon = attacker;
    battleCtx->attacker = battleCtx->defender;

    if (battleCtx->sideConditions[target].followMe && FOLLOW_ME_MON(target).curHP) {
        battleCtx->defender = FOLLOW_ME_USER(target);
    } else if (CURRENT_MOVE_DATA.range == RANGE_ADJACENT_OPPONENTS || CURRENT_MOVE_DATA.range == RANGE_ALL_ADJACENT) {
        battleCtx->defender = attacker;
    } else {
        target = BattleSystem_Defender(battleSys,
                                       battleCtx,
                                       battleCtx->attacker,
                                       battleCtx->moveCur,
                                       TRUE,
                                       RANGE_SINGLE_TARGET);
        if (battleCtx->selfTurnFlags[target].lightningRodActivated ||
            battleCtx->selfTurnFlags[target].stormDrainActivated) {
            battleCtx->defender = target;
        } else {
            battleCtx->defender = attacker;
        }
    }

    battleCtx->battleStatusMask2 |= SYSCTL_MAGIC_COAT_REFLECTED;

    return FALSE;
}

static BOOL BtlCmd_CalcRevengePowerMul(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    if ((ATTACKER_TURN_FLAGS.physicalDamageTakenFrom[battleCtx->defender] &&
         (ATTACKER_TURN_FLAGS.physicalDamageAttackerMask & FlagIndex(battleCtx->defender))) ||
        (ATTACKER_TURN_FLAGS.specialDamageTakenFrom[battleCtx->defender] &&
         (ATTACKER_TURN_FLAGS.specialDamageAttackerMask & FlagIndex(battleCtx->defender)))) {
        battleCtx->powerMul = 20;
    } else {
        battleCtx->powerMul = 10;
    }

    return FALSE;
}

static BOOL BtlCmd_TryBreakScreens(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpIfNoScreens = BattleScript_Read(battleCtx);
    int defending = BattleSystem_GetBattlerSide(battleSys, battleCtx->defender);

    lbl_8048CE28._20 = 0;
    if (battleCtx->sideConditionsMask[defending] & SIDE_CONDITION_REFLECT) {
        lbl_8048CE28._20 |= SIDE_CONDITION_REFLECT;
    }
    if (battleCtx->sideConditionsMask[defending] & SIDE_CONDITION_LIGHT_SCREEN) {
        lbl_8048CE28._20 |= SIDE_CONDITION_LIGHT_SCREEN;
    }

    if ((battleCtx->sideConditionsMask[defending] & SIDE_CONDITION_REFLECT) ||
        (battleCtx->sideConditionsMask[defending] & SIDE_CONDITION_LIGHT_SCREEN)) {
        battleCtx->sideConditionsMask[defending] &= ~SIDE_CONDITION_REFLECT;
        battleCtx->sideConditionsMask[defending] &= ~SIDE_CONDITION_LIGHT_SCREEN;
        battleCtx->sideConditions[defending].reflectTurns = 0;
        battleCtx->sideConditions[defending].lightScreenTurns = 0;
    } else {
        BattleScript_Iter(battleCtx, jumpIfNoScreens);
    }

    return FALSE;
}

static BOOL BtlCmd_TryYawn(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if (DEFENDING_MON.moveEffectsMask & MOVE_EFFECT_YAWN) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else {
        DEFENDING_MON.moveEffectsMask |= (1 << (MOVE_EFFECT_YAWN_SHIFT + 1));
    }

    return FALSE;
}

static BOOL BtlCmd_TryKnockOff(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    int defending = BattleSystem_GetBattlerSide(battleSys, battleCtx->defender);

    if (DEFENDING_MON.heldItem &&
        Battler_IgnorableAbility(battleCtx, battleCtx->attacker, battleCtx->defender, ABILITY_STICKY_HOLD) == TRUE) {
        battleCtx->msgBuffer.id = BATTLE_STRING_POKEMONS_ABILITY_MADE_MOVE_INEFFECTIVE;
        battleCtx->msgBuffer.tags = TAG_NICKNAME_ABILITY_MOVE;
        battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->defender);
        battleCtx->msgBuffer.params[1] = DEFENDING_MON.ability;
        battleCtx->msgBuffer.params[2] = battleCtx->moveCur;
    } else if (DEFENDING_MON.heldItem) {
        battleCtx->msgBuffer.id = BATTLE_STRING_POKEMON_KNOCKED_OFF_POKEMONS_ITEM;
        battleCtx->msgBuffer.tags = TAG_NICKNAME_NICKNAME_ITEM;
        battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->attacker);
        battleCtx->msgBuffer.params[1] = BattleSystem_NicknameTag(battleCtx, battleCtx->defender);
        battleCtx->msgBuffer.params[2] = DEFENDING_MON.heldItem;

        DEFENDING_MON.heldItem = ITEM_NONE;
        battleCtx->sideConditions[defending].knockedOffItemsMask |=
            FlagIndex(battleCtx->selectedPartySlot[battleCtx->defender]);
    } else {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_CalcHPFalloffPower(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    if (battleCtx->movePower == 0) {
        battleCtx->movePower = CURRENT_MOVE_DATA.power * ATTACKING_MON.curHP / ATTACKING_MON.maxHP;

        if (battleCtx->movePower == 0) {
            battleCtx->movePower = 1;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_TryImprison(BattleSystem *battleSys, BattleContext *battleCtx) {
    int jumpOnFail;
    int attackingSide;
    int i, j;
    int battler, maxBattlers;
    int defender1, defender2;

    BattleScript_Iter(battleCtx, 1);
    jumpOnFail = BattleScript_Read(battleCtx);

    defender1 = BattleSystem_GetEnemyInSlot(battleSys, battleCtx->attacker, ENEMY_IN_SLOT_RIGHT);
    defender2 = BattleSystem_GetEnemyInSlot(battleSys, battleCtx->attacker, ENEMY_IN_SLOT_LEFT);

    battleCtx->battleMons[defender1].moveEffectsMask |= MOVE_EFFECT_IMPRISONED;
    battleCtx->battleMons[defender2].moveEffectsMask |= MOVE_EFFECT_IMPRISONED;

    if (ATTACKING_MON.moveEffectsMask & MOVE_EFFECT_IMPRISON) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else {
        attackingSide = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker);
        maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

        // The attacker must know at least one move that an opponent also knows.
        for (battler = 0; battler < maxBattlers; battler++) {
            if (attackingSide != BattleSystem_GetBattlerSide(battleSys, battler)) {
                for (i = 0; i < LEARNED_MOVES_MAX; i++) {
                    for (j = 0; j < LEARNED_MOVES_MAX; j++) {
                        if (ATTACKING_MON.moves[i] == battleCtx->battleMons[battler].moves[j] &&
                            ATTACKING_MON.moves[i] && battleCtx->battleMons[battler].moves[j]) {
                            break;
                        }
                    }

                    if (j != LEARNED_MOVES_MAX) {
                        break;
                    }
                }

                if (j != LEARNED_MOVES_MAX) {
                    break;
                }
            }
        }

        if (battler == maxBattlers) {
            BattleScript_Iter(battleCtx, jumpOnFail);
        } else {
            ATTACKING_MON.moveEffectsMask |= MOVE_EFFECT_IMPRISON;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_TryGrudge(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    int defending = BattleSystem_GetBattlerSide(battleSys, battleCtx->defender);

    if ((FAINTED_MON.moveEffectsMask & MOVE_EFFECT_GRUDGE) &&
        BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker) !=
            BattleSystem_GetBattlerSide(battleSys, battleCtx->faintedMon) &&
        ATTACKING_MON.curHP && battleCtx->moveTemp != MOVE_STRUGGLE) {
        int moveSlot = ATTACKER_MOVE_SLOT;
        ATTACKING_MON.ppCur[moveSlot] = 0;
        battleCtx->msgMoveTemp = ATTACKING_MON.moves[moveSlot];

        BattleMon_CopyToParty(battleSys, battleCtx, battleCtx->attacker);
    } else {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_TrySnatch(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    int i;
    u32 numBattlers = 0;

    for (i = 0; i < BattleSystem_GetMaxBattlers(battleSys); i++) {
        if (battleCtx->battleMons[i].curHP) {
            numBattlers++;
        }
    }

    if (battleCtx->turnOrderCounter == numBattlers - 1) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else {
        ATTACKER_TURN_FLAGS.snatching = TRUE;
    }

    return FALSE;
}

/* 0x80405A5C */ static const u16 sWeightToPower[][2] = {
    {   100,     20},
    {   250,     40},
    {   500,     60},
    {  1000,     80},
    {  2000,    100},
    {0xFFFF, 0xFFFF},
};

// TODO Name. The power Low Kick and Grass Knot get from the weight of the target, as in BtlCmd_CalcWeightBasedPower.
s32 fn_803D3400(u16 weight) {
    int i = 0;

    for (; sWeightToPower[i][0] != 0xFFFF; i++) {
        if (sWeightToPower[i][0] >= weight) {
            break;
        }
    }

    if (sWeightToPower[i][0] != 0xFFFF) {
        return sWeightToPower[i][1];
    } else {
        return 120;
    }
}

static BOOL BtlCmd_CalcWeightBasedPower(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    int i = 0;
    int monWeight = DEFENDING_MON.weight;

    for (; sWeightToPower[i][0] != 0xFFFF; i++) {
        if (sWeightToPower[i][0] >= monWeight) {
            break;
        }
    }

    if (sWeightToPower[i][0] != 0xFFFF) {
        battleCtx->movePower = sWeightToPower[i][1];
    } else {
        battleCtx->movePower = 120;
    }

    return FALSE;
}

static BOOL BtlCmd_CalcWeatherBallParams(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    if (NO_CLOUD_NINE) {
        if (battleCtx->fieldConditionsMask & FIELD_CONDITION_WEATHER) {
            battleCtx->movePower = CURRENT_MOVE_DATA.power * 2;

            if (WEATHER_IS_RAIN) {
                battleCtx->moveType = TYPE_WATER;
            }

            if (WEATHER_IS_SAND) {
                battleCtx->moveType = TYPE_ROCK;
            }

            if (WEATHER_IS_SUN) {
                battleCtx->moveType = TYPE_FIRE;
            }

            if (WEATHER_IS_HAIL) {
                battleCtx->moveType = TYPE_ICE;
            }
        } else {
            battleCtx->movePower = CURRENT_MOVE_DATA.power;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_TryPursuit(BattleSystem *battleSys, BattleContext *battleCtx) {
    int jumpIfNoTrigger;
    int i;
    int maxBattlers;
    int move;
    int moveSlot;

    BattleScript_Iter(battleCtx, 1);

    jumpIfNoTrigger = BattleScript_Read(battleCtx);
    maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

    for (i = 0; i < maxBattlers; i++) {
        if (battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] != BATTLE_CONTROL_MOVE_END &&
            battleCtx->battleMons[i].curHP &&
            (battleCtx->battleMons[i].status & (MON_CONDITION_SLEEP | MON_CONDITION_FREEZE)) == FALSE &&
            Battler_CheckTruant(battleCtx, i) == FALSE &&
            BattleSystem_GetBattlerSide(battleSys, i) !=
                BattleSystem_GetBattlerSide(battleSys, battleCtx->switchedMon)) {
            if (battleCtx->battleMons[i].moveEffectsData.encoredMove &&
                battleCtx->battleMons[i].moveEffectsData.encoredMove ==
                    battleCtx->battleMons[i].moves[battleCtx->battleMons[i].moveEffectsData.encoredMoveSlot]) {
                move = battleCtx->battleMons[i].moveEffectsData.encoredMove;
            } else {
                move = Battler_SelectedMove(battleCtx, i);
            }

            if (move) {
                moveSlot = Battler_SlotForMove(&battleCtx->battleMons[i], move);

                if (MOVE_DATA(move).effect == BATTLE_EFFECT_HIT_BEFORE_SWITCH &&
                    battleCtx->battleMons[i].ppCur[moveSlot]) {
                    battleCtx->battleMons[i].ppCur[moveSlot]--;

                    if (Battler_Ability(battleCtx, battleCtx->switchedMon) == ABILITY_PRESSURE &&
                        battleCtx->battleMons[i].ppCur[moveSlot]) {
                        battleCtx->battleMons[i].ppCur[moveSlot]--;
                    }

                    BattleSystem_SetupLoop(battleSys, battleCtx);
                    battleCtx->attacker = i;
                    battleCtx->defender = battleCtx->switchedMon;
                    battleCtx->powerMul = 20;
                    battleCtx->moveCur = move;
                    battleCtx->movePrevByBattler[i] = move;
                    battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_MOVE_END;
                    break;
                }
            }
        }
    }

    if (i == maxBattlers) {
        BattleScript_Iter(battleCtx, jumpIfNoTrigger);
    } else {
        int effect = Battler_HeldItemEffect(battleCtx, battleCtx->attacker);
        int power = Battler_HeldItemPower(battleCtx, battleCtx->attacker, ITEM_POWER_CHECK_ALL);

        if (effect == HOLD_EFFECT_CHOICE_ATK || effect == HOLD_EFFECT_CHOICE_SPEED ||
            effect == HOLD_EFFECT_CHOICE_SPATK) {
            ATTACKING_MON.moveEffectsData.choiceLockedMove = move;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_ApplyTypeEffectiveness(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    battleCtx->damage = BattleSystem_ApplyTypeChart(battleSys,
                                                    battleCtx,
                                                    battleCtx->moveCur,
                                                    battleCtx->moveType,
                                                    battleCtx->attacker,
                                                    battleCtx->defender,
                                                    battleCtx->damage,
                                                    &battleCtx->moveStatusFlags);

    return FALSE;
}

static BOOL BtlCmd_IfTurnFlag(BattleSystem *battleSys, BattleContext *battleCtx) {
    BOOL result = FALSE;

    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int flagID = BattleScript_Read(battleCtx);
    int compareTo = BattleScript_Read(battleCtx);
    int jumpIfTrue = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);

    switch (flagID) {
        case TURN_FLAG_STRUGGLING:
            if (battleCtx->turnFlags[battler].struggling == compareTo) {
                result = TRUE;
            }
            break;

        case TURN_FLAG_PP_DECREMENTED:
            if (battleCtx->turnFlags[battler].ppDecremented == compareTo) {
                result = TRUE;
            }
            break;

        case TURN_FLAG_PROTECTING:
            if (battleCtx->turnFlags[battler].protecting == compareTo) {
                result = TRUE;
            }
            break;

        case TURN_FLAG_HELPING_HAND:
            if (battleCtx->turnFlags[battler].helpingHand == compareTo) {
                result = TRUE;
            }
            break;

        case TURN_FLAG_MAGIC_COAT:
            if (battleCtx->turnFlags[battler].magicCoat == compareTo) {
                result = TRUE;
            }
            break;

        case TURN_FLAG_SNATCHING:
            if (battleCtx->turnFlags[battler].snatching == compareTo) {
                result = TRUE;
            }
            break;

        case TURN_FLAG_ROOSTING:
            if (battleCtx->turnFlags[battler].roosting == compareTo) {
                result = TRUE;
            }
            break;
    }

    if (result) {
        BattleScript_Iter(battleCtx, jumpIfTrue);
    }

    return FALSE;
}

static BOOL BtlCmd_SetTurnFlag(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int flagID = BattleScript_Read(battleCtx);
    int val = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);

    switch (flagID) {
        case TURN_FLAG_STRUGGLING:     battleCtx->turnFlags[battler].struggling = val; break;

        case TURN_FLAG_PP_DECREMENTED: battleCtx->turnFlags[battler].ppDecremented = val; break;

        case TURN_FLAG_PROTECTING:     battleCtx->turnFlags[battler].protecting = val; break;

        case TURN_FLAG_HELPING_HAND:   battleCtx->turnFlags[battler].helpingHand = val; break;

        case TURN_FLAG_MAGIC_COAT:     battleCtx->turnFlags[battler].magicCoat = val; break;

        case TURN_FLAG_SNATCHING:      battleCtx->turnFlags[battler].snatching = val; break;

        case TURN_FLAG_ROOSTING:       battleCtx->turnFlags[battler].roosting = val; break;
    }

    return FALSE;
}

static BOOL BtlCmd_CalcGyroBallPower(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    battleCtx->movePower =
        1 + 25 * battleCtx->monSpeedValues[battleCtx->defender] / battleCtx->monSpeedValues[battleCtx->attacker];
    if (battleCtx->movePower > 150) {
        battleCtx->movePower = 150;
    }

    return FALSE;
}

static BOOL BtlCmd_TryMetalBurst(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    int attacking = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker);
    int defending = BattleSystem_GetBattlerSide(battleSys, ATTACKER_TURN_FLAGS.lastAttacker);

    if (ATTACKER_TURN_FLAGS.lastDamageTaken && attacking != defending &&
        battleCtx->battleMons[ATTACKER_TURN_FLAGS.lastAttacker].curHP) {
        battleCtx->damage = ATTACKER_TURN_FLAGS.lastDamageTaken * 15 / 10;

        if (battleCtx->sideConditions[defending].followMe && FOLLOW_ME_MON(defending).curHP) {
            battleCtx->defender = FOLLOW_ME_USER(defending);
        } else {
            battleCtx->defender = ATTACKER_TURN_FLAGS.lastAttacker;
        }

        if (DEFENDING_MON.curHP == 0) {
            battleCtx->defender = BattleSystem_RandomOpponent(battleSys, battleCtx, battleCtx->attacker);

            if (DEFENDING_MON.curHP == 0) {
                battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;
                LOAD_SUBSEQ(BATTLE_SUBSCRIPT_NO_TARGET);
            }
        }

        BattleSystem_DecPPForPressure(battleCtx, battleCtx->attacker, battleCtx->defender);
    } else {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_CalcPaybackPower(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    if (DEFENDER_ACTION[BATTLE_ACTION_PICK_COMMAND] == BATTLE_CONTROL_MOVE_END) {
        battleCtx->movePower = CURRENT_MOVE_DATA.power * 2;
    } else {
        battleCtx->movePower = CURRENT_MOVE_DATA.power;
    }

    return FALSE;
}

/* 0x80643000 */ static const u8 sCurrentPPScaledPower[] = {
    200,
    80,
    60,
    50,
    40,
};

static BOOL BtlCmd_CalcTrumpCardPower(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    u8 ppCur = ATTACKING_MON.ppCur[ATTACKER_MOVE_SLOT];
    if (ppCur > 4) {
        ppCur = 4;
    }

    battleCtx->movePower = sCurrentPPScaledPower[ppCur];

    return FALSE;
}

static BOOL BtlCmd_CalcWringOutPower(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    battleCtx->movePower = 1 + (120 * DEFENDING_MON.curHP) / DEFENDING_MON.maxHP;

    return FALSE;
}

static BOOL BtlCmd_TryMeFirst(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    u16 move;
    if (DEFENDING_MON.moveEffectsData.encoredMove &&
        DEFENDING_MON.moveEffectsData.encoredMove ==
            DEFENDING_MON.moves[DEFENDING_MON.moveEffectsData.encoredMoveSlot]) {
        move = DEFENDING_MON.moveEffectsData.encoredMove;
    } else {
        move = Battler_SelectedMove(battleCtx, battleCtx->defender);
    }

    if (DEFENDER_ACTION[BATTLE_ACTION_PICK_COMMAND] != BATTLE_CONTROL_MOVE_END &&
        DEFENDER_TURN_FLAGS.struggling == FALSE && Move_MeFirstCanCopy(battleCtx, move) == TRUE &&
        MOVE_DATA(move).power) {
        ATTACKING_MON.moveEffectsData.meFirst = TRUE;
        ATTACKING_MON.moveEffectsData.meFirstTurnNumber = battleCtx->meFirstTurnOrder;
        battleCtx->msgMoveTemp = move;
    } else {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_TryCopycat(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if (Move_IsInvoker(battleCtx->movePrev) == FALSE && battleCtx->movePrev &&
        Move_CanBeMetronomed(battleCtx->movePrev) == TRUE) {
        battleCtx->msgMoveTemp = battleCtx->movePrev;
    } else {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_CalcPunishmentPower(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    int i, sumBoosts = 0;
    for (i = BATTLE_STAT_HP; i < BATTLE_STAT_MAX; i++) {
        if (DEFENDING_MON.statBoosts[i] > DEFAULT_STAT_STAGE) {
            sumBoosts += DEFENDING_MON.statBoosts[i] - DEFAULT_STAT_STAGE;
        }
    }

    battleCtx->movePower = 60 + 20 * sumBoosts;
    if (battleCtx->movePower > 200) {
        battleCtx->movePower = 200;
    }

    return FALSE;
}

static BOOL BtlCmd_TrySuckerPunch(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    int move;
    if (DEFENDING_MON.moveEffectsData.encoredMove &&
        DEFENDING_MON.moveEffectsData.encoredMove ==
            DEFENDING_MON.moves[DEFENDING_MON.moveEffectsData.encoredMoveSlot]) {
        move = DEFENDING_MON.moveEffectsData.encoredMove;
    } else {
        move = Battler_SelectedMove(battleCtx, battleCtx->defender);
    }

    if (DEFENDER_ACTION[BATTLE_ACTION_PICK_COMMAND] == BATTLE_CONTROL_MOVE_END ||
        (MOVE_DATA(move).power == 0 && DEFENDER_TURN_FLAGS.struggling == FALSE)) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_CheckSideCondition(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int op = BattleScript_Read(battleCtx);
    int sidecond = BattleScript_Read(battleCtx);
    int jump = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    int side = BattleSystem_GetBattlerSide(battleSys, battler);
    int val;

    switch (op) {
        case CHECK_SIDE_COND_VAL_ZERO:
        case CHECK_SIDE_COND_VAL_NOT_ZERO:
            switch (sidecond) {
                case SIDE_COND_REFLECT_TURNS:       val = battleCtx->sideConditions[side].reflectTurns; break;

                case SIDE_COND_LIGHT_SCREEN_TURNS:  val = battleCtx->sideConditions[side].lightScreenTurns; break;

                case SIDE_COND_MIST_TURNS:          val = battleCtx->sideConditions[side].mistTurns; break;

                case SIDE_COND_SAFEGUARD_TURNS:     val = battleCtx->sideConditions[side].safeguardTurns; break;

                case SIDE_COND_SPIKES_LAYERS:       val = battleCtx->sideConditions[side].spikesLayers; break;

                case SIDE_COND_TOXIC_SPIKES_LAYERS: val = battleCtx->sideConditions[side].toxicSpikesLayers; break;
            }
            break;

        case CHECK_SIDE_COND_CLEAR:
            switch (sidecond) {
                case SIDE_COND_REFLECT_TURNS:
                    battleCtx->sideConditions[side].reflectTurns = 0;
                    battleCtx->sideConditionsMask[side] &= ~SIDE_CONDITION_REFLECT;
                    break;

                case SIDE_COND_LIGHT_SCREEN_TURNS:
                    battleCtx->sideConditions[side].lightScreenTurns = 0;
                    battleCtx->sideConditionsMask[side] &= ~SIDE_CONDITION_LIGHT_SCREEN;
                    break;

                case SIDE_COND_MIST_TURNS:
                    battleCtx->sideConditions[side].mistTurns = 0;
                    battleCtx->sideConditionsMask[side] &= ~SIDE_CONDITION_MIST;
                    break;

                case SIDE_COND_SAFEGUARD_TURNS:
                    battleCtx->sideConditions[side].safeguardTurns = 0;
                    battleCtx->sideConditionsMask[side] &= ~SIDE_CONDITION_SAFEGUARD;
                    break;

                case SIDE_COND_SPIKES_LAYERS:
                    battleCtx->sideConditions[side].spikesLayers = 0;
                    battleCtx->sideConditionsMask[side] &= ~SIDE_CONDITION_SPIKES;
                    break;

                case SIDE_COND_TOXIC_SPIKES_LAYERS:
                    battleCtx->sideConditions[side].toxicSpikesLayers = 0;
                    battleCtx->sideConditionsMask[side] &= ~SIDE_CONDITION_TOXIC_SPIKES;
                    break;
            }
            break;
    }

    if (op == CHECK_SIDE_COND_VAL_ZERO && val == 0) {
        BattleScript_Iter(battleCtx, jump);
    }

    if (op == CHECK_SIDE_COND_VAL_NOT_ZERO && val) {
        BattleScript_Iter(battleCtx, jump);
    }

    return FALSE;
}

static BOOL BtlCmd_TryFeint(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if (DEFENDER_TURN_FLAGS.protecting == FALSE) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_CheckCanShareStatus(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if (DEFENDING_MON.status || (DEFENDING_MON.statusVolatile & VOLATILE_CONDITION_SUBSTITUTE) ||
        ATTACKING_MON.status == MON_CONDITION_NONE) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_TryLastResort(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    int numMoves = Battler_CountMoves(battleSys, battleCtx, battleCtx->attacker);

    if (ATTACKING_MON.moveEffectsData.lastResortCount < numMoves - 1 || numMoves < 2) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_TryToxicSpikes(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);
    int defending = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker) ^ 1;

    if (battleCtx->sideConditions[defending].toxicSpikesLayers == 2) {
        ATTACKER_SELF_TURN_FLAGS.skipPressureCheck = TRUE;
        BattleScript_Iter(battleCtx, jumpOnFail);
    } else {
        battleCtx->sideConditionsMask[defending] |= SIDE_CONDITION_TOXIC_SPIKES;
        battleCtx->sideConditions[defending].toxicSpikesLayers++;
    }

    return FALSE;
}

static BOOL BtlCmd_CheckToxicSpikes(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int jumpIfNoToxicSpikes = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    int side = BattleSystem_GetBattlerSide(battleSys, battler);

    if (battleCtx->sideConditions[side].toxicSpikesLayers) {
        battleCtx->calcTemp = battleCtx->sideConditions[side].toxicSpikesLayers;
        battleCtx->sideEffectType = SIDE_EFFECT_TYPE_TOXIC_SPIKES;
        battleCtx->sideEffectMon = battler;

        if (MON_HAS_TYPE(battleCtx->switchedMon, TYPE_POISON)) {
            battleCtx->sideConditionsMask[side] &= ~SIDE_CONDITION_TOXIC_SPIKES;
            battleCtx->sideConditions[side].toxicSpikesLayers = 0;
            battleCtx->calcTemp = 0;
        }
    } else {
        BattleScript_Iter(battleCtx, jumpIfNoToxicSpikes);
    }

    return FALSE;
}

static BOOL BtlCmd_CheckIgnorableAbility(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int op = BattleScript_Read(battleCtx);
    int inBattler = BattleScript_Read(battleCtx);
    int ability = BattleScript_Read(battleCtx);
    int jump = BattleScript_Read(battleCtx);

    int battler;
    if (inBattler == BTLSCR_ALL_BATTLERS) {
        int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

        for (int i = 0; i < maxBattlers; i++) {
            battler = battleCtx->monSpeedOrder[i];

            if (op == CHECK_HAVE) {
                if (Battler_IgnorableAbility(battleCtx, battleCtx->attacker, battler, ability) == TRUE &&
                    battleCtx->battleMons[battler].curHP) {
                    BattleScript_Iter(battleCtx, jump);
                    battleCtx->abilityMon = battler;
                    lbl_8048CE28._18 = battler;
                    break;
                }
            } else if (Battler_IgnorableAbility(battleCtx, battleCtx->attacker, battler, ability) == FALSE ||
                       battleCtx->battleMons[battler].curHP == 0) {
                BattleScript_Iter(battleCtx, jump);
                battleCtx->abilityMon = battler;
                break;
            }
        }
    } else {
        battler = BattleScript_Battler(battleSys, battleCtx, inBattler);

        if (op == CHECK_HAVE) {
            if (Battler_IgnorableAbility(battleCtx, battleCtx->attacker, battler, ability) == TRUE &&
                battleCtx->battleMons[battler].curHP) {
                BattleScript_Iter(battleCtx, jump);
                battleCtx->abilityMon = battler;
                lbl_8048CE28._18 = battler;
            }
        } else if (Battler_IgnorableAbility(battleCtx, battleCtx->attacker, battler, ability) == FALSE ||
                   battleCtx->battleMons[battler].curHP == 0) {
            BattleScript_Iter(battleCtx, jump);
            battleCtx->abilityMon = battler;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_IfSameSide(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler1 = BattleScript_Read(battleCtx);
    int inBattler2 = BattleScript_Read(battleCtx);
    int jumpIfSameSide = BattleScript_Read(battleCtx);

    int battler1 = BattleScript_Battler(battleSys, battleCtx, inBattler1);
    int battler2 = BattleScript_Battler(battleSys, battleCtx, inBattler2);

    if (BattleSystem_GetBattlerSide(battleSys, battler1) == BattleSystem_GetBattlerSide(battleSys, battler2)) {
        BattleScript_Iter(battleCtx, jumpIfSameSide);
    }

    return FALSE;
}

#define COMMON_PICKUP_ENTRIES 9

/* 0x80405A74 */ static const u16 sCommonPickupItems[] = {
    ITEM_POTION,
    ITEM_ANTIDOTE,
    ITEM_SUPER_POTION,
    ITEM_GREAT_BALL,
    ITEM_REPEL,
    ITEM_ESCAPE_ROPE,
    ITEM_FULL_HEAL,
    ITEM_HYPER_POTION,
    ITEM_ULTRA_BALL,
    ITEM_REVIVE,
    ITEM_RARE_CANDY,
    ITEM_DUSK_STONE,
    ITEM_SHINY_STONE,
    ITEM_DAWN_STONE,
    ITEM_FULL_RESTORE,
    ITEM_MAX_REVIVE,
    ITEM_PP_UP,
    ITEM_MAX_ELIXIR,
};

/* 0x80405A98 */ static const u16 sRarePickupItems[] = {
    ITEM_HYPER_POTION,
    ITEM_NUGGET,
    ITEM_KINGS_ROCK,
    ITEM_FULL_RESTORE,
    ITEM_ETHER,
    ITEM_WHITE_HERB,
    ITEM_TM44,
    ITEM_ELIXIR,
    ITEM_TM01,
    ITEM_LEFTOVERS,
    ITEM_TM26,
};

/* 0x80405AAE */ static const u8 sCommonPickupRate[] = {
    30,
    40,
    50,
    60,
    70,
    80,
    90,
    94,
    98,
};

/* 0x80405AB7 */ static const u8 sHoneyGatherRate[] = {
    5,
    10,
    15,
    20,
    25,
    30,
    35,
    40,
    45,
    50,
};

static BOOL BtlCmd_GenerateEndOfBattleItem(BattleSystem *battleSys, BattleContext *battleCtx) {
    int rnd, i, j, max;
    u16 species, item;
    u8 ability, level;
    Pokemon *mon;

    BattleScript_Iter(battleCtx, 1);

    for (i = 0; i < BattleSystem_GetPartyCount(battleSys, BATTLER_US); i++) {
        mon = BattleSystem_GetPartyPokemon(battleSys, BATTLER_US, i);
        species = Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL);
        item = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);
        ability = Pokemon_GetValue(mon, MON_DATA_ABILITY, NULL);

        if (ability == ABILITY_PICKUP && species != SPECIES_NONE && species != SPECIES_EGG && item == ITEM_NONE &&
            LCRNG_Next() % 10 == 0) {
            rnd = LCRNG_Next() % 100;
            level = (Pokemon_GetValue(mon, MON_DATA_LEVEL, NULL) - 1) / 10;

            if (level >= COMMON_PICKUP_ENTRIES + 1) {
                level = COMMON_PICKUP_ENTRIES;
            }

            for (j = 0; j < COMMON_PICKUP_ENTRIES; j++) {
                if (sCommonPickupRate[j] > rnd) {
                    int commonItem = sCommonPickupItems[level + j];
                    Pokemon_SetValue(mon, MON_DATA_HELD_ITEM, &commonItem);
                    break;
                }

                if (rnd >= 98 && rnd <= 99) {
                    int rareItem = sRarePickupItems[level + (99 - rnd)];
                    Pokemon_SetValue(mon, MON_DATA_HELD_ITEM, &rareItem);
                    break;
                }
            }
        }

        if (ability == ABILITY_HONEY_GATHER && species != SPECIES_NONE && species != SPECIES_EGG && item == ITEM_NONE) {
            j = 0;
            max = 10;
            level = Pokemon_GetValue(mon, MON_DATA_LEVEL, NULL);

            while (level > max) {
                j++;
                max += 10;
            }

            if (LCRNG_Next() % 100 < sHoneyGatherRate[j]) {
                j = ITEM_HONEY;
                Pokemon_SetValue(mon, MON_DATA_HELD_ITEM, &j);
            }
        }
    }

    return FALSE;
}

static BOOL BtlCmd_TrickRoom(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    ATTACKER_SELF_TURN_FLAGS.trickRoomActivated = TRUE;

    return FALSE;
}

static BOOL BtlCmd_IfMovedThisTurn(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int jump = BattleScript_Read(battleCtx);
    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);

    if (Battler_MovedThisTurn(battleCtx, battler) == TRUE) {
        BattleScript_Iter(battleCtx, jump);
    }

    return FALSE;
}

static BOOL BtlCmd_CheckItemHoldEffect(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int op = BattleScript_Read(battleCtx);
    int inBattler = BattleScript_Read(battleCtx);
    int effect = BattleScript_Read(battleCtx);
    int jumpIfTrue = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);

    if (op == CHECK_HAVE) {
        if (Battler_HeldItemEffect(battleCtx, battler) == effect) {
            BattleScript_Iter(battleCtx, jumpIfTrue);
        }
    } else if (Battler_HeldItemEffect(battleCtx, battler) != effect) {
        BattleScript_Iter(battleCtx, jumpIfTrue);
    }

    return FALSE;
}

static BOOL BtlCmd_GetItemHoldEffect(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int dstVar = BattleScript_Read(battleCtx);

    int *var = (int *)BattleScript_VarAddress(battleSys, battleCtx, dstVar);
    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    u16 item = Battler_HeldItem(battleCtx, battler);

    *var = BattleSystem_GetItemData(battleCtx, item, ITEM_PARAM_HOLD_EFFECT);

    return FALSE;
}

static BOOL BtlCmd_GetItemEffectParam(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int dstVar = BattleScript_Read(battleCtx);

    int *var = (int *)BattleScript_VarAddress(battleSys, battleCtx, dstVar);
    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    u16 item = Battler_HeldItem(battleCtx, battler);

    *var = BattleSystem_GetItemData(battleCtx, item, ITEM_PARAM_EFFECT_PARAM);

    return FALSE;
}

/* 0x80405AC1 */ static const u8 sTerrainCamouflageType[] = {
    TYPE_GROUND, // TERRAIN_PLAIN
    TYPE_GROUND, // TERRAIN_SAND
    TYPE_GRASS,  // TERRAIN_GRASS
    TYPE_GRASS,  // TERRAIN_PUDDLE
    TYPE_ROCK,   // TERRAIN_MOUNTAIN
    TYPE_ROCK,   // TERRAIN_CAVE
    TYPE_ICE,    // TERRAIN_SNOW
    TYPE_WATER,  // TERRAIN_WATER
    TYPE_ICE,    // TERRAIN_ICE
    TYPE_NORMAL, // TERRAIN_BUILDING
    TYPE_GROUND, // TERRAIN_GREAT_MARSH
    TYPE_FLYING, // TERRAIN_BRIDGE
    TYPE_NORMAL, // TERRAIN_SPECIAL
};

// TODO Camouflage type of a terrain, for 8019BEC4.
u8 fn_803D4EE8(u8 terrain) {
    if (terrain > TERRAIN_SPECIAL) {
        return TYPE_NORMAL;
    }

    return sTerrainCamouflageType[terrain];
}

static BOOL BtlCmd_TryCamouflage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if (Battler_Ability(battleCtx, battleCtx->attacker) == ABILITY_MULTITYPE) {
        BattleScript_Iter(battleCtx, jumpOnFail);
        return FALSE;
    }

    int type = sTerrainCamouflageType[BattleSystem_GetTerrain(battleSys)];
    if (MON_IS_NOT_TYPE(battleCtx->attacker, type)) {
        ATTACKING_MON.type1 = type;
        ATTACKING_MON.type2 = type;
        battleCtx->msgTemp = type;
    } else {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

/* 0x80405ACE */ static const u16 sTerrainMove[] = {
    MOVE_EARTHQUAKE, // TERRAIN_PLAIN
    MOVE_EARTHQUAKE, // TERRAIN_SAND
    MOVE_SEED_BOMB,  // TERRAIN_GRASS
    MOVE_SEED_BOMB,  // TERRAIN_PUDDLE
    MOVE_ROCK_SLIDE, // TERRAIN_MOUNTAIN
    MOVE_ROCK_SLIDE, // TERRAIN_CAVE
    MOVE_BLIZZARD,   // TERRAIN_SNOW
    MOVE_HYDRO_PUMP, // TERRAIN_WATER
    MOVE_ICE_BEAM,   // TERRAIN_ICE
    MOVE_TRI_ATTACK, // TERRAIN_BUILDING
    MOVE_MUD_BOMB,   // TERRAIN_GREAT_MARSH
    MOVE_AIR_SLASH,  // TERRAIN_BRIDGE
    MOVE_TRI_ATTACK, // TERRAIN_SPECIAL
};

// TODO Nature Power move of a terrain, for 8019BEC4.
u16 fn_803D5004(u8 terrain) {
    if (terrain > TERRAIN_SPECIAL) {
        return MOVE_NONE;
    }

    return sTerrainMove[terrain];
}

static BOOL BtlCmd_GetTerrainMove(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    battleCtx->msgMoveTemp = sTerrainMove[BattleSystem_GetTerrain(battleSys)];

    return FALSE;
}

/* 0x80405AE8 */ static const u32 sTerrainSideEffect[] = {
    MOVE_SIDE_EFFECT_TO_DEFENDER | MOVE_SUBSCRIPT_PTR_ACCURACY_DOWN_1_STAGE, // TERRAIN_PLAIN
    MOVE_SIDE_EFFECT_TO_DEFENDER | MOVE_SUBSCRIPT_PTR_ACCURACY_DOWN_1_STAGE, // TERRAIN_SAND
    MOVE_SIDE_EFFECT_TO_DEFENDER | MOVE_SUBSCRIPT_PTR_SLEEP,                 // TERRAIN_GRASS
    MOVE_SIDE_EFFECT_TO_DEFENDER | MOVE_SUBSCRIPT_PTR_SLEEP,                 // TERRAIN_PUDDLE
    MOVE_SIDE_EFFECT_TO_DEFENDER | MOVE_SUBSCRIPT_PTR_FLINCH,                // TERRAIN_MOUNTAIN
    MOVE_SIDE_EFFECT_TO_DEFENDER | MOVE_SUBSCRIPT_PTR_FLINCH,                // TERRAIN_CAVE
    MOVE_SIDE_EFFECT_TO_DEFENDER | MOVE_SUBSCRIPT_PTR_FREEZE,                // TERRAIN_SNOW
    MOVE_SIDE_EFFECT_TO_DEFENDER | MOVE_SUBSCRIPT_PTR_ATTACK_DOWN_1_STAGE,   // TERRAIN_WATER
    MOVE_SIDE_EFFECT_TO_DEFENDER | MOVE_SUBSCRIPT_PTR_FREEZE,                // TERRAIN_ICE
    MOVE_SIDE_EFFECT_TO_DEFENDER | MOVE_SUBSCRIPT_PTR_PARALYZE,              // TERRAIN_BUILDING
    MOVE_SIDE_EFFECT_TO_DEFENDER | MOVE_SUBSCRIPT_PTR_SPEED_DOWN_1_STAGE,    // TERRAIN_GREAT_MARSH
    MOVE_SIDE_EFFECT_TO_DEFENDER | MOVE_SUBSCRIPT_PTR_EVASION_DOWN_1_STAGE,  // TERRAIN_BRIDGE
    MOVE_SIDE_EFFECT_TO_DEFENDER | MOVE_SUBSCRIPT_PTR_PARALYZE,              // TERRAIN_SPECIAL
};

static BOOL BtlCmd_GetTerrainSecondaryEffect(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    battleCtx->sideEffectIndirectFlags = sTerrainSideEffect[BattleSystem_GetTerrain(battleSys)];

    return FALSE;
}

static BOOL BtlCmd_CalcNaturalGiftParams(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpInvalidItem = BattleScript_Read(battleCtx);

    int power = Battler_NaturalGiftPower(battleCtx, battleCtx->attacker);
    if (power) {
        battleCtx->movePower = power;
        battleCtx->moveType = Battler_NaturalGiftType(battleCtx, battleCtx->attacker);
    } else {
        BattleScript_Iter(battleCtx, jumpInvalidItem);
    }

    return FALSE;
}

static BOOL BtlCmd_TryPluck(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpStickyHold = BattleScript_Read(battleCtx);
    int jumpNoEffect = BattleScript_Read(battleCtx);

    if (DEFENDING_MON.heldItem &&
        Battler_IgnorableAbility(battleCtx, battleCtx->attacker, battleCtx->defender, ABILITY_STICKY_HOLD) == TRUE) {
        BattleScript_Iter(battleCtx, jumpStickyHold);
    } else if (BattleSystem_PluckBerry(battleSys, battleCtx, battleCtx->defender) != TRUE) {
        BattleScript_Iter(battleCtx, jumpNoEffect);
    }

    return FALSE;
}

static BOOL BtlCmd_TryFling(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpNoEffect = BattleScript_Read(battleCtx);

    if (BattleSystem_FlingItem(battleSys, battleCtx, battleCtx->attacker) != TRUE) {
        BattleScript_Iter(battleCtx, jumpNoEffect);
    }

    return FALSE;
}

static BOOL BtlCmd_YesNoMenu(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int type = BattleScript_Read(battleCtx);

    BattleController_EmitShowYesNoMenu(battleSys, battleCtx, BATTLER_US, 0, type, 0, 0);

    return FALSE;
}

static BOOL BtlCmd_WaitYesNoResult(BattleSystem *battleSys, BattleContext *battleCtx) {
    u8 input = BattleContext_IOBufferVal(battleCtx, 0);

    if (input) {
        BattleScript_Iter(battleCtx, 1);
        int jumpIfYes = BattleScript_Read(battleCtx);
        int jumpIfNo = BattleScript_Read(battleCtx);

        if (input == PLAYER_INPUT_CANCEL) {
            BattleScript_Iter(battleCtx, jumpIfNo);
        } else {
            BattleScript_Iter(battleCtx, jumpIfYes);
        }
    }

    return FALSE;
}

static BOOL BtlCmd_ChoosePokemonMenu(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleSystem_GetMaxBattlers(battleSys);
    BattleScript_Iter(battleCtx, 1);

    BattleController_EmitShowPartyMenu(battleSys, battleCtx, BATTLER_US, 0, 0, 6);
    battleCtx->switchedMon = BATTLER_US;

    return FALSE;
}

static BOOL BtlCmd_WaitPokemonMenuResult(BattleSystem *battleSys, BattleContext *battleCtx) {
    u8 input = BattleContext_IOBufferVal(battleCtx, 0);

    if (input) {
        BattleScript_Iter(battleCtx, 1);
        int jumpIfCancel = BattleScript_Read(battleCtx);

        if (input == PLAYER_INPUT_CANCEL) {
            BattleScript_Iter(battleCtx, jumpIfCancel);
        } else {
            battleCtx->switchedPartySlot[BATTLER_US] = input - 1;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_SetLinkBattleResult(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    if (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_LINK) {
        BattleController_EmitSubmitResult(battleSys);
    }

    return FALSE;
}

static BOOL BtlCmd_CheckStealthRock(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int jumpNoEffect = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    int side = BattleSystem_GetBattlerSide(battleSys, battler);
    int type1 = BattleMon_Get(battleCtx, battler, BATTLEMON_TYPE_1, NULL);
    int type2 = BattleMon_Get(battleCtx, battler, BATTLEMON_TYPE_2, NULL);

    if ((battleCtx->sideConditionsMask[side] & SIDE_CONDITION_STEALTH_ROCK) && battleCtx->battleMons[battler].curHP) {
        switch (BattleSystem_TypeMatchupMultiplier(TYPE_ROCK, type1, type2)) {
            case TYPE_MULTI_QUADRUPLE_DAMAGE: battleCtx->hpCalcTemp = 2; break;

            case TYPE_MULTI_DOUBLE_DAMAGE:    battleCtx->hpCalcTemp = 4; break;

            case TYPE_MULTI_BASE_DAMAGE:      battleCtx->hpCalcTemp = 8; break;

            case TYPE_MULTI_HALF_DAMAGE:      battleCtx->hpCalcTemp = 16; break;

            case TYPE_MULTI_QUARTER_DAMAGE:   battleCtx->hpCalcTemp = 32; break;

            case TYPE_MULTI_IMMUNE:           BattleScript_Iter(battleCtx, jumpNoEffect); return FALSE;
        }

        battleCtx->hpCalcTemp = BattleSystem_Divide(battleCtx->battleMons[battler].maxHP * -1, battleCtx->hpCalcTemp);
    } else {
        BattleScript_Iter(battleCtx, jumpNoEffect);
    }

    return FALSE;
}

static BOOL BtlCmd_CheckEffectActivation(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpNoEffect = BattleScript_Read(battleCtx);

    u16 effectChance;
    if (Battler_Ability(battleCtx, battleCtx->attacker) == ABILITY_SERENE_GRACE) {
        effectChance = CURRENT_MOVE_DATA.effectChance * 2;
    } else {
        effectChance = CURRENT_MOVE_DATA.effectChance;
    }

    if (LCRNG_Next() % 100 < effectChance && battleCtx->battleMons[battleCtx->sideEffectMon].curHP) {
        return FALSE;
    }

    BattleScript_Iter(battleCtx, jumpNoEffect);
    return FALSE;
}

static BOOL BtlCmd_CheckChatterActivation(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpNoEffect = BattleScript_Read(battleCtx);

    if (ATTACKING_MON.species == SPECIES_CHATOT && DEFENDING_MON.curHP &&
        (ATTACKING_MON.statusVolatile & VOLATILE_CONDITION_TRANSFORM) == FALSE) {
        u16 effectChance;
        switch (Sound_GetChatterActivationParameter(BattleSystem_GetChatotCry(battleSys, battleCtx->attacker))) {
            default:
            case 0:  effectChance = 0; break;

            case 1:  effectChance = 10; break;

            case 2:  effectChance = 30; break;
        }

        if (LCRNG_Next() % 100 > effectChance) {
            BattleScript_Iter(battleCtx, jumpNoEffect);
        }
    } else {
        BattleScript_Iter(battleCtx, jumpNoEffect);
    }

    return FALSE;
}

static BOOL BtlCmd_GetCurrentMoveData(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int param = BattleScript_Read(battleCtx);

    battleCtx->calcTemp = MoveTable_Get(&CURRENT_MOVE_DATA, param);

    return FALSE;
}

static BOOL BtlCmd_SetMosaic(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int param = BattleScript_Read(battleCtx);
    int wait = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitSetMosaic(battleSys, battler, param, wait);

    return FALSE;
}

static BOOL BtlCmd_ChangeForm(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitChangeWeatherForm(battleSys, battler);

    lbl_8048CDE8.args[0] = battler;
    lbl_8048CDE8.args[1] = battleSys->battleCtx->battleMons[battler].formNum;
    fn_8016FA4C(0x16, &lbl_8048CDE8);

    return FALSE;
}

static BOOL BtlCmd_SetBattleBackground(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);

    BattleController_EmitUpdateBG(battleSys, BATTLER_US);

    return FALSE;
}

static BOOL BtlCmd_UseBagItem(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleSystem_UseBagItem(battleSys, battler, battleCtx->selectedPartySlot[battler], 0, battleCtx->msgItemTemp);

    return FALSE;
}

static BOOL BtlCmd_TryEscape(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int jumpOnFail = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);

    if (Battler_CanEscape(battleSys, battleCtx, battler)) {
        BattleScript_Iter(battleCtx, jumpOnFail);
    }

    return FALSE;
}

static BOOL BtlCmd_ShowBattleStartPartyGauge(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitShowBattleStartPartyGauge(battleSys, battler);

    return FALSE;
}

static BOOL BtlCmd_HideBattleStartPartyGauge(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitHideBattleStartPartyGauge(battleSys, battler);

    return FALSE;
}

static BOOL BtlCmd_ShowPartyGauge(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitShowPartyGauge(battleSys, battler);

    return FALSE;
}

static BOOL BtlCmd_HidePartyGauge(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitHidePartyGauge(battleSys, battler);

    return FALSE;
}

static BOOL BtlCmd_LoadPartyGaugeGraphics(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BattleController_EmitLoadPartyGaugeGraphics(battleSys);

    return FALSE;
}

static BOOL BtlCmd_FreePartyGaugeGraphics(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BattleController_EmitFreePartyGaugeGraphics(battleSys);

    return FALSE;
}

static BOOL BtlCmd_IncrementGameRecord(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int battlerType = BattleScript_Read(battleCtx);
    int record = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitIncrementRecord(battleSys, battler, battlerType, record);

    return FALSE;
}

static BOOL BtlCmd_RestoreSprite(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitRestoreSprite(battleSys, battleCtx, battler);

    return FALSE;
}

static BOOL BtlCmd_TriggerAbilityOnHit(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpNoEffect = BattleScript_Read(battleCtx);

    if (BattleSystem_TriggerAbilityOnHit(battleSys, battleCtx, &battleCtx->scriptTemp) == FALSE) {
        BattleScript_Iter(battleCtx, jumpNoEffect);
    }

    return FALSE;
}

static BOOL BtlCmd_SpriteToOAM(BattleSystem *battleSys, BattleContext *battleCtx) {
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

    BattleScript_Iter(battleCtx, 1);
    int battler = BattleScript_Read(battleCtx);

    switch (battler) {
        case BTLSCR_PLAYER:
            for (int i = 0; i < maxBattlers; i++) {
                BattlerData *battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if ((battlerData->battlerType & BATTLER_THEM) == FALSE) {
                    BattleController_EmitSpriteToOAM(battleSys, i);
                }
            }
            break;

        case BTLSCR_ENEMY:
            for (int i = 0; i < maxBattlers; i++) {
                BattlerData *battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if (battlerData->battlerType & BATTLER_THEM) {
                    BattleController_EmitSpriteToOAM(battleSys, i);
                }
            }
            break;

        default: {
            int i = BattleScript_Battler(battleSys, battleCtx, battler);
            BattleController_EmitSpriteToOAM(battleSys, i);
            break;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_OAMToSprite(BattleSystem *battleSys, BattleContext *battleCtx) {
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

    BattleScript_Iter(battleCtx, 1);
    int battler = BattleScript_Read(battleCtx);

    switch (battler) {
        case BTLSCR_PLAYER:
            for (int i = 0; i < maxBattlers; i++) {
                BattlerData *battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if ((battlerData->battlerType & BATTLER_THEM) == FALSE) {
                    BattleController_EmitOAMToSprite(battleSys, i);
                }
            }
            break;

        case BTLSCR_ENEMY:
            for (int i = 0; i < maxBattlers; i++) {
                BattlerData *battlerData = BattleSystem_GetBattlerData(battleSys, i);
                if (battlerData->battlerType & BATTLER_THEM) {
                    BattleController_EmitOAMToSprite(battleSys, i);
                }
            }
            break;

        default: {
            int i = BattleScript_Battler(battleSys, battleCtx, battler);
            BattleController_EmitOAMToSprite(battleSys, i);
            break;
        }
    }

    return FALSE;
}

static BOOL BtlCmd_CheckBlackOut(BattleSystem *battleSys, BattleContext *battleCtx) {
    int inBattler;
    int jumpIfWhiteOut;
    int battler;
    int i;
    int aliveMons = 0;
    u32 battleType;
    Pokemon *mon;
    BattlerData *battlerData;

    BattleScript_Iter(battleCtx, 1);

    inBattler = BattleScript_Read(battleCtx);
    jumpIfWhiteOut = BattleScript_Read(battleCtx);
    battleType = BattleSystem_GetBattleType(battleSys);
    battler = BattleScript_Battler(battleSys, battleCtx, inBattler);

    if ((battleType & BATTLE_TYPE_2vs2) ||
        ((battleType & BATTLE_TYPE_TAG) && BattleSystem_GetBattlerSide(battleSys, battler))) {
        Party *party1 = BattleSystem_GetParty(battleSys, battler);
        Party *party2 = BattleSystem_GetParty(battleSys, BattleSystem_GetPartner(battleSys, battler));
        battlerData = BattleSystem_GetBattlerData(battleSys, battler);

        for (i = 0; i < Party_GetCurrentCount(party1); i++) {
            mon = Party_GetPokemonBySlotIndex(party1, i);

            if (Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_NONE &&
                Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_EGG) {
                aliveMons += Pokemon_GetValue(mon, MON_DATA_HP, NULL);
            }
        }

        // The party of an AI partner does not count for the player
        if (!((battleType & (BATTLE_TYPE_FRONTIER - 1)) == BATTLE_TYPE_TRAINER_WITH_AI_PARTNER ||
              (battleType & (BATTLE_TYPE_FRONTIER - 1)) == BATTLE_TYPE_AI_PARTNER) ||
            BattleSystem_GetBattlerSide(battleSys, battler) != BATTLER_US) {
            for (i = 0; i < Party_GetCurrentCount(party2); i++) {
                mon = Party_GetPokemonBySlotIndex(party2, i);

                if (Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_NONE &&
                    Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_EGG) {
                    aliveMons += Pokemon_GetValue(mon, MON_DATA_HP, NULL);
                }
            }
        }

        if (aliveMons == 0) {
            BattleScript_Iter(battleCtx, jumpIfWhiteOut);
        }
    } else {
        Party *party = BattleSystem_GetParty(battleSys, battler);
        battlerData = BattleSystem_GetBattlerData(battleSys, battler);

        for (i = 0; i < Party_GetCurrentCount(party); i++) {
            mon = Party_GetPokemonBySlotIndex(party, i);

            if (Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_NONE &&
                Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_EGG) {
                aliveMons += Pokemon_GetValue(mon, MON_DATA_HP, NULL);
            }
        }

        if (aliveMons == 0) {
            BattleScript_Iter(battleCtx, jumpIfWhiteOut);
        }
    }

    return FALSE;
}

static BOOL BtlCmd_BoostRandomStatBy2(BattleSystem *battleSys, BattleContext *battleCtx) {
    int i, validStats;
    int stats[BATTLE_STAT_MAX];
    int jumpNoValidBoosts;

    BattleScript_Iter(battleCtx, 1);
    jumpNoValidBoosts = BattleScript_Read(battleCtx);
    validStats = 0;

    for (i = BATTLE_STAT_ATTACK; i < BATTLE_STAT_MAX; i++) {
        if (battleCtx->battleMons[battleCtx->defender].statBoosts[i] < MAX_STAT_STAGE) {
            stats[validStats++] = i - 1;
        }
    }

    if (validStats) {
        battleCtx->sideEffectDirectFlags = MOVE_SUBSCRIPT_PTR_ATTACK_UP_2_STAGES + stats[LCRNG_Next() % validStats];
        battleCtx->sideEffectDirectFlags |= MOVE_SIDE_EFFECT_TO_DEFENDER;
    } else {
        BattleScript_Iter(battleCtx, jumpNoValidBoosts);
    }

    return FALSE;
}

static BOOL BtlCmd_RemoveItem(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    battleCtx->recycleItem[battler] = battleCtx->battleMons[battler].heldItem;
    battleCtx->battleMons[battler].heldItem = ITEM_NONE;

    BattleMon_CopyToParty(battleSys, battleCtx, battler);

    return FALSE;
}

static BOOL BtlCmd_TryRecycle(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpNoRecyclableItem = BattleScript_Read(battleCtx);

    if (battleCtx->recycleItem[battleCtx->attacker]) {
        battleCtx->msgItemTemp = battleCtx->recycleItem[battleCtx->attacker];
        battleCtx->recycleItem[battleCtx->attacker] = ITEM_NONE;
    } else {
        BattleScript_Iter(battleCtx, jumpNoRecyclableItem);
    }

    return FALSE;
}

static BOOL BtlCmd_TriggerHeldItemOnHit(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpNoEffects = BattleScript_Read(battleCtx);

    if (BattleSystem_TriggerHeldItemOnHit(battleSys, battleCtx, &battleCtx->scriptTemp) == FALSE) {
        BattleScript_Iter(battleCtx, jumpNoEffects);
    }

    return FALSE;
}

static BOOL BtlCmd_PrintBattleResultMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BattleController_EmitResultMessage(battleSys);

    return FALSE;
}

static BOOL BtlCmd_PrintEscapeMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BattleController_EmitEscapeMessage(battleSys, battleCtx);

    return FALSE;
}

static BOOL BtlCmd_PrintForfeitMessage(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BattleController_EmitForfeitMessage(battleSys);

    return FALSE;
}

static BOOL BtlCmd_CheckHoldOnWith1HP(BattleSystem *battleSys, BattleContext *battleCtx) {
    int inBattler, battler, itemEffect, itemPower;
    BOOL endure = FALSE;

    BattleScript_Iter(battleCtx, 1);
    inBattler = BattleScript_Read(battleCtx);

    battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    itemEffect = Battler_HeldItemEffect(battleCtx, battler);
    itemPower = Battler_HeldItemPower(battleCtx, battler, ITEM_POWER_CHECK_ALL);

    if (itemEffect == HOLD_EFFECT_MAYBE_ENDURE && LCRNG_Next() % 100 < itemPower) {
        endure = TRUE;
    }

    if (itemEffect == HOLD_EFFECT_ENDURE &&
        battleCtx->battleMons[battler].curHP == battleCtx->battleMons[battler].maxHP) {
        endure = TRUE;
    }

    if (endure && battleCtx->battleMons[battler].curHP + battleCtx->hpCalcTemp <= 0) {
        battleCtx->hpCalcTemp = (battleCtx->battleMons[battler].curHP - 1) * -1;
        battleCtx->moveStatusFlags |= MOVE_STATUS_ENDURED_ITEM;
        lbl_8048CE28._1C = TRUE;
    }

    return FALSE;
}

static BOOL BtlCmd_TryRestoreStatusOnSwitch(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int jumpNoStatusRestore = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    if (battleCtx->battleMons[battler].curHP && battleCtx->selectedPartySlot[battler] != 6) {
        Pokemon *mon = BattleSystem_GetPartyPokemon(battleSys, battler, battleCtx->selectedPartySlot[battler]);
        int ability = Pokemon_GetValue(mon, MON_DATA_ABILITY, NULL);
        int status = Pokemon_GetValue(mon, MON_DATA_STATUS, NULL);

        if (battleCtx->battleMons[battler].ability != ABILITY_NATURAL_CURE &&
            Ability_ForbidsStatus(battleCtx, ability, status) == FALSE) {
            BattleScript_Iter(battleCtx, jumpNoStatusRestore);
        }
    } else {
        BattleScript_Iter(battleCtx, jumpNoStatusRestore);
    }

    return FALSE;
}

static BOOL BtlCmd_CheckSubstitute(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int jumpSubActive = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    if ((battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_SUBSTITUTE) ||
        (battleCtx->selfTurnFlags[battler].statusFlags & SELF_TURN_FLAG_SUBSTITUTE_HIT)) {
        BattleScript_Iter(battleCtx, jumpSubActive);
    }

    return FALSE;
}

static BOOL BtlCmd_CheckIgnoreWeather(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpIfActive = BattleScript_Read(battleCtx);

    if (BattleSystem_CountAbility(battleSys, battleCtx, COUNT_ALIVE_BATTLERS, 0, ABILITY_CLOUD_NINE) ||
        BattleSystem_CountAbility(battleSys, battleCtx, COUNT_ALIVE_BATTLERS, 0, ABILITY_AIR_LOCK)) {
        BattleScript_Iter(battleCtx, jumpIfActive);
    }

    return FALSE;
}

static BOOL BtlCmd_SetRandomTarget(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    battleCtx->defender = BattleSystem_RandomOpponent(battleSys, battleCtx, battler);

    return FALSE;
}

static BOOL BtlCmd_TriggerHeldItemOnPivotMove(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int jumpNoEffects = BattleScript_Read(battleCtx);

    if (BattleSystem_TriggerHeldItemOnPivotMove(battleSys, battleCtx, &battleCtx->scriptTemp) == FALSE) {
        BattleScript_Iter(battleCtx, jumpNoEffects);
    }

    return FALSE;
}

static BOOL BtlCmd_RefreshSprite(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitRefreshSprite(battleSys, battleCtx, battler);

    return FALSE;
}

static BOOL BtlCmd_PlayMoveHitSound(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitPlayMoveHitSoundEffect(battleSys, battleCtx, battler);

    return FALSE;
}

static BOOL BtlCmd_PlayBGM(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);
    int bgmID = BattleScript_Read(battleCtx);

    int battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    BattleController_EmitPlayMusic(battleSys, battler, bgmID);

    return FALSE;
}

static BOOL BtlCmd_CheckSafariGameDone(BattleSystem *battleSys, BattleContext *battleCtx) {
    return FALSE;
}

static BOOL BtlCmd_End(BattleSystem *battleSys, BattleContext *battleCtx) {
    return BattleSystem_PopScript(battleCtx);
}

// TODO Script command only this game has: sets lbl_8048CE28._0C to a battler.
static BOOL fn_803D6B78(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    int inBattler = BattleScript_Read(battleCtx);

    lbl_8048CE28._0C = BattleScript_Battler(battleSys, battleCtx, inBattler);

    return FALSE;
}

// TODO Script command only this game has; its argument is not used.
static BOOL fn_803D6BE0(BattleSystem *battleSys, BattleContext *battleCtx) {
    BattleScript_Iter(battleCtx, 1);
    BattleScript_Read(battleCtx);

    return FALSE;
}

// TODO Script command only this game has: jumps if a party already has a sleeping or frozen Pokemon. It looks like the
// sleep and freeze clauses of the battle rules, switched on by bits 1 and 2 of rulesetMask.
static BOOL fn_803D6C14(BattleSystem *battleSys, BattleContext *battleCtx) {
    Pokemon *mon;
    int i;
    int checkFreeze;
    int inBattler;
    int battler;
    int jumpIfFound;
    u32 battleType;
    int partyCount;
    int found = 0;

    BattleScript_Iter(battleCtx, 1);
    checkFreeze = BattleScript_Read(battleCtx);
    inBattler = BattleScript_Read(battleCtx);
    jumpIfFound = BattleScript_Read(battleCtx);

    if (checkFreeze == FALSE) {
        if ((battleSys->rulesetMask & (1 << 1)) == FALSE) {
            return FALSE;
        }
    } else if ((battleSys->rulesetMask & (1 << 2)) == FALSE) {
        return FALSE;
    }

    battler = BattleScript_Battler(battleSys, battleCtx, inBattler);
    battleType = BattleSystem_GetBattleType(battleSys);
    partyCount = BattleSystem_GetPartyCount(battleSys, battler);

    for (i = 0; i < partyCount; i++) {
        mon = BattleSystem_GetPartyPokemon(battleSys, battler, i);

        if (Pokemon_GetValue(mon, MON_DATA_HP, NULL) != 0 &&
            Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_NONE &&
            Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_EGG) {
            int status = Pokemon_GetValue(mon, MON_DATA_STATUS, NULL);

            if (checkFreeze) {
                if (status & MON_CONDITION_FREEZE) {
                    found++;
                    break;
                }
            } else if (status & MON_CONDITION_SLEEP) {
                found++;
                break;
            }
        }
    }

    if (found == 0 && (battleType & BATTLE_TYPE_2vs2)) {
        int partner = BattleSystem_GetPartner(battleSys, battler);
        partyCount = BattleSystem_GetPartyCount(battleSys, partner);

        for (i = 0; i < partyCount; i++) {
            mon = BattleSystem_GetPartyPokemon(battleSys, partner, i);

            if (Pokemon_GetValue(mon, MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_NONE &&
                Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_EGG) {
                int status = Pokemon_GetValue(mon, MON_DATA_STATUS, NULL);

                if (checkFreeze) {
                    if (status & MON_CONDITION_FREEZE) {
                        found++;
                        break;
                    }
                } else if (status & MON_CONDITION_SLEEP) {
                    found++;
                    break;
                }
            }
        }
    }

    if (found) {
        BattleScript_Iter(battleCtx, jumpIfFound);
    }

    return FALSE;
}

static int BattleScript_Read(BattleContext *battleCtx) {
    int data = battleCtx->battleScript[battleCtx->scriptCursor];

    battleCtx->scriptCursor++;

    return data;
}

static void *BattleScript_VarAddress(BattleSystem *battleSys, BattleContext *battleCtx, int var) {
    switch (var) {
        case BTLVAR_BATTLE_TYPE:                return &battleSys->battleType;
        case BTLVAR_CRITICAL_BOOSTS:            return &battleCtx->criticalBoosts;
        case BTLVAR_SIDE_EFFECT_FLAGS_DIRECT:   return &battleCtx->sideEffectDirectFlags;
        case BTLVAR_SIDE_EFFECT_FLAGS_INDIRECT: return &battleCtx->sideEffectIndirectFlags;
        case BTLVAR_SIDE_EFFECT_FLAGS_ABILITY:  return &battleCtx->sideEffectAbilityFlags;
        case BTLVAR_SIDE_EFFECT_TYPE:           return &battleCtx->sideEffectType;
        case BTLVAR_BATTLE_CTX_STATUS:          return &battleCtx->battleStatusMask;
        case BTLVAR_FIELD_CONDITIONS:           return &battleCtx->fieldConditionsMask;
        case BTLVAR_POWER_MULTI:                return &battleCtx->powerMul;
        case BTLVAR_CALC_TEMP:                  return &battleCtx->calcTemp;
        case BTLVAR_MOVE_STATUS_FLAGS:          return &battleCtx->moveStatusFlags;
        case BTLVAR_SIDE_CONDITIONS_ATTACKER:
            return &battleCtx->sideConditionsMask[BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker)];
        case BTLVAR_SIDE_CONDITIONS_DEFENDER:
            return &battleCtx->sideConditionsMask[BattleSystem_GetBattlerSide(battleSys, battleCtx->defender)];
        case BTLVAR_SIDE_CONDITIONS_EFFECT_MON:
            return &battleCtx->sideConditionsMask[BattleSystem_GetBattlerSide(battleSys, battleCtx->sideEffectMon)];
        case BTLVAR_DAMAGE:                  return &battleCtx->damage;
        case BTLVAR_ATTACKER:                return &battleCtx->attacker;
        case BTLVAR_DEFENDER:                return &battleCtx->defender;
        case BTLVAR_SIDE_EFFECT_MON:         return &battleCtx->sideEffectMon;
        case BTLVAR_FAINTED_MON:             return &battleCtx->faintedMon;
        case BTLVAR_SWITCHED_MON:            return &battleCtx->switchedMon;
        case BTLVAR_MSG_BATTLER_TEMP:        return &battleCtx->msgBattlerTemp;
        case BTLVAR_ATTACKER_STORED_DAMAGE:  return &battleCtx->storedDamage[battleCtx->attacker];
        case BTLVAR_MSG_TEMP:                return &battleCtx->msgTemp;
        case BTLVAR_PAY_DAY_COUNT:           return &battleCtx->payDayCount;
        case BTLVAR_CURRENT_MOVE:            return &battleCtx->moveCur;
        case BTLVAR_TOTAL_TURNS:             return &battleCtx->totalTurns;
        case BTLVAR_MSG_ATTACKER:            return &battleCtx->msgAttacker;
        case BTLVAR_MSG_DEFENDER:            return &battleCtx->msgDefender;
        case BTLVAR_MOVE_TEMP:               return &battleCtx->moveTemp;
        case BTLVAR_LAST_BATTLER_ID:         return &battleCtx->lastBattlerId;
        case BTLVAR_MOVE_POWER:              return &battleCtx->movePower;
        case BTLVAR_AFTER_MOVE_MESSAGE_TYPE: return &battleCtx->afterMoveMessageType;
        case BTLVAR_HP_CALC_TEMP:            return &battleCtx->hpCalcTemp;
        case BTLVAR_RESULT_MASK:             return &battleSys->resultMask;
        case BTLVAR_SIDE_EFFECT_PARAM:       return &battleCtx->sideEffectParam;
        case BTLVAR_MSG_MOVE_TEMP:           return &battleCtx->msgMoveTemp;
        case BTLVAR_MSG_ITEM_TEMP:           return &battleCtx->msgItemTemp;
        case BTLVAR_MSG_ABILITY_TEMP:        return &battleCtx->msgAbilityTemp;
        case BTLVAR_WEATHER_TURNS:           return &battleCtx->fieldConditions.weatherTurns;
        case BTLVAR_BATTLER_SPEED_TEMP:      return &battleCtx->battlerSpeedTemp;
        case BTLVAR_MULTI_HIT_LOOP:          return &battleCtx->multiHitLoop;
        case BTLVAR_ATTACKER_PHYSICAL_DAMAGE_MASK:
            return &battleCtx->turnFlags[battleCtx->attacker].physicalDamageAttackerMask;
        case BTLVAR_ATTACKER_SPECIAL_DAMAGE_MASK:
            return &battleCtx->turnFlags[battleCtx->attacker].specialDamageAttackerMask;
        case BTLVAR_SCRIPT_TEMP:                     return &battleCtx->scriptTemp;
        case BTLVAR_CRITICAL_MUL:                    return &battleCtx->criticalMul;
        case BTLVAR_ATTACKER_LAST_DAMAGE_TAKEN:      return &battleCtx->turnFlags[battleCtx->attacker].lastDamageTaken;
        case BTLVAR_DEFENDER_LAST_DAMAGE_TAKEN:      return &battleCtx->turnFlags[battleCtx->defender].lastDamageTaken;
        case BTLVAR_ATTACKER_SELF_TURN_STATUS_FLAGS: return &battleCtx->selfTurnFlags[battleCtx->attacker].statusFlags;
        case BTLVAR_DEFENDER_SELF_TURN_STATUS_FLAGS: return &battleCtx->selfTurnFlags[battleCtx->defender].statusFlags;
        case BTLVAR_SIDE_EFFECT_MON_SELF_TURN_STATUS_FLAGS:
            return &battleCtx->selfTurnFlags[battleCtx->sideEffectMon].statusFlags;
        case BTLVAR_FLING_TEMP:           return &battleCtx->flingTemp;
        case BTLVAR_FLING_SCRIPT:         return &battleCtx->flingScript;
        case BTLVAR_BATTLE_SYS_STATUS:    return &battleSys->battleStatusMask;
        case BTLVAR_ATTACKER_LOCKED_MOVE: return &battleCtx->moveLockedInto[battleCtx->attacker];
        case BTLVAR_HIT_DAMAGE:           return &battleCtx->hitDamage;
        case BTLVAR_NUM_SAFARI_BALLS:     return &battleSys->safariBalls;
        case BTLVAR_SWITCHED_MON_TEMP:    return &battleCtx->switchedMonTemp;
        case BTLVAR_MOVE_TYPE:            return &battleCtx->moveType;
        case BTLVAR_MOVE_EFFECT_CHANCE:   return &battleCtx->moveEffectChance;
        case BTLVAR_REGULATION_FLAG:      return &battleSys->rulesetMask;
        case BTLVAR_BATTLE_CTX_STATUS_2:  return &battleCtx->battleStatusMask2;
        case BTLVAR_TURN_ORDER_COUNTER:   return &battleCtx->turnOrderCounter;
        case BTLVAR_MAX_BATTLERS:         return &battleSys->maxBattlers;
        case BTLVAR_ATTACKER_TEMP:        return &battleCtx->attackerTemp;
        case BTLVAR_DEFENDER_TEMP:        return &battleCtx->defenderTemp;
        case BTLVAR_DEFENDER_PHYSICAL_DAMAGE_TAKEN:
            return &battleCtx->selfTurnFlags[battleCtx->defender].physicalDamageTaken;
        case BTLVAR_MSG_BATTLER_TEMP_ASSURANCE_DAMAGE_MASK:
            return &battleCtx->turnFlags[battleCtx->msgBattlerTemp].assuranceDamageMask;
        case BTLVAR_DEFENDER_ASSURANCE_DAMAGE_MASK:
            return &battleCtx->turnFlags[battleCtx->defender].assuranceDamageMask;
        case BTLVAR_ATTACKER_SHELL_BELL_DAMAGE_DEALT:
            return &battleCtx->selfTurnFlags[battleCtx->attacker].shellBellDamageDealt;
    }

    return NULL;
}

// size: 0x18
struct PokemonStats {
    /* 0x0 */ int stat[STAT_MAX];
};

static inline void BattleScript_CalcEffortValues(Party *party, int slot, int species) {
    int stat;
    s16 tmp = 0;
    u8 curEVs[STAT_MAX];
    u32 newEV;
    u16 sumEVs;
    u16 item;
    int itemEffect;
    int itemPower;
    Pokemon *mon;
    SpeciesData *personal = SpeciesData_FromMonSpecies(species, HEAP_ID_BATTLE);
    mon = Party_GetPokemonBySlotIndex(party, slot);
    item = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);
    itemEffect = Item_LoadParam(item, ITEM_PARAM_HOLD_EFFECT, HEAP_ID_BATTLE);
    itemPower = Item_LoadParam(item, ITEM_PARAM_EFFECT_PARAM, HEAP_ID_BATTLE);
    sumEVs = 0;

    for (stat = 0; stat < STAT_MAX; stat++) {
        curEVs[stat] = Pokemon_GetValue(mon, MON_DATA_HP_EV + stat, NULL);
        sumEVs += curEVs[stat];
    }

    for (stat = 0; stat < STAT_MAX; stat++) {
        if (sumEVs >= MAX_EVS_ALL_STATS) {
            break;
        }

        switch (stat) {
            case STAT_HP:
                tmp = SpeciesData_GetValue(personal, SPECIES_DATA_EV_HP_YIELD);
                if (itemEffect == HOLD_EFFECT_LVLUP_HP_EV_UP) {
                    tmp += itemPower;
                }
                break;

            case STAT_ATTACK:
                tmp = SpeciesData_GetValue(personal, SPECIES_DATA_EV_ATK_YIELD);
                if (itemEffect == HOLD_EFFECT_LVLUP_ATK_EV_UP) {
                    tmp += itemPower;
                }
                break;

            case STAT_DEFENSE:
                tmp = SpeciesData_GetValue(personal, SPECIES_DATA_EV_DEF_YIELD);
                if (itemEffect == HOLD_EFFECT_LVLUP_DEF_EV_UP) {
                    tmp += itemPower;
                }
                break;

            case STAT_SPEED:
                tmp = SpeciesData_GetValue(personal, SPECIES_DATA_EV_SPEED_YIELD);
                if (itemEffect == HOLD_EFFECT_LVLUP_SPEED_EV_UP) {
                    tmp += itemPower;
                }
                break;

            case STAT_SPECIAL_ATTACK:
                tmp = SpeciesData_GetValue(personal, SPECIES_DATA_EV_SP_ATK_YIELD);
                if (itemEffect == HOLD_EFFECT_LVLUP_SPATK_EV_UP) {
                    tmp += itemPower;
                }
                break;

            case STAT_SPECIAL_DEFENSE:
                tmp = SpeciesData_GetValue(personal, SPECIES_DATA_EV_SP_DEF_YIELD);
                if (itemEffect == HOLD_EFFECT_LVLUP_SPDEF_EV_UP) {
                    tmp += itemPower;
                }
                break;
        }

        if (Pokemon_HasPokerus(party, FlagIndex(slot))) {
            tmp *= 2;
        }

        if (itemEffect == HOLD_EFFECT_EVS_UP_SPEED_DOWN) {
            tmp *= 2;
        }

        // Don't let the sum of all EVs exceed the sum max
        if (sumEVs + tmp > MAX_EVS_ALL_STATS) {
            tmp -= sumEVs + tmp - MAX_EVS_ALL_STATS;
        }

        // Don't let the sum of EVs for this stat exceed the stat-local max
        if (curEVs[stat] + tmp > MAX_EVS_SINGLE_STAT) {
            tmp -= curEVs[stat] + tmp - MAX_EVS_SINGLE_STAT;
        }

        curEVs[stat] += tmp;
        sumEVs += tmp;
        newEV = curEVs[stat];
        Pokemon_SetValue(mon, MON_DATA_HP_EV + stat, &newEV);
    }

    SpeciesData_Free(personal);
}

static void BattleScript_GetExpTask(Unk8063D230 *task, void *inData) {
    int i;
    int slot;
    BattleScriptTaskData *data = (BattleScriptTaskData *)inData;
    Pokemon *mon;
    BattleMessage msg;
    int battler;
    int expBattler;
    MessageLoader *msgLoader = BattleSystem_GetMessageLoader(data->battleSys);
    u32 battleType = BattleSystem_GetBattleType(data->battleSys);
    int item;
    int itemEffect;

    battler = data->battleCtx->faintedMon >> 1 & 1; // init to the side with the fainted mon
    expBattler = BATTLER_PLAYER_1;

    // Figure out which mon we're working on
    for (slot = data->tmpData[GET_EXP_PARTY_SLOT]; slot < BattleSystem_GetPartyCount(data->battleSys, expBattler);
         slot++) {
        mon = BattleSystem_GetPartyPokemon(data->battleSys, expBattler, slot);
        item = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);
        itemEffect = Item_LoadParam(item, ITEM_PARAM_HOLD_EFFECT, HEAP_ID_BATTLE);

        if (itemEffect == HOLD_EFFECT_EXP_SHARE || (data->battleCtx->sideGetExpMask[battler] & FlagIndex(slot))) {
            break;
        }
    }

    if (slot == BattleSystem_GetPartyCount(data->battleSys, expBattler)) {
        data->seqNum = SEQ_GET_EXP_DONE;
    } else if ((battleType & BATTLE_TYPE_DOUBLES) && (battleType & BATTLE_TYPE_AI) == FALSE &&
               data->battleCtx->selectedPartySlot[BATTLER_PLAYER_2] == slot) {
        expBattler = BATTLER_PLAYER_2;
    }

    switch (data->seqNum) {
        case SEQ_GET_EXP_START:
            item = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);
            itemEffect = Item_LoadParam(item, ITEM_PARAM_HOLD_EFFECT, HEAP_ID_BATTLE);

            // Declare victory if all wild mons have been defeated
            if ((battleType & BATTLE_TYPE_TRAINER) == FALSE &&
                data->battleCtx->battleMons[BATTLER_ENEMY_1].curHP +
                        data->battleCtx->battleMons[BATTLER_ENEMY_2].curHP ==
                    0 &&
                Pokemon_GetValue(mon, MON_DATA_HP, NULL) && data->battleCtx->expJinglePlayed == FALSE) {
                fn_803D97F4(1);
                data->battleCtx->expJinglePlayed = TRUE;
                BattleSystem_SetRedHPSoundFlag(data->battleSys, 2); // turn off
            }

            u32 totalExp = 0;
            msg.id = BATTLE_STRING_POKEMON_GAINED_EXP_POINTS;

            if (Pokemon_GetValue(mon, MON_DATA_HP, NULL) &&
                Pokemon_GetValue(mon, MON_DATA_LEVEL, NULL) != MAX_POKEMON_LEVEL) {
                if (data->battleCtx->sideGetExpMask[battler] & FlagIndex(slot)) {
                    totalExp = data->battleCtx->gainedExp;
                }

                if (itemEffect == HOLD_EFFECT_EXP_SHARE) {
                    totalExp += data->battleCtx->sharedExp;
                }

                if (itemEffect == HOLD_EFFECT_EXP_UP) {
                    totalExp = totalExp * 150 / 100;
                }

                if (battleType & BATTLE_TYPE_TRAINER) {
                    totalExp = totalExp * 150 / 100;
                }

                if (BattleSystem_PokemonIsOT(data->battleSys, mon) == FALSE) {
                    totalExp = totalExp * 150 / 100;
                    msg.id = BATTLE_STRING_POKEMON_GAINED_A_BOOSTED_EXP_POINTS;
                }

                u32 newExp = Pokemon_GetValue(mon, MON_DATA_EXPERIENCE, NULL);
                data->tmpData[GET_EXP_NEW_EXP] = newExp - Pokemon_GetCurrentLevelBaseExp(mon);
                newExp += totalExp;

                if (slot == data->battleCtx->selectedPartySlot[expBattler]) {
                    data->battleCtx->battleMons[expBattler].exp = newExp;
                }

                Pokemon_SetValue(mon, MON_DATA_EXPERIENCE, &newExp);
                BattleScript_CalcEffortValues(BattleSystem_GetParty(data->battleSys, expBattler),
                                              slot,
                                              data->battleCtx->battleMons[data->battleCtx->faintedMon].species);
            }

            if (totalExp) {
                msg.tags = TAG_NICKNAME_NUM;
                msg.params[0] = expBattler | (slot << 8);
                msg.params[1] = totalExp;
                data->tmpData[GET_EXP_MSG_INDEX] =
                    BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
                data->tmpData[GET_EXP_MSG_DELAY] = 20;
                data->seqNum++;
            } else {
                data->seqNum = SEQ_GET_EXP_CHECK_DONE;
            }

            break;

        case SEQ_GET_EXP_WAIT_MESSAGE_PRINT:
            if (fn_803D97EC(data->tmpData[GET_EXP_MSG_INDEX]) == FALSE) {
                data->seqNum++;
            }
            break;

        case SEQ_GET_EXP_WAIT_MESSAGE_DELAY:
            data->tmpData[GET_EXP_MSG_DELAY] = 0;
            data->seqNum++;
            break;

        case SEQ_GET_EXP_GAUGE:
            // Only animate the gauge for an active battler
            if (slot == data->battleCtx->selectedPartySlot[expBattler]) {
                BattleController_EmitUpdateExpGauge(data->battleSys,
                                                    data->battleCtx,
                                                    expBattler,
                                                    data->tmpData[GET_EXP_NEW_EXP]);
                data->tmpData[GET_EXP_NEW_EXP] = 0;
                data->seqNum++;
            } else {
                data->seqNum = SEQ_GET_EXP_CHECK_LEVEL_UP;
            }
            break;

        case SEQ_GET_EXP_WAIT_GAUGE:
            if (BattleIO_QueueIsEmpty(data->battleCtx)) {
                data->seqNum++;
            }
            break;

        case SEQ_GET_EXP_CHECK_LEVEL_UP:
            if (Pokemon_ShouldLevelUp(mon)) {
                // Only play the special level-up animation for an active battler
                if (data->battleCtx->selectedPartySlot[expBattler] == slot) {
                    BattleController_EmitPlayStatusEffect(data->battleSys,
                                                          data->battleCtx,
                                                          expBattler,
                                                          BATTLE_ANIMATION_LEVEL_UP);
                    BattleController_EmitPlayLevelUpAnimation(data->battleSys, expBattler);
                }

                data->seqNum = SEQ_GET_EXP_WAIT_LEVEL_UP_EFFECT;
            } else {
                data->seqNum = SEQ_GET_EXP_CHECK_DONE;
            }
            break;

        case SEQ_GET_EXP_WAIT_LEVEL_UP_EFFECT:
            if (BattleIO_QueueIsEmpty(data->battleCtx)) {
                int statParams[STAT_MAX] =
                    {MON_DATA_MAX_HP, MON_DATA_ATK, MON_DATA_DEF, MON_DATA_SP_ATK, MON_DATA_SP_DEF, MON_DATA_SPEED};
                int level = Pokemon_GetValue(mon, MON_DATA_LEVEL, NULL);

                // Cache the stats from the previous level for later
                data->battleCtx->tmpData = fn_8016DF70(HEAP_ID_BATTLE, sizeof(PokemonStats));
                PokemonStats *oldStats = (PokemonStats *)data->battleCtx->tmpData;
                for (i = 0; i < STAT_MAX; i++) {
                    oldStats->stat[i] = Pokemon_GetValue(mon, statParams[i], NULL);
                }

                Pokemon_UpdateFriendship(mon, FRIENDSHIP_EVENT_LEVEL_UP, BattleSystem_GetMapHeader(data->battleSys));
                Pokemon_CalcStats(mon);

                if (data->battleCtx->selectedPartySlot[expBattler] == slot) {
                    BattleSystem_ReloadPokemon(data->battleSys,
                                               data->battleCtx,
                                               expBattler,
                                               data->battleCtx->selectedPartySlot[expBattler]);
                }

                data->battleCtx->levelUpMons |= FlagIndex(slot);
                BattleController_EmitRefreshHPGauge(data->battleSys, data->battleCtx, expBattler);

                msg.id = BATTLE_STRING_POKEMON_GREW_TO_LEVEL;
                msg.tags = TAG_NICKNAME_NUM;
                msg.params[0] = expBattler | (slot << 8);
                msg.params[1] = level;
                data->tmpData[GET_EXP_MSG_INDEX] =
                    BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
                data->seqNum = SEQ_GET_EXP_WAIT_LEVEL_UP_MESSAGE_PRINT;
            }
            break;

        case SEQ_GET_EXP_WAIT_LEVEL_UP_MESSAGE_PRINT:
            if (fn_803D97EC(data->tmpData[GET_EXP_MSG_INDEX]) == FALSE) {
                data->seqNum = SEQ_GET_EXP_CHECK_LEARN_MOVE;
                data->tmpData[GET_EXP_LEARNSET_INDEX] = 0;
            }
            break;

        case SEQ_GET_EXP_CHECK_LEARN_MOVE: {
            u16 move;
            BattleSystem_GetBgConfig(data->battleSys);

            switch (Pokemon_LevelUpMove(mon, &data->tmpData[GET_EXP_LEARNSET_INDEX], &move)) {
                case MOVE_ALREADY_KNOWN:
                    // go to the next move possibly learnable for a given level
                    break;

                case MOVE_NONE: data->seqNum = SEQ_GET_EXP_GAUGE; break;

                case MOVE_TABLE_FULL:
                    data->tmpData[GET_EXP_MOVE] = move;
                    data->seqNum = SEQ_GET_EXP_WANTS_TO_LEARN_MOVE_PRINT;
                    break;

                default:
                    if (data->battleCtx->selectedPartySlot[expBattler] == slot) {
                        BattleSystem_ReloadPokemon(data->battleSys,
                                                   data->battleCtx,
                                                   expBattler,
                                                   data->battleCtx->selectedPartySlot[expBattler]);
                    }

                    msg.id = BATTLE_STRING_POKEMON_LEARNED_MOVE;
                    msg.tags = TAG_NICKNAME_MOVE;
                    msg.params[0] = expBattler | (slot << 8);
                    msg.params[1] = move;
                    data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys,
                                                                           msgLoader,
                                                                           &msg,
                                                                           BattleSystem_GetTextSpeed(data->battleSys));
                    data->seqNum = SEQ_GET_EXP_LEARNED_MOVE_WAIT;
                    break;
            }

            break;
        }

        case SEQ_GET_EXP_WANTS_TO_LEARN_MOVE_PRINT:
            msg.id = BATTLE_STRING_POKEMON_WANTS_TO_LEARN_MOVE;
            msg.tags = TAG_NICKNAME_MOVE;
            msg.params[0] = expBattler | (slot << 8);
            msg.params[1] = data->tmpData[GET_EXP_MOVE];
            data->tmpData[GET_EXP_MSG_INDEX] =
                BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
            data->seqNum++;
            break;

        case SEQ_GET_EXP_CANT_LEARN_MORE_MOVES_PRINT:
            msg.id = BATTLE_STRING_BUT_POKEMON_CANT_LEARN_MORE_THAN_FOUR_MOVES_2;
            msg.tags = TAG_NICKNAME;
            msg.params[0] = expBattler | (slot << 8);
            data->tmpData[GET_EXP_MSG_INDEX] =
                BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
            data->seqNum++;
            break;

        case SEQ_GET_EXP_WANTS_TO_LEARN_MOVE_PRINT_WAIT:
        case SEQ_GET_EXP_CANT_LEARN_MORE_MOVES_PRINT_WAIT:
        case SEQ_GET_EXP_ONE_TWO_POOF_WAIT:
        case SEQ_GET_EXP_FORGOT_HOW_TO_USE_WAIT:
        case SEQ_GET_EXP_AND_DOTDOTDOT_WAIT:
        case SEQ_GET_EXP_MAKE_IT_FORGET_CANCELLED_WAIT:
            if (fn_803D97EC(data->tmpData[GET_EXP_MSG_INDEX]) == FALSE) {
                data->seqNum++;
            }
            break;

        case SEQ_GET_EXP_MAKE_IT_FORGET_PROMPT:
            BattleController_EmitShowYesNoMenu(data->battleSys,
                                               data->battleCtx,
                                               expBattler,
                                               BATTLE_STRING_MAKE_IT_FORGET_ANOTHER_MOVE_YES_NO,
                                               1,
                                               0,
                                               0);
            data->seqNum++;
            break;

        case SEQ_GET_EXP_MAKE_IT_FORGET_ANSWER:
            if (BattleContext_IOBufferVal(data->battleCtx, expBattler)) {
                if (BattleContext_IOBufferVal(data->battleCtx, expBattler) == PLAYER_INPUT_CANCEL) {
                    data->seqNum = SEQ_GET_EXP_MAKE_IT_FORGET_CANCELLED;
                } else {
                    msg.id = BATTLE_STRING_WHICH_MOVE_SHOULD_BE_FORGOTTEN_2;
                    msg.tags = TAG_NONE;
                    data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys,
                                                                           msgLoader,
                                                                           &msg,
                                                                           BattleSystem_GetTextSpeed(data->battleSys));
                    data->seqNum = SEQ_GET_EXP_MAKE_IT_FORGET_WAIT;
                }
            }
            break;

        case SEQ_GET_EXP_MAKE_IT_FORGET_WAIT:
            if (fn_803D97EC(data->tmpData[GET_EXP_MSG_INDEX]) == FALSE) {
                BattleController_EmitForgetMove(data->battleSys, expBattler, data->tmpData[GET_EXP_MOVE], slot);
                data->seqNum++;
            }
            break;

        case SEQ_GET_EXP_MAKE_IT_FORGET_INPUT_TAKEN:
            if (BattleContext_IOBufferVal(data->battleCtx, expBattler) == PLAYER_INPUT_CANCEL) {
                data->seqNum = SEQ_GET_EXP_MAKE_IT_FORGET_CANCELLED;
            } else if (BattleContext_IOBufferVal(data->battleCtx, expBattler)) {
                data->tmpData[GET_EXP_MOVE_SLOT] = data->battleCtx->ioBuffer[expBattler][0] - 1;
                data->seqNum = SEQ_GET_EXP_ONE_TWO_POOF;
            }
            break;

        case SEQ_GET_EXP_MAKE_IT_FORGET_CANCELLED:
            msg.id = BATTLE_STRING_WELL_THEN;
            msg.tags = TAG_NONE;
            data->tmpData[GET_EXP_MSG_INDEX] =
                BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
            data->seqNum++;
            break;

        case SEQ_GET_EXP_GIVE_UP_LEARNING_PROMPT:
            BattleController_EmitShowYesNoMenu(data->battleSys,
                                               data->battleCtx,
                                               expBattler,
                                               BATTLE_STRING_SHOULD_POKEMON_GIVE_UP_ON_LEARNING_MOVE,
                                               2,
                                               data->tmpData[GET_EXP_MOVE],
                                               0);
            data->seqNum++;
            break;

        case SEQ_GET_EXP_GIVE_UP_LEARNING_ANSWER:
            if (BattleContext_IOBufferVal(data->battleCtx, expBattler)) {
                if (BattleContext_IOBufferVal(data->battleCtx, expBattler) == PLAYER_INPUT_CANCEL) {
                    data->seqNum = SEQ_GET_EXP_WANTS_TO_LEARN_MOVE_PRINT;
                } else {
                    msg.id = BATTLE_STRING_POKEMON_DID_NOT_LEARN_MOVE_2;
                    msg.tags = TAG_NICKNAME_MOVE;
                    msg.params[0] = expBattler | (slot << 8);
                    msg.params[1] = data->tmpData[GET_EXP_MOVE];
                    data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys,
                                                                           msgLoader,
                                                                           &msg,
                                                                           BattleSystem_GetTextSpeed(data->battleSys));
                    data->seqNum = SEQ_GET_EXP_GIVE_UP_LEARNING_WAIT;
                }
            }
            break;

        case SEQ_GET_EXP_GIVE_UP_LEARNING_WAIT:
            if (fn_803D97EC(data->tmpData[GET_EXP_MSG_INDEX]) == FALSE) {
                // Check for another move to learn
                data->seqNum = SEQ_GET_EXP_CHECK_LEARN_MOVE;
            }
            break;

        case SEQ_GET_EXP_ONE_TWO_POOF:
            msg.id = BATTLE_STRING_BATTLE_ONE_TWO_AND_POOF;
            msg.tags = TAG_NONE;
            data->tmpData[GET_EXP_MSG_INDEX] =
                BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
            data->seqNum++;
            break;

        case SEQ_GET_EXP_FORGOT_HOW_TO_USE:
            msg.id = BATTLE_STRING_BATTLE_POKEMON_FORGOT_HOW_TO_USE_MOVE;
            msg.tags = TAG_NICKNAME_MOVE;
            msg.params[0] = expBattler | (slot << 8);
            msg.params[1] = Pokemon_GetValue(mon, MON_DATA_MOVE1 + data->tmpData[GET_EXP_MOVE_SLOT], NULL);
            data->tmpData[GET_EXP_MSG_INDEX] =
                BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
            data->seqNum++;
            break;

        case SEQ_GET_EXP_AND_DOTDOTDOT:
            msg.id = BATTLE_STRING_BATTLE_AND_DOT_DOT_DOT;
            msg.tags = TAG_NONE;
            data->tmpData[GET_EXP_MSG_INDEX] =
                BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
            data->seqNum++;
            break;

        case SEQ_GET_EXP_LEARNED_MOVE: {
            msg.id = BATTLE_STRING_BATTLE_POKEMON_LEARNED_MOVE;
            msg.tags = TAG_NICKNAME_MOVE;
            msg.params[0] = expBattler | (slot << 8);
            msg.params[1] = data->tmpData[GET_EXP_MOVE];
            data->tmpData[GET_EXP_MSG_INDEX] =
                BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));

            int ppUps = 0;
            Pokemon_SetValue(mon, MON_DATA_MOVE1_PP_UPS + data->tmpData[GET_EXP_MOVE_SLOT], &ppUps);
            Pokemon_SetMoveSlot(mon, data->tmpData[GET_EXP_MOVE], data->tmpData[GET_EXP_MOVE_SLOT]);

            if (data->battleCtx->selectedPartySlot[expBattler] == slot) {
                BattleSystem_ReloadPokemon(data->battleSys,
                                           data->battleCtx,
                                           expBattler,
                                           data->battleCtx->selectedPartySlot[expBattler]);
            }

            data->seqNum = SEQ_GET_EXP_LEARNED_MOVE_WAIT;
            break;
        }

        case SEQ_GET_EXP_LEARNED_MOVE_WAIT:
            if (fn_803D97EC(data->tmpData[GET_EXP_MSG_INDEX]) == FALSE) {
                // Check for another move to learn
                data->seqNum = SEQ_GET_EXP_CHECK_LEARN_MOVE;
            }
            break;

        case SEQ_GET_EXP_CHECK_DONE:
            data->battleCtx->sideGetExpMask[battler] &= (FlagIndex(slot) ^ 0xFFFFFFFF);
            data->tmpData[GET_EXP_PARTY_SLOT] = slot + 1;
            data->seqNum = SEQ_GET_EXP_START;
            break;

        case SEQ_GET_EXP_DONE:
            data->battleCtx->taskData = NULL;
            fn_8016E0A0(inData);
            fn_803DEF3C(task);
            break;
    }
}

// Emptied in this game: it ends without clearing battleCtx->taskData.
static void BattleScript_CatchMonTask(Unk8063D230 *task, void *inData) {
    fn_8016E0A0(inData);
    fn_803DEF3C(task);
}

static int BattleScript_Battler(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn) {
    int battlerOut;
    BattlerData *battlerData;
    int maxBattlers, expectedBattlerType, side;

    switch (battlerIn) {
        default:
        case BTLSCR_ATTACKER:           battlerOut = battleCtx->attacker; break;

        case BTLSCR_DEFENDER:           battlerOut = battleCtx->defender; break;

        case BTLSCR_FAINTED_MON:        battlerOut = battleCtx->faintedMon; break;

        case BTLSCR_SWITCHED_MON:
        case BTLSCR_SWITCHED_MON_AFTER: battlerOut = battleCtx->switchedMon; break;

        case BTLSCR_SIDE_EFFECT_MON:    battlerOut = battleCtx->sideEffectMon; break;

        case BTLSCR_ABILITY_MON:        battlerOut = battleCtx->abilityMon; break;

        case BTLSCR_ENEMY:
            maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
            for (battlerOut = 0; battlerOut < maxBattlers; battlerOut++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, battlerOut);
                if (battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) {
                    break;
                }
            }
            break;

        case BTLSCR_ENEMY_SLOT_1:
            maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
            for (battlerOut = 0; battlerOut < maxBattlers; battlerOut++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, battlerOut);
                if (battlerData->battlerType == BATTLER_TYPE_ENEMY_SIDE_SLOT_1 ||
                    battlerData->battlerType == BATTLER_TYPE_SOLO_ENEMY) {
                    break;
                }
            }
            break;

        case BTLSCR_ENEMY_SLOT_2:
            if (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES) {
                expectedBattlerType = BATTLER_TYPE_ENEMY_SIDE_SLOT_2;
            } else {
                expectedBattlerType = BATTLER_TYPE_SOLO_ENEMY;
            }

            maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
            for (battlerOut = 0; battlerOut < maxBattlers; battlerOut++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, battlerOut);
                if (battlerData->battlerType == expectedBattlerType) {
                    break;
                }
            }
            break;

        case BTLSCR_PLAYER:
            maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
            for (battlerOut = 0; battlerOut < maxBattlers; battlerOut++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, battlerOut);
                if ((battlerData->battlerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) {
                    break;
                }
            }
            break;

        case BTLSCR_PLAYER_SLOT_1:
            maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
            for (battlerOut = 0; battlerOut < maxBattlers; battlerOut++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, battlerOut);
                if (battlerData->battlerType == BATTLER_TYPE_PLAYER_SIDE_SLOT_1 ||
                    battlerData->battlerType == BATTLER_TYPE_SOLO_PLAYER) {
                    break;
                }
            }
            break;

        case BTLSCR_PLAYER_SLOT_2:
            if (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES) {
                expectedBattlerType = BATTLER_TYPE_PLAYER_SIDE_SLOT_2;
            } else {
                expectedBattlerType = BATTLER_TYPE_SOLO_PLAYER;
            }

            maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
            for (battlerOut = 0; battlerOut < maxBattlers; battlerOut++) {
                battlerData = BattleSystem_GetBattlerData(battleSys, battlerOut);
                if (battlerData->battlerType == expectedBattlerType) {
                    break;
                }
            }
            break;

        case BTLSCR_MSG_ATTACKER:     battlerOut = battleCtx->msgAttacker; break;

        case BTLSCR_MSG_DEFENDER:     battlerOut = battleCtx->msgDefender; break;

        case BTLSCR_ATTACKER_PARTNER: {
            int battlers = BattleSystem_GetMaxBattlers(battleSys);
            for (battlerOut = 0; battlerOut < battlers; battlerOut++) {
                if (battlerOut != battleCtx->attacker &&
                    BattleSystem_GetBattlerSide(battleSys, battlerOut) ==
                        BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker)) {
                    break;
                }
            }

            if (battlerOut == battlers) {
                battlerOut = 0;
            }
            break;
        }

        case BTLSCR_DEFENDER_PARTNER: {
            int battlers = BattleSystem_GetMaxBattlers(battleSys);
            for (battlerOut = 0; battlerOut < battlers; battlerOut++) {
                if (battlerOut != battleCtx->defender &&
                    BattleSystem_GetBattlerSide(battleSys, battlerOut) ==
                        BattleSystem_GetBattlerSide(battleSys, battleCtx->defender)) {
                    break;
                }
            }

            if (battlerOut == battlers) {
                battlerOut = 0;
            }
            break;
        }

        case BTLSCR_ATTACKER_ENEMY:
            maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
            side = BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker);

            for (battlerOut = 0; battlerOut < maxBattlers; battlerOut++) {
                if (side != BattleSystem_GetBattlerSide(battleSys, battlerOut)) {
                    break;
                }
            }
            break;

        case BTLSCR_DEFENDER_ENEMY:
            maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
            side = BattleSystem_GetBattlerSide(battleSys, battleCtx->defender);

            for (battlerOut = 0; battlerOut < maxBattlers; battlerOut++) {
                if (side != BattleSystem_GetBattlerSide(battleSys, battlerOut)) {
                    break;
                }
            }
            break;

        case BTLSCR_MSG_TEMP:
        case BTLSCR_MSG_BATTLER_TEMP: battlerOut = battleCtx->msgBattlerTemp; break;
    }

    return battlerOut;
}

static inline void BattleAI_SetHeldItem(BattleContext *battleCtx, u8 battler, u16 item) {
    battleCtx->aiContext.battlerHeldItems[battler] = item;
}

static inline int BattleMessage_PokeTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn) {
    int battler = BattleScript_Battler(battleSys, battleCtx, battlerIn);
    int tag = battler;
    tag |= battleCtx->selectedPartySlot[battler] << 8;

    return tag;
}

static inline int BattleMessage_PoffinTag(BattleContext *battleCtx, int battlerIn) {
    int poffin;
    switch (battlerIn) {
        case BTLSCR_MSG_TEMP: poffin = battleCtx->msgTemp; break;
    }

    return poffin;
}

static inline int BattleMessage_FlavorTag(BattleContext *battleCtx, int battlerIn) {
    int flavor;
    switch (battlerIn) {
        case BTLSCR_MSG_TEMP: flavor = battleCtx->msgTemp; break;
    }

    return flavor;
}

static inline int BattleMessage_TrainerClassTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn) {
    return BattleScript_Battler(battleSys, battleCtx, battlerIn);
}

static inline int BattleMessage_TrainerNameTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn) {
    return BattleScript_Battler(battleSys, battleCtx, battlerIn);
}

static void BattleMessageParams_Make(BattleContext *battleCtx, BattleMessageParams *msgParams) {
    int i;
    int tagCount = 0;

    msgParams->id = BattleScript_Read(battleCtx);
    msgParams->tags = BattleScript_Read(battleCtx);

    switch (msgParams->tags) {
        case TAG_NONE:                                            tagCount = 0; break;

        case TAG_NONE_SIDE_CONSCIOUS:
        case TAG_NICKNAME:
        case TAG_MOVE:
        case TAG_STAT:
        case TAG_ITEM:
        case TAG_NUMBER:
        case TAG_NUMBERS:
        case TAG_TRNAME:                                          tagCount = 1; break;

        case TAG_NICKNAME_NICKNAME:
        case TAG_NICKNAME_MOVE:
        case TAG_NICKNAME_ABILITY:
        case TAG_NICKNAME_STAT:
        case TAG_NICKNAME_TYPE:
        case TAG_NICKNAME_POKE:
        case TAG_NICKNAME_ITEM:
        case TAG_NICKNAME_POFFIN:
        case TAG_NICKNAME_NUM:
        case TAG_NICKNAME_TRNAME:
        case TAG_NICKNAME_BOX:
        case TAG_MOVE_SIDE:
        case TAG_MOVE_NICKNAME:
        case TAG_MOVE_MOVE:
        case TAG_ABILITY_NICKNAME:
        case TAG_ITEM_MOVE:
        case TAG_NUMBER_NUMBER:
        case TAG_TRNAME_TRNAME:
        case TAG_TRNAME_NICKNAME:
        case TAG_TRNAME_ITEM:
        case TAG_TRNAME_NUM:
        case TAG_TRCLASS_TRNAME:                                  tagCount = 2; break;

        case TAG_NICKNAME_NICKNAME_MOVE:
        case TAG_NICKNAME_NICKNAME_ABILITY:
        case TAG_NICKNAME_NICKNAME_ITEM:
        case TAG_NICKNAME_MOVE_MOVE:
        case TAG_NICKNAME_MOVE_NUMBER:
        case TAG_NICKNAME_ABILITY_NICKNAME:
        case TAG_NICKNAME_ABILITY_MOVE:
        case TAG_NICKNAME_ABILITY_ITEM:
        case TAG_NICKNAME_ABILITY_STAT:
        case TAG_NICKNAME_ABILITY_TYPE:
        case TAG_NICKNAME_ABILITY_STATUS:
        case TAG_NICKNAME_ABILITY_NUMBER:
        case TAG_NICKNAME_ITEM_NICKNAME:
        case TAG_NICKNAME_ITEM_MOVE:
        case TAG_NICKNAME_ITEM_STAT:
        case TAG_NICKNAME_ITEM_STATUS:
        case TAG_NICKNAME_BOX_BOX:
        case TAG_ITEM_NICKNAME_FLAVOR:
        case TAG_TRNAME_NICKNAME_NICKNAME:
        case TAG_TRCLASS_TRNAME_NICKNAME:
        case TAG_TRCLASS_TRNAME_ITEM:                             tagCount = 3; break;

        case TAG_NICKNAME_ABILITY_NICKNAME_MOVE:
        case TAG_NICKNAME_ABILITY_NICKNAME_ABILITY:
        case TAG_NICKNAME_ABILITY_NICKNAME_STAT:
        case TAG_NICKNAME_ITEM_NICKNAME_ITEM:
        case TAG_TRNAME_NICKNAME_TRNAME_NICKNAME:
        case TAG_TRCLASS_TRNAME_NICKNAME_NICKNAME:
        case TAG_TRCLASS_TRNAME_NICKNAME_TRNAME:
        case TAG_TRCLASS_TRNAME_TRCLASS_TRNAME:                   tagCount = 4; break;

        case TAG_TRCLASS_TRNAME_NICKNAME_TRCLASS_TRNAME_NICKNAME: tagCount = 6; break;
    }

    for (i = 0; i < tagCount; i++) {
        msgParams->params[i] = BattleScript_Read(battleCtx);
    }
}

static void BattleMessage_Make(BattleSystem *battleSys,
                               BattleContext *battleCtx,
                               BattleMessageParams *msgParams,
                               BattleMessage *msg) {
    msg->id = msgParams->id;
    msg->tags = msgParams->tags;

    switch (msg->tags) {
        case TAG_NONE: break;

        case TAG_NONE_SIDE_CONSCIOUS:
            msg->params[0] = BattleScript_Battler(battleSys, battleCtx, msgParams->params[0]);
            break;

        case TAG_NICKNAME: msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]); break;

        case TAG_MOVE:     msg->params[0] = BattleMessage_MoveTag(battleCtx, msgParams->params[0]); break;

        case TAG_STAT:     msg->params[0] = BattleMessage_StatTag(battleCtx, msgParams->params[0]); break;

        case TAG_ITEM:     msg->params[0] = BattleMessage_ItemTag(battleCtx, msgParams->params[0]); break;

        case TAG_NUMBER:
        case TAG_NUMBERS:  msg->params[0] = BattleMessage_NumTag(battleCtx, msgParams->params[0]); break;

        case TAG_TRNAME:
            msg->params[0] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[0]);
            break;

        case TAG_NICKNAME_NICKNAME:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
            break;

        case TAG_NICKNAME_MOVE:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_MoveTag(battleCtx, msgParams->params[1]);
            break;

        case TAG_NICKNAME_ABILITY:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
            break;

        case TAG_NICKNAME_STAT:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_StatTag(battleCtx, msgParams->params[1]);
            break;

        case TAG_NICKNAME_TYPE:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_TypeTag(battleCtx, msgParams->params[1]);
            break;

        case TAG_NICKNAME_POKE:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_PokeTag(battleSys, battleCtx, msgParams->params[1]);
            break;

        case TAG_NICKNAME_ITEM:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_ItemTag(battleCtx, msgParams->params[1]);
            if (msg->id == BATTLE_STRING_POKEMON_OBTAINED_ONE_ITEM) {
                lbl_8048CE28._0C = BattleScript_Battler(battleSys, battleCtx, msgParams->params[0]);
            }
            break;

        case TAG_NICKNAME_POFFIN:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_PoffinTag(battleCtx, msgParams->params[1]);
            break;

        case TAG_NICKNAME_NUM:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_NumTag(battleCtx, msgParams->params[1]);
            break;

        case TAG_NICKNAME_TRNAME:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
            break;

        case TAG_NICKNAME_BOX:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = msgParams->params[1];
            break;

        case TAG_MOVE_SIDE:
            msg->params[0] = BattleMessage_MoveTag(battleCtx, msgParams->params[0]);
            msg->params[1] = BattleScript_Battler(battleSys, battleCtx, msgParams->params[1]);
            break;

        case TAG_MOVE_NICKNAME:
            msg->params[0] = BattleMessage_MoveTag(battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
            break;

        case TAG_MOVE_MOVE:
            msg->params[0] = BattleMessage_MoveTag(battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_MoveTag(battleCtx, msgParams->params[1]);
            break;

        case TAG_ABILITY_NICKNAME:
            msg->params[0] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
            break;

        case TAG_ITEM_MOVE:
            msg->params[0] = BattleMessage_ItemTag(battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_MoveTag(battleCtx, msgParams->params[1]);
            break;

        case TAG_NUMBER_NUMBER:
            msg->params[0] = BattleMessage_NumTag(battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_NumTag(battleCtx, msgParams->params[1]);
            break;

        case TAG_TRNAME_TRNAME:
            msg->params[0] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
            break;

        case TAG_TRNAME_NICKNAME:
            msg->params[0] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
            break;

        case TAG_TRNAME_ITEM:
            msg->params[0] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_ItemTag(battleCtx, msgParams->params[1]);
            break;

        case TAG_TRNAME_NUM:
            msg->params[0] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_NumTag(battleCtx, msgParams->params[1]);
            break;

        case TAG_TRCLASS_TRNAME:
            msg->params[0] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
            break;

        case TAG_NICKNAME_NICKNAME_MOVE:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_MoveTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_NICKNAME_ABILITY:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_NICKNAME_ITEM:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_ItemTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_MOVE_MOVE:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_MoveTag(battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_MoveTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_MOVE_NUMBER:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_MoveTag(battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_NumTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_ABILITY_NICKNAME:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_ABILITY_MOVE:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_MoveTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_ABILITY_ITEM:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_ItemTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_ABILITY_STAT:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_StatTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_ABILITY_TYPE:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_TypeTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_ABILITY_STATUS:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_StatusTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_ABILITY_NUMBER:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_NumTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_ITEM_NICKNAME:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_ItemTag(battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_ITEM_MOVE:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_ItemTag(battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_MoveTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_ITEM_STAT:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_ItemTag(battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_StatTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_ITEM_STATUS:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_ItemTag(battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_StatusTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_BOX_BOX:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = msgParams->params[1];
            msg->params[2] = msgParams->params[2];
            break;

        case TAG_ITEM_NICKNAME_FLAVOR:
            msg->params[0] = BattleMessage_ItemTag(battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_FlavorTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_TRNAME_NICKNAME_NICKNAME:
            msg->params[0] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
            break;

        case TAG_TRCLASS_TRNAME_NICKNAME:
            msg->params[0] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
            break;

        case TAG_TRCLASS_TRNAME_ITEM:
            msg->params[0] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_ItemTag(battleCtx, msgParams->params[2]);
            break;

        case TAG_NICKNAME_ABILITY_NICKNAME_MOVE:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
            msg->params[3] = BattleMessage_MoveTag(battleCtx, msgParams->params[3]);
            break;

        case TAG_NICKNAME_ABILITY_NICKNAME_ABILITY:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
            msg->params[3] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[3]);
            break;

        case TAG_NICKNAME_ABILITY_NICKNAME_STAT:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_AbilityTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
            msg->params[3] = BattleMessage_StatTag(battleCtx, msgParams->params[3]);
            break;

        case TAG_NICKNAME_ITEM_NICKNAME_ITEM:
            msg->params[0] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_ItemTag(battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
            msg->params[3] = BattleMessage_ItemTag(battleCtx, msgParams->params[3]);
            break;

        case TAG_TRNAME_NICKNAME_TRNAME_NICKNAME:
            msg->params[0] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[2]);
            msg->params[3] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[3]);
            break;

        case TAG_TRCLASS_TRNAME_NICKNAME_NICKNAME:
            msg->params[0] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
            msg->params[3] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[3]);
            break;

        case TAG_TRCLASS_TRNAME_NICKNAME_TRNAME:
            msg->params[0] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
            msg->params[3] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[3]);
            break;

        case TAG_TRCLASS_TRNAME_TRCLASS_TRNAME:
            msg->params[0] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[2]);
            msg->params[3] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[3]);
            break;

        case TAG_TRCLASS_TRNAME_NICKNAME_TRCLASS_TRNAME_NICKNAME:
            msg->params[0] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[0]);
            msg->params[1] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[1]);
            msg->params[2] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[2]);
            msg->params[3] = BattleMessage_TrainerClassTag(battleSys, battleCtx, msgParams->params[3]);
            msg->params[4] = BattleMessage_TrainerNameTag(battleSys, battleCtx, msgParams->params[4]);
            msg->params[5] = BattleMessage_NameTag(battleSys, battleCtx, msgParams->params[5]);
            break;
    }
}

static int BattleMessage_NameTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn) {
    int battler = BattleScript_Battler(battleSys, battleCtx, battlerIn);
    int tag = battler;

    if (battlerIn == BTLSCR_SWITCHED_MON_AFTER) {
        tag |= battleCtx->switchedPartySlot[battler] << 8;
    } else {
        tag |= battleCtx->selectedPartySlot[battler] << 8;
    }

    return tag;
}

static int BattleMessage_MoveTag(BattleContext *battleCtx, int battlerIn) {
    int move;
    switch (battlerIn) {
        case BTLSCR_ATTACKER: move = battleCtx->moveCur; break;

        case BTLSCR_MSG_TEMP: move = battleCtx->msgMoveTemp; break;

        default:              break;
    }

    return move;
}

static int BattleMessage_ItemTag(BattleContext *battleCtx, int battlerIn) {
    int item;
    switch (battlerIn) {
        case BTLSCR_ATTACKER:
            item = battleCtx->battleMons[battleCtx->attacker].heldItem;
            BattleAI_SetHeldItem(battleCtx, battleCtx->attacker, item);
            break;

        case BTLSCR_DEFENDER:
            item = battleCtx->battleMons[battleCtx->defender].heldItem;
            BattleAI_SetHeldItem(battleCtx, battleCtx->defender, item);
            break;

        case BTLSCR_MSG_BATTLER_TEMP:
            item = battleCtx->battleMons[battleCtx->msgBattlerTemp].heldItem;
            BattleAI_SetHeldItem(battleCtx, battleCtx->msgBattlerTemp, item);
            break;

        case BTLSCR_MSG_TEMP: item = battleCtx->msgItemTemp; break;

        default:              break;
    }

    return item;
}

static int BattleMessage_NumTag(BattleContext *battleCtx, int battlerIn) {
    int num;
    if (battlerIn == BTLSCR_MSG_TEMP) {
        num = battleCtx->msgTemp;
    }

    return num;
}

static int BattleMessage_TypeTag(BattleContext *battleCtx, int battlerIn) {
    int type;
    if (battlerIn == BTLSCR_MSG_TEMP) {
        type = battleCtx->msgTemp;
    }

    return type;
}

static int BattleMessage_AbilityTag(BattleSystem *battleSys, BattleContext *battleCtx, int battlerIn) {
    int ability, battler;
    switch (battlerIn) {
        case BTLSCR_MSG_TEMP: ability = battleCtx->msgAbilityTemp; break;

        default:
            battler = BattleScript_Battler(battleSys, battleCtx, battlerIn);
            ability = battleCtx->battleMons[battler].ability;
            BattleAI_SetAbility(battleCtx, battler, ability);
            break;
    }

    return ability;
}

static int BattleMessage_StatTag(BattleContext *battleCtx, int battlerIn) {
    int status;
    if (battlerIn == BTLSCR_MSG_TEMP) {
        status = battleCtx->msgTemp;
    }

    return status;
}

static int BattleMessage_StatusTag(BattleContext *battleCtx, int battlerIn) {
    int status;
    if (battlerIn == BTLSCR_MSG_TEMP) {
        status = battleCtx->msgTemp;
    }

    return status;
}
