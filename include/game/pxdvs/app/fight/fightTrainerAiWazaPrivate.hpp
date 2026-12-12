#ifndef FIGHT_TRAINER_AI_WAZA_PRIVATE_HPP
#define FIGHT_TRAINER_AI_WAZA_PRIVATE_HPP
#include <global.h>
struct FIGHT_FLOOR;
struct FIGHT_TRAINER;
struct FightOutPokemon;
typedef s32 (*AiWazaFunc)(void*,void*,u16,void*);
typedef u8 (*AiWazaHitFunc)(void*,void*,u16,void*);
extern "C" {
u8 dbgMenuFightGetFightTrainerAiLastValueReviseFlag();
u8 fightAi_FixedActCheck(void*,void*,u16,void*);void *fightAi_GetWazaDataIDFromFixActDef(void*,void*,u8);u16 fightAi_GetWazaDataIDFromFixActWaza(void*,void*,u8);s16 fightAi_ThreatEnemyValue(FIGHT_TRAINER*,FightOutPokemon*,FightOutPokemon*,s16,u16,s8,s8);
void *fightFloorGetFightOutPokemonPtrToFightTrainerPtr(void*,void*);u16 fightFloorGetFightTrainerFightOutPokemonPtrAry(void*,void*,void**,u8,u8);u16 fightFloorGetValidFightOutPokemonCount(void*,u8,void*,u8);
u32 fightFloor_GetFightTypeEntryPokemonNum(FIGHT_FLOOR*);
u32 fightFloor_GetFightTypeFightoutPokemonNum(FIGHT_FLOOR*);
u32 fightFloor_GetFightTypeTrainerNum(FIGHT_FLOOR*);
u8 fightOutPokemonCheckFightOut(void*);void fightOutPokemonCreateFightActionAttackWaza(void*,u32,u32,u32,void*,u32,s32,s32,u32);s16 fightOutPokemonGetFightEntryId(void*);void *fightOutPokemonGetPokemonPtr(void*);u8 fightOutPokemon_GetFixAiDef(void*);u8 fightOutPokemon_GetFixAiWaza(void*);void fightOutPokemon_SetFixAiWaza(void*,u8);
void *fightSeqSelectDefensePokemonPtr(void*,u16,u16,s32(*)(),u8,u8,s32);s32 fightSideGetHikaeFightPokemonNum(void*,u16,u32,u32);void *fightTargetGetPtr(u32,void*,u16);
void *fightTargetGetPtrAsNowFightType(u16,void*);
s32 fightTargetGetTragetPtrToRelativeHostSideFightTargetId(void*,u16);
s32 fightTrainerAiAddValue(s32,s32);s32 fightTrainerAiAddValueByAddsubDataId(s32,void*,u16);u8 fightTrainerAiCheckHaveFightOutPokemonWazaDataId(void*,void*,u16,s16*,u8);
bool fightTrainerAiDB_GetDefensePokemonRndSelectFlag(u16 aiDataId);
u8 fightTrainerAiDB_GetLastValueRevise(u16 aiDataId);
bool fightTrainerAiDB_GetWazaDamageFlag(u16 aiDataId);
bool fightTrainerAiDB_GetWazaHitFlag(u16 aiDataId);
bool fightTrainerAiDB_GetWazaInitValueFlag(u16 aiDataId);
bool fightTrainerAiDB_GetWazaRndSelectFlag(u16 aiDataId);
u8 fightTrainerAiDB_GetWazaTypeReviseTypeDataId(u16 aiDataId, u8 index);
u8 fightTrainerAiDB_GetWazaTypeReviseValue(u16 aiDataId, u8 index);
u8 fightTrainerAiDB_GetZokuseiReviseValue(u16 aiDataId, u8 index);
u8 fightTrainerAiDB_GetZokuseiReviseZokuseiDataId(u16 aiDataId, u8 index);
u8 fightTrainerAiGetFightOutPokemonKeyPlayerFlag(void*,void*);u16 fightTrainerAiGetFightOutPokemonNowHp(void*,void*);u8 fightTrainerAiGetFightOutPokemonPartDataId(void*,void*);u16 fightTrainerAiGetFightOutPokemonSoubiItemSoubiDataId(void*,void*);u16 fightTrainerAiGetFightOutPokemonWazaDataId(void*,void*,u8);u16 fightTrainerAiGetFightOutPokemonWazaDataIdAry(void*,void*,u16*,s16*,u8);u16 fightTrainerAiGetFightOutPokemonZokuseiDataIdWazaJoutaiDataId(void*,void*,u16,u16);s32 fightTrainerAiGetValueAryMaxBanme(s32*,u16,u8);
u8 fightTrainerAiGetWazaAvg(void*,u16);u16 fightTrainerAiGetWazaIryoku(void*,u16);u8 fightTrainerAiGetWazaRangeId(void*,u16);u8 fightTrainerAiGetWazaRiskFlag(void*,u16);u8 fightTrainerAiGetWazaTypeId(void*,u16,u8);u16 fightTrainerAiGetWazaZokuseiDataId(void*,u16,void*);
u8 fightTrainerAiIsFightOutPokemonAllAbiCntTakai(void*,void*);u8 fightTrainerAiIsFightOutPokemonJoutaiDataId(void*,void*,u16);u8 fightTrainerAiIsFightOutPokemonJoutaiNormal(void*,void*);u8 fightTrainerAiIsFightOutPokemonNokoriHpHikui(void*,void*);u8 fightTrainerAiIsFightOutPokemonNokoriWazaPpHikui(void*,void*,u8);u8 fightTrainerAiIsFightOutPokemonTokuseiDataId(void*,void*,u16);u8 fightTrainerAiIsWazaAvgTakai(void*,u16);u8 fightTrainerAiIsWazaTypeId(void*,u16,u8);s32 fightTrainerAiReviseValueByAddsubDataId(s32,u8,void*,u16);
s32 fightTrainerAiWazaDamageFightPokemonNull(void*,void*,u16,void*);s32 fightTrainerAiWazaDamageNull(void*,void*,u16,void*);u8 fightTrainerAiWazaHitNull(void*,void*,u16,void*);s32 fightTrainerAiWazaValueNull(void*,void*,u16,void*);s32 fightTrainerAiWazaValueToriaezutukae(void*,void*,u16,void*);
u16 fightTrainerDB_GetAiDataId(u16);u8 fightTrainerPokemonPartDB_GetWazaTypeRevise(u16,u8);u16 fightTrainer_GetFightTrainerDataId(void*);void pokemonGetMezamerupower(void*,u16*,u16*);u8 wazaDB_GetBouon(u16);AiWazaFunc wazaDB_GetFightTrainerAiWazaDamageFightPokemonFuncPtr(u16);AiWazaFunc wazaDB_GetFightTrainerAiWazaDamageFuncPtr(u16);AiWazaHitFunc wazaDB_GetFightTrainerAiWazaHitFuncPtr(u16);AiWazaFunc wazaDB_GetFightTrainerAiWazaValueFuncPtr(u16);u8 wazaDB_GetRangeId(u16);
extern u8 fight_action_data_waza[];
s32 _fightTrainerAiWazaSubDefensePokemon__FP13FIGHT_TRAINERP15FightOutPokemonUsPUsUsPP15FightOutPokemonPP15FightOutPokemonPs(void*,void*,u16,u16*,u16,void**,void**,s16*);
s32 _fightTrainerAiWazaSubWaza__FP13FIGHT_TRAINERP15FightOutPokemonUsPUsPsP15FightOutPokemonUs(void*,void*,u16,u16*,s16*,void*,u16);
s32 fightTrainerAiWazaDoWazaDamageFightPokemonFunc(void*,void*,u16,void*,u8);s32 fightTrainerAiWazaDoWazaDamageFunc(void*,void*,u16,void*,u8);u8 fightTrainerAiWazaDoWazaHitFunc(void*,void*,u16,void*);u8 _fightTrainerAiWazaDoWazaHitFuncPre__FP13FIGHT_TRAINERP15FightOutPokemonUsP15FightOutPokemon(void*,void*,u16,void*);s32 fightTrainerAiWazaDoWazaValueFunc(void*,void*,u16,void*);s32 fightTrainerAiWazaSelectDefensePokemon();
}
#endif
