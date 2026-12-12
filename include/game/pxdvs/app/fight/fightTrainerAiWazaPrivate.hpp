#ifndef FIGHT_TRAINER_AI_WAZA_PRIVATE_HPP
#define FIGHT_TRAINER_AI_WAZA_PRIVATE_HPP
#include <global.h>
struct FIGHT_FLOOR;
struct FIGHT_TRAINER;
struct FightOutPokemon;
struct FightPokemon;
struct FightActionData;
struct FightActionBuff;
typedef s32 (*AiWazaFunc)(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*);
typedef s32 (*AiReserveWazaFunc)(FIGHT_TRAINER*, FightOutPokemon*, u16, FightPokemon*);
extern "C" {
u8 dbgMenuFightGetFightTrainerAiLastValueReviseFlag();
u8 fightAi_FixedActCheck(void*,void*,u16,void*);
FightOutPokemon *fightAi_GetWazaDataIDFromFixActDef(FIGHT_TRAINER*, FightOutPokemon*, u8);
u16 fightAi_GetWazaDataIDFromFixActWaza(void*,void*,u8);
s16 fightAi_ThreatEnemyValue(FIGHT_TRAINER*,FightOutPokemon*,FightOutPokemon*,s16,u16,s8,s8);
void *fightFloorGetFightOutPokemonPtrToFightTrainerPtr(void*,void*);
u16 fightFloorGetFightTrainerFightOutPokemonPtrAry(FIGHT_FLOOR*, void*, FightOutPokemon**, u8, u8);
u16 fightFloorGetValidFightOutPokemonCount(void*,u8,void*,u8);
u32 fightFloor_GetFightTypeEntryPokemonNum(FIGHT_FLOOR*);
u32 fightFloor_GetFightTypeFightoutPokemonNum(FIGHT_FLOOR*);
u32 fightFloor_GetFightTypeTrainerNum(FIGHT_FLOOR*);
u8 fightOutPokemonCheckFightOut(void*);
FightActionBuff *fightOutPokemonCreateFightActionAttackWaza(FightOutPokemon*, u32, u32, u32, FightActionData*, u32, u16, s8, u8);
s16 fightOutPokemonGetFightEntryId(void*);
void *fightOutPokemonGetPokemonPtr(void*);
u8 fightOutPokemon_GetFixAiDef(void*);
u8 fightOutPokemon_GetFixAiWaza(void*);
void fightOutPokemon_SetFixAiWaza(void*,u8);
FightOutPokemon *fightSeqSelectDefensePokemonPtr(FightOutPokemon*, u16, u16, s32(*)(), u8, u8, s8);
s32 fightSideGetHikaeFightPokemonNum(void*,u16,u32,u32);
void *fightTargetGetPtr(u16, void*, u16);
void *fightTargetGetPtrAsNowFightType(u16,void*);
u16 fightTargetGetTragetPtrToRelativeHostSideFightTargetId(void*,u16);
s32 fightTrainerAiAddValue(s32,s32);
s32 fightTrainerAiAddValueByAddsubDataId(s32, FIGHT_TRAINER*, u16);
u8 fightTrainerAiCheckHaveFightOutPokemonWazaDataId(FIGHT_TRAINER*, FightOutPokemon*, u16, s16*, u8);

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
u8 fightTrainerAiGetFightOutPokemonKeyPlayerFlag(FIGHT_TRAINER*, FightOutPokemon*);
u16 fightTrainerAiGetFightOutPokemonNowHp(FIGHT_TRAINER*, FightOutPokemon*);
u8 fightTrainerAiGetFightOutPokemonPartDataId(FIGHT_TRAINER*, FightOutPokemon*);
u16 fightTrainerAiGetFightOutPokemonSoubiItemSoubiDataId(FIGHT_TRAINER*, FightOutPokemon*);
u16 fightTrainerAiGetFightOutPokemonWazaDataId(FIGHT_TRAINER*, FightOutPokemon*, u8);
u16 fightTrainerAiGetFightOutPokemonWazaDataIdAry(FIGHT_TRAINER*, FightOutPokemon*, u16*, s16*, u8);
u16 fightTrainerAiGetFightOutPokemonZokuseiDataIdWazaJoutaiDataId(FIGHT_TRAINER*, FightOutPokemon*, u16, u16);
s32 fightTrainerAiGetValueAryMaxBanme(s32*,u16,u8);
u8 fightTrainerAiGetWazaAvg(FIGHT_TRAINER*, u16);
u16 fightTrainerAiGetWazaIryoku(FIGHT_TRAINER*, u16);
u8 fightTrainerAiGetWazaRangeId(FIGHT_TRAINER*, u16);
u8 fightTrainerAiGetWazaRiskFlag(FIGHT_TRAINER*, u16);
u8 fightTrainerAiGetWazaTypeId(FIGHT_TRAINER*, u16, u8);
u16 fightTrainerAiGetWazaZokuseiDataId(FIGHT_TRAINER*, u16, FightOutPokemon*);

u16 fightTrainerAiIsFightOutPokemonAllAbiCntTakai(FIGHT_TRAINER*, FightOutPokemon*);
u8 fightTrainerAiIsFightOutPokemonJoutaiDataId(FIGHT_TRAINER*, FightOutPokemon*, u16);
u8 fightTrainerAiIsFightOutPokemonJoutaiNormal(FIGHT_TRAINER*, FightOutPokemon*);
u32 fightTrainerAiIsFightOutPokemonNokoriHpHikui(FIGHT_TRAINER*, FightOutPokemon*);
u32 fightTrainerAiIsFightOutPokemonNokoriWazaPpHikui(FIGHT_TRAINER*, FightOutPokemon*, u8);
u8 fightTrainerAiIsFightOutPokemonTokuseiDataId(FIGHT_TRAINER*, FightOutPokemon*, u16);
u8 fightTrainerAiIsWazaAvgTakai(FIGHT_TRAINER*, u16);
u8 fightTrainerAiIsWazaTypeId(FIGHT_TRAINER*, u16, u8);
s32 fightTrainerAiReviseValueByAddsubDataId(s32, u8, FIGHT_TRAINER*, u16);

s32 fightTrainerAiWazaDamageFightPokemonNull(FIGHT_TRAINER*, FightOutPokemon*, u16, FightPokemon*);
s32 fightTrainerAiWazaDamageNull(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*);
s32 fightTrainerAiWazaHitNull(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*);
s32 fightTrainerAiWazaValueNull(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*);
s32 fightTrainerAiWazaValueToriaezutukae(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*);

u16 fightTrainerDB_GetAiDataId(u16);
u8 fightTrainerPokemonPartDB_GetWazaTypeRevise(u16,u8);
u16 fightTrainer_GetFightTrainerDataId(void*);
void pokemonGetMezamerupower(void*,u16*,u16*);
u8 wazaDB_GetBouon(u16);
AiReserveWazaFunc wazaDB_GetFightTrainerAiWazaDamageFightPokemonFuncPtr(u16);
AiWazaFunc wazaDB_GetFightTrainerAiWazaDamageFuncPtr(u16);
AiWazaFunc wazaDB_GetFightTrainerAiWazaHitFuncPtr(u16);
AiWazaFunc wazaDB_GetFightTrainerAiWazaValueFuncPtr(u16);
u8 wazaDB_GetRangeId(u16);
extern FightActionData fight_action_data_waza;
s32 fightTrainerAiWazaDoWazaDamageFightPokemonFunc(FIGHT_TRAINER*, FightOutPokemon*, u16, FightPokemon*, u8);
s32 fightTrainerAiWazaDoWazaDamageFunc(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*, u8);
s32 fightTrainerAiWazaDoWazaHitFunc(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*);
s32 fightTrainerAiWazaDoWazaValueFunc(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*);
s32 fightTrainerAiWazaSelectDefensePokemon();
}
#endif
