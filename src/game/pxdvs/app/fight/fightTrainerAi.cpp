#include <game/pxdvs/app/fight/fightTrainerDB.hpp>
#include <game/pxdvs/app/fight/fightTrainerAiCombo.h>
#include <game/pxdvs/app/fight/fightWazaBiosLayout.hpp>
#include <game/pxdvs/app/fight/fightTrainerAiPrivate.hpp>
#undef NULL
#define NULL 0

#ifdef __cplusplus
extern "C" {
#endif

extern const u16 NemuraseWazaTbl[] = {47, 79, 95, 142, 147, 320};
extern const u16 KonranWazaTbl[] = {48, 109, 186, 298, 207};
extern const u16 joutaiIzyouWazaTbl[] = {
    47, 79, 95, 142, 147, 320,
    77, 139, 92,
    48, 109, 186, 298, 207,
    78, 86, 137,
    261,
};
extern const ComboStatusMove statusUpWazaTbl[] = {
    {96, 1, 1}, {159, 1, 1}, {336, 1, 1}, {106, 2, 1},
    {110, 2, 1}, {74, 4, 1}, {104, 7, 1}, {14, 1, 2},
    {112, 2, 2}, {151, 2, 2}, {334, 2, 2}, {97, 3, 2},
    {294, 4, 2}, {133, 5, 2},
};
extern const ComboStatusMove statusDownWazaTbl[] = {
    {45, 1, 1}, {39, 2, 1}, {43, 2, 1}, {81, 3, 1},
    {28, 6, 1}, {108, 6, 1}, {134, 6, 1}, {148, 6, 1},
    {230, 7, 1}, {204, 1, 2}, {297, 1, 2}, {103, 2, 2},
    {371, 2, 2}, {178, 3, 2}, {184, 3, 2}, {313, 4, 2},
    {319, 5, 2}, {369, 7, 2},
};
extern const u16 statusUpKinomiTbl[] = {15, 16, 17, 18, 19, 20, 21};
extern const u16 DokuWazaTbl[] = {77, 139, 92};
extern const u16 MahiWazaTbl[] = {78, 86, 137};
extern const u16 YakedoWazaTbl[] = {261};
extern const u16 moukakeiTbl[] = {66, 65, 68, 67};

typedef struct FIGHT_TRAINER FIGHT_TRAINER; typedef struct Pokemon Pokemon; typedef struct FightPokemon FightPokemon; typedef struct FightOutPokemon FightOutPokemon; typedef struct FightSide FightSide; typedef struct FightWaza FightWaza;
typedef struct AiAbilitySearch { s32 ability; FightOutPokemon *result; s32 side; FightOutPokemon *relative; FIGHT_TRAINER *trainer; } AiAbilitySearch;
typedef FIGHT_TRAINER FightTrainer;
typedef FightAiAllWazaValid AiWazaCandidate;
typedef struct FightActionBuff FightActionBuff;
typedef struct FightTrainerEnemyPokemon FightTrainerEnemyPokemon;
typedef struct FightTrainerKindData FightTrainerKindData;
typedef struct Hero Hero;
AiWazaCandidate ai_allwaza_valid_tbl[64];
AiWazaWork ai_allwaza_valid_work;
s32 fightTrainerAiAddValue(s32, s32);
s32 fightTrainerAiAddValueByAddsubDataId(s32, FIGHT_TRAINER *, u16);
u8 fightTrainerAiGetFightFloorNowTenkouDataId(FIGHT_TRAINER *, void *, u8);
u8 fightTrainerAiIsWazaTypeId(FIGHT_TRAINER *, u16, u8);
void * fightTargetGetPtrAsNowFightType(u8, FightOutPokemon *);
s32 fightTrainerAiCmpFightOutPokemonSubayasa(FIGHT_TRAINER *, FightOutPokemon *, FightOutPokemon *);
u16 fightOutPokemon_GetFightoutTurnCount(FightOutPokemon *);
s32 fightTrainerAiValueAddsubDB_GetValue(u16);
u16 fightTrainerAiGetWazaIryoku(FIGHT_TRAINER *, u16);
u8 fightTrainerAiGetWazaAddKoukaAvg(FIGHT_TRAINER *, u16);
u8 fightTrainerAiGetWazaPp(FIGHT_TRAINER *, u16);
u8 wazaDB_GetAvg(u16);
s32 fightTrainerAiCheckFightFloorCheckFightActionFightOutPokemonIrekaeSelect(FIGHT_TRAINER *, void *, FightOutPokemon *, FightOutPokemon **);
u16 fightTrainerAiGetFightOutPokemonZokuseiDataIdWazaJoutaiDataId(FIGHT_TRAINER *, FightOutPokemon *, u16, u16);
s32 fightTrainerAiWazaDoWazaDamageFunc(FIGHT_TRAINER *, FightOutPokemon *, u16, FightOutPokemon *, u8);
Pokemon * fightOutPokemonGetPokemonPtr(FightOutPokemon *);
u16 fightTrainerAiGetWazaZokuseiDataId(FIGHT_TRAINER *, u16, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonZokuseiDataIdAry(FIGHT_TRAINER *, FightOutPokemon *, u16 *);
u16 HSD_Rand(void);
u8 fightFloor_GetFightType(void *);
u16 fightFloorGetFightTrainerFightOutPokemonPtrAry(void *, FIGHT_TRAINER *, FightOutPokemon **, u8, u8);
FightActionBuff * fightOutPokemon_GetFightActionBuffPtr(FightOutPokemon *);
u8 fightActionCheckValid(FightActionBuff*);
u8 fightTrainerAiGetFightOutPokemonAbiCntAvd(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiGetFightOutPokemonAbiCntAvg(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiGetFightOutPokemonAbiCntPhyAtk(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiGetFightOutPokemonAbiCntPhyDef(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiGetFightOutPokemonAbiCntSpeAtk(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiGetFightOutPokemonAbiCntSpeDef(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiGetFightOutPokemonAbiCntSubayasa(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiGetFightOutPokemonKeyPlayerFlag(FIGHT_TRAINER *, FightOutPokemon *);
u32 fightTrainerAiGetFightOutPokemonNowHpPercentage(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonUsedItemDataId(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonLastSelectWazaDataId(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonLastUseWazaDataId(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonMaxHp(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonNowHp(FIGHT_TRAINER *, FightOutPokemon *);
u32 fightTrainerAiGetFightOutPokemonPhyAtk(FIGHT_TRAINER *, FightOutPokemon *);
u32 fightTrainerAiGetFightOutPokemonPhyDef(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonPokemonDataId(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonSoubiItemDataId(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonSoubiItemSoubiDataId(FIGHT_TRAINER *, FightOutPokemon *);
u32 fightTrainerAiGetFightOutPokemonSpeAtk(FIGHT_TRAINER *, FightOutPokemon *);
u32 fightTrainerAiGetFightOutPokemonSpeDef(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiIsFightOutPokemonAllAbiCntTakai(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiIsFightOutPokemonJoutaiNormal(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiIsFightOutPokemonJoutaiDataId(FIGHT_TRAINER *, FightOutPokemon *, u16);
u8 fightTrainerAiIsFightOutPokemonTokuseiDataId(FIGHT_TRAINER *, FightOutPokemon *, u16);
u8 fightTrainerAiIsFightOutPokemonZokuseiDataId(FIGHT_TRAINER *, FightOutPokemon *, u16);
u16 fightOutPokemonMaxHpWaruValue(FightOutPokemon *, u8);
u16 fightOutPokemonNowHpWaruValue(FightOutPokemon *, u8);
u16 fightTrainer_GetFightTrainerDataId(FIGHT_TRAINER *);
u8 fightTrainerAiDB_GetWazaAvgValue(u32);
u16 fightFloorGetFightTrainerFightPokemonPtrAry(void *, FIGHT_TRAINER *, FightPokemon **, u8, u8);
u16 fightTrainerAiGetFightPokemonPokemonDataId(FIGHT_TRAINER *, FightPokemon *);
u8 fightTrainerAiIsFightPokemonJoutaiNormal(FIGHT_TRAINER *, FightPokemon *);
u8 fightTrainerAiIsFightPokemonJoutaiDataId(FIGHT_TRAINER *, FightPokemon *, u16);
u8 fightTrainerAiIsFightPokemonTokuseiDataId(FIGHT_TRAINER *, FightPokemon *, u16);
u8 fightTrainerAiIsFightPokemonZokuseiDataId(FIGHT_TRAINER *, FightPokemon *, u16);
u8 fightOutPokemon_GetNamakeFlag(FightOutPokemon *);
u32 fightTargetGetTragetPtrToRelativeHostSideFightTargetId(FightOutPokemon *, u8);
u8 fightAi_GetTokuseiHaveFlag(FIGHT_TRAINER *, FightOutPokemon *, u16);
u8 wazaCheckDarkWaza(u16);
u8 fightTrainerAiIsFightOutPokemonPhyAtkCntTakai(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiIsFightOutPokemonPhyDefCntTakai(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiIsFightOutPokemonSpeAtkCntTakai(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiIsFightOutPokemonSpeDefCntTakai(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiIsFightOutPokemonNimblenessCntTakai(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiIsFightOutPokemonAvoidCntTakai(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonWazaDataIdAry(FIGHT_TRAINER *, FightOutPokemon *, u16 *, s16 *, u8);
void fightFloorSortFightOutPokemonPtrArySub(void *, FightOutPokemon **, u16, u8);
u8 fightOutPokemonCheckFightOut(FightOutPokemon *);
u8 fightSeqIsAllwaysHit(u16);
u8 fightSeqIsTenkouHit(u16);
u8 fightTrainerAiGetFightOutPokemonLevel(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonSketchWazaDataId(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiGetFightOutPokemonWazaNowPp(FIGHT_TRAINER *, FightOutPokemon *, u32);
u8 fightTrainerAiIsFightOutPokemonJoutaiKaragenki(FIGHT_TRAINER *, FightOutPokemon *);
u32 fightTrainerAiIsFightOutPokemonJoutaiKie(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiIsFightOutPokemonNokoriHp(FIGHT_TRAINER *, FightOutPokemon *, s32, f32);
void pokemonGetMezamerupower(Pokemon *, u16 *, u16 *);
u8 fightOutPokemonCheckValid(FightOutPokemon *);
u32 fightTrainerDB_GetAiDataId(u16);
Pokemon * fightPokemon_GetPokemonBuffPtr(FightPokemon *);
u8 pokemonIsJoutaiNormal(Pokemon *);
u8 fightTrainerAiCheckDoFightActionItem(FIGHT_TRAINER *);
u8 fightTrainerAiCheckDoFightActionIrekae(FIGHT_TRAINER *);
s32 fightTrainerAiGetPokemonDataDefense(FIGHT_TRAINER *, u16);
u8 fightTrainerAiIsFightOutPokemonAvoidCntHikui(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiIsFightOutPokemonAllAbiCntHikui(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonAllAbiCnt(FIGHT_TRAINER *, FightOutPokemon *);
FightOutPokemon * fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(FIGHT_TRAINER *, void *, u16, u8, u8, FightOutPokemon *);
u8 fightTrainerAiCheckHaveFightOutPokemonWazaDataId(FIGHT_TRAINER *, FightOutPokemon *, u16, s16 *, u8);
u16 fightTrainerAiGetFightPokemonWazaDataIdAry(FIGHT_TRAINER *, FightPokemon *, u16 *, s16 *, u8);
s32 fightTrainerAiCheckFightOutPokemonCanOutOkWazaBanme(FIGHT_TRAINER *, FightOutPokemon *, u8);
u8 fightTrainerAiGetFightOutPokemonPartDataId(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonBasisSubayasa(FIGHT_TRAINER *, FightOutPokemon *);
u32 fightTrainerAiGetFightOutPokemonBasisSpeDef(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonBasisSpeAtk(FIGHT_TRAINER *, FightOutPokemon *);
u32 fightTrainerAiGetFightOutPokemonBasisPhyDef(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonBasisPhyAtk(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonBasisMaxHp(FIGHT_TRAINER *, FightOutPokemon *);
u32 fightTrainerAiIsFightOutPokemonNokoriHpHikui(FIGHT_TRAINER *, FightOutPokemon *);
u16 fightTrainerAiGetFightOutPokemonZokuseiDataId(FIGHT_TRAINER *, FightOutPokemon *, u8);
u32 fightTrainerAiIsFightOutPokemonNokoriWazaPpHikui(FIGHT_TRAINER *, FightOutPokemon *, u32);
u16 fightTrainerAiGetFightOutPokemonWazaDataId(FIGHT_TRAINER *, FightOutPokemon *, u8);
u32 fightTrainerAiGetFightOutPokemonFriend(FIGHT_TRAINER *, FightOutPokemon *);
u8 fightTrainerAiGetFightPokemonPartDataId(FIGHT_TRAINER *, FightPokemon *);
u8 fightTrainerAiGetFightPokemonKeyPlayerFlag(FIGHT_TRAINER *, FightPokemon *);
u16 fightTrainerAiGetFightPokemonBasisSubayasa(FIGHT_TRAINER *, FightPokemon *);
u32 fightTrainerAiGetFightPokemonBasisSpeDef(FIGHT_TRAINER *, FightPokemon *);
u16 fightTrainerAiGetFightPokemonBasisSpeAtk(FIGHT_TRAINER *, FightPokemon *);
u32 fightTrainerAiGetFightPokemonBasisPhyDef(FIGHT_TRAINER *, FightPokemon *);
u16 fightTrainerAiGetFightPokemonBasisPhyAtk(FIGHT_TRAINER *, FightPokemon *);
u16 fightTrainerAiGetFightPokemonBasisMaxHp(FIGHT_TRAINER *, FightPokemon *);
u32 fightTrainerAiGetFightPokemonSubayasa(FIGHT_TRAINER *, FightPokemon *);
u8 fightTrainerAiIsFightPokemonNokoriHp(FIGHT_TRAINER *, FightPokemon *, s32, f32);
u32 fightTrainerAiIsFightPokemonNokoriHpHikui(FIGHT_TRAINER *, FightPokemon *);
u16 fightTrainerAiGetFightPokemonMaxHp(FIGHT_TRAINER *, FightPokemon *);
u16 fightTrainerAiGetFightPokemonNowHp(FIGHT_TRAINER *, FightPokemon *);
u8 fightTrainerAiGetFightPokemonLevel(FIGHT_TRAINER *, FightPokemon *);
s32 fightTrainerAiGetFightPokemonZokuseiAisyouValue(FIGHT_TRAINER *, FightPokemon *, u16);
u16 fightTrainerAiGetFightPokemonZokuseiDataIdWazaJoutaiDataId(FIGHT_TRAINER *, FightPokemon *, u16, u16);
u16 fightTrainerAiGetFightPokemonZokuseiDataIdAry(FIGHT_TRAINER *, FightPokemon *, u16 *);
u16 fightTrainerAiGetFightPokemonZokuseiDataId(FIGHT_TRAINER *, FightPokemon *, u32);
u32 fightTrainerAiIsFightPokemonNokoriWazaPpHikui(FIGHT_TRAINER *, FightPokemon *, u32);
u8 fightTrainerAiGetFightPokemonWazaMaxPp(FIGHT_TRAINER *, FightPokemon *, u32);
u8 fightTrainerAiGetFightPokemonWazaNowPp(FIGHT_TRAINER *, FightPokemon *, u32);
u16 fightTrainerAiGetFightPokemonWazaDataId(FIGHT_TRAINER *, FightPokemon *, u8);
u16 fightTrainerAiGetFightPokemonSoubiItemSoubiDataId(FIGHT_TRAINER *, FightPokemon *);
u16 fightTrainerAiGetFightPokemonSoubiItemDataId(FIGHT_TRAINER *, FightPokemon *);
u32 fightTrainerAiGetFightPokemonFriend(FIGHT_TRAINER *, FightPokemon *);
u8 fightTrainerAiGetWazaRiskFlag(FIGHT_TRAINER *, u16);
u8 fightTrainerAiGetWazaRangeId(FIGHT_TRAINER *, u16);
u8 fightTrainerAiIsWazaAvgTakai(FIGHT_TRAINER *, u16);
u8 fightTrainerAiGetWazaAvg(FIGHT_TRAINER *, u16);
u8 fightTrainerAiGetWazaTypeId(FIGHT_TRAINER *, u16, u32);
s32 fightTrainerAiGetValueAryMaxBanme(s32 *, u16, u8);
s32 fightTrainerAiReviseValueByAddsubDataId(s32, u8, FIGHT_TRAINER *, u16);
s32 fightTrainerAiReviseValue(s32, u8, s32);
void fightTrainerAiSetAllyPokemon(FIGHT_TRAINER *);
void fightTrainerAiSetEnemyPokemon(FIGHT_TRAINER *);
void fightTrainerAiSelectFightAction(FIGHT_TRAINER *, s32);
static s32 _fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirstSub__FPvUsPv(void *, u16, void *);
static u32 _fightTrainerAiGetFightOutPokemonTokuseiDataId__FP13FIGHT_TRAINERP15FightOutPokemon(FIGHT_TRAINER *, FightOutPokemon *);
static u16 _fightTrainerAiGetFightPokemonTokuseiDataId__FP13FIGHT_TRAINERP12FightPokemon(FIGHT_TRAINER *, FightPokemon *);
u8 fightTrainerAiDB_GetAbicntMaxValue(u32);
u8 fightTrainerAiDB_GetAbicntMinValue(u32);
u8 fightTrainerAiDB_GetAvoidMaxValue(u32);
u8 fightTrainerAiDB_GetAvoidMinValue(u32);
u8 fightTrainerAiDB_GetIrekaeValue(u32);
u8 fightTrainerAiDB_GetItemValue(u32);
u8 fightTrainerAiDB_GetKeyPlayerFlag(u32);
u8 fightTrainerAiDB_GetNimblenessMaxValue(u32);
u8 fightTrainerAiDB_GetNokoriHpValue(u32);
u8 fightTrainerAiDB_GetPartFlag(u32);
u8 fightTrainerAiDB_GetPhyAtkMaxValue(u32);
u8 fightTrainerAiDB_GetPhyDefMaxValue(u32);
u8 fightTrainerAiDB_GetPokemonJoutaiFlag(u32);
u8 fightTrainerAiDB_GetSpeAtkMaxValue(u32);
u8 fightTrainerAiDB_GetSpeDefMaxValue(u32);
u8 fightTrainerAiDB_GetTokuseiCheckFlag(u32);
u8 fightTrainerAiDB_GetWazaNokoriPpValue(u32);
u8 fightTrainerAiDB_GetWazaRiskFlag(u32);
u8 fightTrainerAiDB_GetZokuseiCheckFlag(u32);
u16 pokemonDB_GetBasisMaxHp(u16);
u16 pokemonDB_GetBasisNimbleness(u16);
u16 pokemonDB_GetBasisPhyAtk(u16);
u32 pokemonDB_GetBasisPhyDef(u16);
u16 pokemonDB_GetBasisSpeAtk(u16);
u32 pokemonDB_GetBasisSpeDef(u16);
u16 pokemon_GetFightTrainerPokemonDataId(Pokemon *);
u32 pokemon_GetFriend(Pokemon *);
u16 pokemon_GetHp(Pokemon *);
u16 pokemon_GetMaxHp(Pokemon *);
u32 pokemon_GetNimbleness(Pokemon *);
u32 pokemon_GetPhyAtk(Pokemon *);
u32 pokemon_GetPhyDef(Pokemon *);
u16 pokemon_GetPokemonDataId(Pokemon *);
u32 pokemon_GetSpeAtk(Pokemon *);
u32 pokemon_GetSpeDef(Pokemon *);
Pokemon * fightPokemonGetPokemonPtr(FightPokemon *);
FightPokemon * fightOutPokemon_GetFightPokemonPtr(FightOutPokemon *);
u16 pokemonGetTokuseiDataId(Pokemon *);
u8 pokemonDB_GetTokuseiDataId(u16, u8);
u8 pokemonDB_GetZokuseiDataId(u16, u8);
u8 pokemon_GetPokemonWazaPp(Pokemon *, u8);
u16 pokemon_GetPokemonWazaDataId(Pokemon *, u16);
u8 pokemonWazaGetMaxPP(Pokemon *, u8);
u8 pokemonWazaCheckValid(Pokemon *, u16);
s8 pokemonSearchWazaDataId(Pokemon *, u16);
u8 fightOutPokemon_GetAbicntAverage(FightOutPokemon *);
u8 fightOutPokemon_GetAbicntAvoid(FightOutPokemon *);
u8 fightOutPokemon_GetAbicntNimbleness(FightOutPokemon *);
u8 fightOutPokemon_GetAbicntPhyAtk(FightOutPokemon *);
u8 fightOutPokemon_GetAbicntPhyDef(FightOutPokemon *);
u8 fightOutPokemon_GetAbicntSpeAtk(FightOutPokemon *);
u8 fightOutPokemon_GetAbicntSpeDef(FightOutPokemon *);
u16 fightOutPokemon_GetLastSelectWazaDataId(FightOutPokemon *);
u16 fightOutPokemon_GetLastUseWazaDataId(FightOutPokemon *);
u16 fightOutPokemon_GetMotoWazaDataId(FightOutPokemon *);
u16 fightOutPokemon_GetSketchWazaDataId(FightOutPokemon *);
u16 fightOutPokemon_GetTokuseiDataId(FightOutPokemon *);
u16 fightOutPokemon_GetUsedItemDataId(FightOutPokemon *);
u16 fightOutPokemonGetAllAbiCnt(FightOutPokemon *);
u32 fightOutPokemonGetNowHpPercentage(FightOutPokemon *);
u8 fightOutPokemonIsJoutaiDataId(FightOutPokemon *, u16);
u8 fightPokemonIsJoutaiDataId(FightPokemon *, u16);
u8 fightOutPokemonIsJoutaiKaragenki(FightOutPokemon *);
u16 fightOutPokemonIsJoutaiKie(FightOutPokemon *);
u16 fightOutPokemon_GetZokuseiDataId(FightOutPokemon *, u8);
u16 fightPokemonGetSoubiItemDataId(FightPokemon *);
u16 fightPokemonGetSoubiItemSoubiDataId(FightPokemon *);
s16 fightPokemon_GetEntryId(FightPokemon *);
u8 fightTrainerIsAllyFightTargetPtr(FIGHT_TRAINER *, void *, u16);
s32 fightAbicntDoKakeWaru(s32, s32);
u8 wazaDB_GetPp(u16);
u8 wazaDB_GetRangeId(u16);
u8 wazaDB_GetTypeId(u16, u8);
u8 wazaDB_GetAddFightKoukaAvg(u16);
u8 wazaDB_GetRiskFlag(u16);
u16 wazaDB_GetIryoku(u16);
u8 wazaIsWazaTypeId(u16, u8);
u8 wazaDB_GetZokuseiDataId(u16);
s32 zokuseiGetAisyouValue(u16, u16, u16);
u16 zokuseiGetWazaJoutaiAsDefenseZokuseiAry(u16, u16 *, u16);
u16 zokuseiGetWazaJoutai(u16, u16);
void fightFloorLoopValidFightOutPokemon(void *, s32 (*)(FightOutPokemon *, u16, AiAbilitySearch *), AiAbilitySearch *, u8);
u8 fightFloorGetNowTenkouDataId(void *, u8);
u8 fightOutPokemonCheckCanOutOkWazaBanme(FightOutPokemon *, u32, u8, u8);
u16 fightTrainer_GetEnemyExpectWazaData(FIGHT_TRAINER *, s16, u8);
u16 fightTrainer_GetEnemyStoreTokuseiData(FIGHT_TRAINER *, s16);
u16 fightTrainer_GetEnemyStoreWazaData(FIGHT_TRAINER *, s16, u8);
u8 fightTrainer_GetEnemyStoreWazaNum(FIGHT_TRAINER *, s16);
u8 fightTrainer_GetEnemyTokuseiFlag(FIGHT_TRAINER *, s16);
FightOutPokemon ** fightAi_JudgeMoveFightOutPokemon(FIGHT_TRAINER *, FightOutPokemon **, u16 *);
void fightAi_CreateAllWazaValid(FIGHT_TRAINER *, FightOutPokemon **, u8);
void fightAi_CheckDoFightActionStroke(FIGHT_TRAINER *);
void fightTrainerAiSelectFightActionWaza(FIGHT_TRAINER *, FightOutPokemon *, s32);
void fightTrainerAiSelectFightActionIrekae(FIGHT_TRAINER *, FightOutPokemon *, s32);
void fightTrainerAiSelectFightActionItem(FIGHT_TRAINER *, FightOutPokemon *, s32);
FightOutPokemon * fightTrainerGetNoActionFightOutPokemonPtr(FIGHT_TRAINER *, u16);
FightOutPokemon * fightTrainerGetValidFightOutPokemonPtr(FIGHT_TRAINER *, u16);
u8 fightOutPokemonCheckFightActionWazaSelect(FightOutPokemon *, u8);
u8 fightOutPokemonCheckFightActionSelect(FightOutPokemon *, u8);
void fightOutPokemonInitFightActionBuff(FightOutPokemon *);
void fightAi_FixedAct(FIGHT_TRAINER *, s32);
u8 fightFloorCheckFightActionFightOutPokemonIrekaeSelect(void *, FightOutPokemon *, u8);
u8 fightFloor_GetFightKindUseItemFlag(void *);
void * fightTypeDataBiosGetPtr(s32);
u8 fightTypeDataBiosGetFightoutPokemonNum(void *);
FIGHT_TRAINER * fightFloorGetFightOutPokemonPtrToFightTrainerPtr(void *, FightOutPokemon *);
void fightTrainer_SetEnemyBadwazaHaveFlag(FIGHT_TRAINER *, s16, u8);
void fightTrainer_SetEnemyDefense1banhikuiFlag(FIGHT_TRAINER *, s16, u8);
void fightTrainer_SetEnemyExpectWazaData(FIGHT_TRAINER *, s16, u8, u16);
void fightTrainer_SetEnemyExpectWazaNum(FIGHT_TRAINER *, s16, u8);
void fightTrainer_SetEnemyLv1banhikuiFlag(FIGHT_TRAINER *, s16, u8);
void fightTrainer_SetEnemyNowhp1banhikuiFlag(FIGHT_TRAINER *, s16, u8);
void fightTrainer_SetEnemyParam1bantakaiFlag(FIGHT_TRAINER *, s16, u8);
void fightTrainer_SetEnemyStoreTokuseiData(FIGHT_TRAINER *, s16, u16);
void fightTrainer_SetEnemyStoreWazaData(FIGHT_TRAINER *, s16, u8, u16);
void fightTrainer_SetEnemyStoreWazaNum(FIGHT_TRAINER *, s16, u8);
void fightTrainer_SetEnemyTokuseiFlag(FIGHT_TRAINER *, s16, u8);
u32 fightAi_GetEnemyWazaAndFlag(FIGHT_TRAINER *, FightPokemon *, u16 *, u8);
u8 fightAi_GetWazaHaveFlag(FIGHT_TRAINER *, FightPokemon *, u16);
void fightAi_AddStoreTokusei(FightOutPokemon *, FIGHT_TRAINER *);
void fightAi_AddStoreWaza(FightOutPokemon *, FIGHT_TRAINER *, u16);
void fightAi_DereteExpectWaza(FightOutPokemon *, FIGHT_TRAINER *, u16);
u8 fightAi_DamageKizetsuFlag(FightOutPokemon **, s32);
u8 fightAi_PokemonTokuseiMoukaFlag(FightOutPokemon *);
u16 fightAi_GetWazaZokuseiData_ThinkWeatherBall(u16, u16);
u8 fightAi_LateDefPokeThanAllyPoke(FightOutPokemon **, FightOutPokemon *);
s32 fightAi_CanMoveAppointWaza(FIGHT_TRAINER *, FightOutPokemon *, u16);
u8 fightAi_WazaSuccessProbability(FIGHT_TRAINER *, FightOutPokemon *, FightOutPokemon **, u16);
u8 fightFloorCheckHuuinWazaFightOutPokemon(void *, FightOutPokemon *, u16);
u32 fightOutPokemonGetBuffJoutaiDataId(FightOutPokemon *, u16);
u8 fightOutPokemonIsNokoriHpFollowing(FightOutPokemon *, u16);
u8 _fightAi_CheckDoFightActionStrokeCheckIgnoreWaza__FUs(u16);
u8 fightAi_CreateAllWazaValid_GetDefense(u16, u8);
FIGHT_TRAINER * fightFloorGetFightPokemonPtrToFightTrainerPtr(void *, FightPokemon *);
u8 fightFloorCmpfightOutPokemonNimbleness(void *, FightOutPokemon *, FightOutPokemon *, u8);
s32 fightTrainerAiWazaDoWazaDamageFightPokemonFunc(FIGHT_TRAINER *, FightOutPokemon *, u16, FightPokemon *, u8);
void fightPokemon_SetAiDamage(FightPokemon *, u16, u8, s32);
s16 fightOutPokemonGetFightEntryId(FightOutPokemon *);
void fightTrainerInitEnemyPokemonFightOutStatus(FIGHT_TRAINER *, u8);
void fightAi_InitAllWazaValidSub(AiWazaCandidate *);
void fightAi_InitAllWazaValid(void);
void fightAi_CreateAction_FromAllWazaValid(FIGHT_TRAINER *, AiWazaCandidate *);
s32 fightAi_CreateFightActionAttckIrekae(FightOutPokemon *, s32);
s32 fightAi_CreateFightActionAttckWaza(FightOutPokemon *, FightOutPokemon *, u32, s16);
void fightOutPokemonCreateFightAction(FightOutPokemon *, u32, u32, void *, void *, s16);
void fightOutPokemonCreateFightActionAttackWaza(FightOutPokemon *, u32, u32, void *, void *, u16, u32, s8, u32);
FightOutPokemon * fightSeqSelectDefensePokemonPtr(FightOutPokemon *, u16, u8, void *, u8, u8, s16);
s32 fightAi_HitCheckWazaAboutJoutaiAndType(FIGHT_TRAINER *, FightOutPokemon *, FightOutPokemon *, u16);
FightOutPokemon * fightAi_SelectDefPoke(FIGHT_TRAINER *, FightOutPokemon *, FightOutPokemon **, u16, u16, s8);
s16 fightAi_ThreatEnemyValue(FIGHT_TRAINER *, FightOutPokemon *, FightOutPokemon *, s16, u16, s8, s8);
s32 fightAi_GetWazaCombValue(FightOutPokemon **, u16 *, u8 *);
void fightTrainerAiWazaSelectDefensePokemon();
extern u8 fight_action_data_turn[64];
extern u8 fight_action_data_waza[16];
extern u16 expect_waza_data[150][9];
u32 fightFloorGetStatus(void *, void *, u32, u32);
u16 fightOutPokemonMaxHpWaruValue(FightOutPokemon *, u8);
u16 fightOutPokemonNowHpWaruValue(FightOutPokemon *, u8);
FIGHT_TRAINER *fightFloorGetFightPokemonPtrToFightTrainerPtr(void *, FightPokemon *);
u16 fightOutPokemonGetTokuseiDataId(FightOutPokemon *);
u16 fightOutPokemonGetZokuseiDataId(FightOutPokemon *, u8);
extern u16 expect_tokusei_data_0[8];
extern u16 expect_tokusei_data_2[68];
u8 figthPokemonGetLevel(FightPokemon *);
u16 figthPokemonGetPokemonDataId(FightPokemon *);

u8 fightTrainerAiCheckDoFightActionItem(FIGHT_TRAINER *arg0) {
    u8 temp_r31;

    temp_r31 = fightTrainerAiDB_GetItemValue(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0)));
    return (HSD_Rand() % 100) < (s32) temp_r31;
}

u8 fightTrainerAiCheckDoFightActionIrekae(FIGHT_TRAINER *arg0) {
    u8 temp_r31;

    temp_r31 = fightTrainerAiDB_GetIrekaeValue(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0)));
    return (HSD_Rand() % 100) < (s32) temp_r31;
}

s32 fightTrainerAiGetPokemonDataDefense(FIGHT_TRAINER *arg0, u16 arg1) {
    u32 temp_r31;

    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r31 = pokemonDB_GetBasisPhyDef(arg1);
    return temp_r31 + pokemonDB_GetBasisSpeDef(arg1);
}

u8 fightTrainerAiIsFightOutPokemonAvoidCntHikui(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    u32 temp_r31;
    u8 temp_r30;
    u8 r;

    temp_r31 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r30 = (u8) (fightOutPokemon_GetAbicntAvoid(arg1));
    r = ((s32) temp_r30 <= (s32) fightTrainerAiDB_GetAvoidMinValue(temp_r31));
    return r;
}

u8 fightTrainerAiIsFightOutPokemonAvoidCntTakai(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    u32 temp_r31;
    u8 temp_r30;
    u8 r;

    temp_r31 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r30 = (u8) (fightOutPokemon_GetAbicntAvoid(arg1));
    r = ((s32) fightTrainerAiDB_GetAvoidMaxValue(temp_r31) <= (s32) temp_r30);
    return r;
}

u8 fightTrainerAiIsFightOutPokemonNimblenessCntTakai(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    u32 temp_r31;
    u8 temp_r30;
    u8 r;

    temp_r31 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r30 = (u8) (fightOutPokemon_GetAbicntNimbleness(arg1));
    r = ((s32) fightTrainerAiDB_GetNimblenessMaxValue(temp_r31) <= (s32) temp_r30);
    return r;
}

u8 fightTrainerAiIsFightOutPokemonSpeDefCntTakai(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    u32 temp_r31;
    u8 temp_r30;
    u8 r;

    temp_r31 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r30 = (u8) (fightOutPokemon_GetAbicntSpeDef(arg1));
    r = ((s32) fightTrainerAiDB_GetSpeDefMaxValue(temp_r31) <= (s32) temp_r30);
    return r;
}

u8 fightTrainerAiIsFightOutPokemonSpeAtkCntTakai(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    u32 temp_r31;
    u8 temp_r30;
    u8 r;

    temp_r31 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r30 = (u8) (fightOutPokemon_GetAbicntSpeAtk(arg1));
    r = ((s32) fightTrainerAiDB_GetSpeAtkMaxValue(temp_r31) <= (s32) temp_r30);
    return r;
}

u8 fightTrainerAiIsFightOutPokemonPhyDefCntTakai(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    u32 temp_r31;
    u8 temp_r30;
    u8 r;

    temp_r31 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r30 = (u8) (fightOutPokemon_GetAbicntPhyDef(arg1));
    r = ((s32) fightTrainerAiDB_GetPhyDefMaxValue(temp_r31) <= (s32) temp_r30);
    return r;
}

u8 fightTrainerAiIsFightOutPokemonPhyAtkCntTakai(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    u32 temp_r31;
    u8 temp_r30;
    u8 r;

    temp_r31 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r30 = (u8) (fightOutPokemon_GetAbicntPhyAtk(arg1));
    r = (s32) fightTrainerAiDB_GetPhyAtkMaxValue(temp_r31) <= (s32) temp_r30;
    return r;
}

u16 fightTrainerAiIsFightOutPokemonAllAbiCntHikui(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    u16 temp_r31;
    u32 temp_r30;

    temp_r30 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r31 = fightTrainerAiGetFightOutPokemonAllAbiCnt(arg0, arg1);
    return (u16) (u8) ((s32) temp_r31 <= (s32) fightTrainerAiDB_GetAbicntMinValue(temp_r30));
}

u16 fightTrainerAiIsFightOutPokemonAllAbiCntTakai(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    u16 temp_r31;
    u32 temp_r30;

    temp_r30 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r31 = fightTrainerAiGetFightOutPokemonAllAbiCnt(arg0, arg1);
    return (u16) (u8) ((s32) fightTrainerAiDB_GetAbicntMaxValue(temp_r30) <= (s32) temp_r31);
}

u16 fightTrainerAiGetFightOutPokemonAllAbiCnt(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return fightOutPokemonGetAllAbiCnt(arg1);
}

u8 fightTrainerAiGetFightOutPokemonAbiCntAvd(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    u8 var_r31;

    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    var_r31 = fightOutPokemon_GetAbicntAvoid(arg1);
    if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x19U) == 1) && (var_r31 > 6U)) {
        var_r31 = 6;
    }
    return var_r31;
}

u8 fightTrainerAiGetFightOutPokemonAbiCntAvg(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return fightOutPokemon_GetAbicntAverage(arg1);
}

u8 fightTrainerAiGetFightOutPokemonAbiCntSubayasa(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return fightOutPokemon_GetAbicntNimbleness(arg1);
}

u8 fightTrainerAiGetFightOutPokemonAbiCntSpeDef(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return fightOutPokemon_GetAbicntSpeDef(arg1);
}

u8 fightTrainerAiGetFightOutPokemonAbiCntSpeAtk(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return fightOutPokemon_GetAbicntSpeAtk(arg1);
}

u8 fightTrainerAiGetFightOutPokemonAbiCntPhyDef(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return fightOutPokemon_GetAbicntPhyDef(arg1);
}

u8 fightTrainerAiGetFightOutPokemonAbiCntPhyAtk(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return fightOutPokemon_GetAbicntPhyAtk(arg1);
}

u8 fightTrainerAiGetFightFloorNowTenkouDataId(FIGHT_TRAINER *arg0, void *arg1, u8 arg2) {
    u8 temp_r31;

    temp_r31 = fightFloorGetNowTenkouDataId(arg1, 0U);
    if (arg2 == 1) {
        if (fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(arg0, arg1, 0xDU, 0U, 0U, NULL) != NULL) {
            return 0U;
        }
        if (fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(arg0, arg1, 0x4DU, 0U, 0U, NULL) != NULL) {
            return 0U;
        }
        goto block_5;
    }
block_5:
    return temp_r31;
}

s32 fightTrainerAiCheckFightFloorCheckFightActionFightOutPokemonIrekaeSelect(FIGHT_TRAINER *arg0, void *arg1, FightOutPokemon *arg2, FightOutPokemon **arg3) {
    FightOutPokemon *temp_r31;
    FightOutPokemon *temp_r30;
    FightOutPokemon *temp_r29;
    u8 var_r28;
    u8 var_r27;

    var_r28 = 0;
    var_r27 = 0;
    if (fightOutPokemonCheckValid(arg2) == 0) {
        return 0;
    }
    temp_r29 = fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(arg0, arg1, 0x17U, 0U, 2U, arg2);
    temp_r30 = fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(arg0, arg1, 0x47U, 0U, 2U, arg2);
    temp_r31 = fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(arg0, arg1, 0x2AU, 0U, 0U, arg2);
    if ((fightTrainerAiIsFightOutPokemonZokuseiDataId(arg0, arg2, 2U) == 1) || (fightTrainerAiIsFightOutPokemonTokuseiDataId(arg0, arg2, 0x1AU) == 1)) {
        var_r28 = 1;
    }
    if (fightTrainerAiIsFightOutPokemonZokuseiDataId(arg0, arg2, 8U) == 1) {
        var_r27 = 1;
    }
    if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg2, 0x16U) == 1) || (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg2, 0xEU) == 1) || (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg2, 0x25U) == 1)) {
        return 1;
    }
    if (temp_r29 != NULL) {
        if (arg3 != NULL) {
            *arg3 = temp_r29;
        }
        return 2;
    }
    if ((temp_r30 != NULL) && (var_r28 == 0)) {
        if (arg3 != NULL) {
            *arg3 = temp_r30;
        }
        return 2;
    }
    if ((temp_r31 != NULL) && (var_r27 == 1)) {
        if (arg3 != NULL) {
            *arg3 = temp_r31;
        }
        return 2;
    }
    return 0;
}

FightOutPokemon *fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirst(FIGHT_TRAINER *arg0, void *arg1, u16 arg2, u8 arg3, u8 arg4, FightOutPokemon *arg5) {
    AiAbilitySearch search;
    search.trainer = arg0;
    search.ability = arg2;
    search.result = 0;
    search.side = arg4;
    search.relative = arg5;
    fightFloorLoopValidFightOutPokemon(arg1, (s32 (*)(FightOutPokemon *, u16, AiAbilitySearch *))_fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirstSub__FPvUsPv, &search, arg3);
    return search.result;
}

static s32 _fightTrainerAiGetFightFloorFightOutPokemonPtrAryPokemonTokuseiDataIdFirstSub__FPvUsPv(void *p0, u16 arg1, void *p2) {
    FightOutPokemon *arg0 = (FightOutPokemon *)p0;
    AiAbilitySearch *arg2 = (AiAbilitySearch *)p2;
    void *temp_r3;
    s32 temp_r0;
    s32 temp_r0_2;
    FightOutPokemon *temp_r30;
    FIGHT_TRAINER *temp_r29;
    void *var_r28;

    temp_r30 = arg2->relative;
    temp_r29 = arg2->trainer;
    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 1;
    }
    if (temp_r30 == NULL) {
        var_r28 = NULL;
    } else {
        temp_r0 = arg2->side;
        if (temp_r0 == 1) {
            var_r28 = fightTargetGetPtrAsNowFightType(2U, temp_r30);
        } else if (temp_r0 == 2) {
            var_r28 = fightTargetGetPtrAsNowFightType(3U, temp_r30);
        } else {
            var_r28 = NULL;
        }
    }
    temp_r3 = fightTargetGetPtrAsNowFightType(2U, arg0);
    temp_r0_2 = arg2->side;
    if (((temp_r0_2 == 1) || (temp_r0_2 == 2)) && (var_r28 == NULL)) {
        return 1;
    }
    if (temp_r0_2 == 0) {
        if ((temp_r30 != NULL) && (temp_r30 == arg0)) {
            return 1;
        }
    } else if ((temp_r0_2 == 1) || (temp_r0_2 == 2)) {
        if (var_r28 != temp_r3) {
            return 1;
        }
    } else {
        return 1;
    }
    if (fightTrainerAiIsFightOutPokemonTokuseiDataId(temp_r29, arg0, (u16) arg2->ability) == 1) {
        arg2->result = arg0;
        return 0;
    }
    return 1;
}

u16 fightTrainerAiGetFightOutPokemonSketchWazaDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return fightOutPokemon_GetSketchWazaDataId(arg1);
}

u16 fightTrainerAiGetFightOutPokemonLastSelectWazaDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return fightOutPokemon_GetLastSelectWazaDataId(arg1);
}

u16 fightTrainerAiGetFightOutPokemonLastUseWazaDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return fightOutPokemon_GetLastUseWazaDataId(arg1);
}

u8 fightTrainerAiCheckHaveFightOutPokemonWazaDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u16 arg2, s16 *arg3, u8 arg4) {
    u16 sp18[8];
    s16 sp8[8];
    u16 var_r7;
    u16 temp_r0;

    temp_r0 = fightTrainerAiGetFightOutPokemonWazaDataIdAry(arg0, arg1, sp18, sp8, arg4);
    for (var_r7 = 0; var_r7 < temp_r0; var_r7++) {
        if (arg2 == sp18[var_r7]) {
            if (arg3 != NULL) {
                *arg3 = sp8[var_r7];
            }
            return 1U;
        }
    }
    return 0U;
}

u16 fightTrainerAiGetFightOutPokemonWazaDataIdAry(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u16 *arg2, s16 *arg3, u8 arg4) {
    u16 var_r5;
    u16 temp_r3;
    u16 var_r31;
    s16 temp_r30;
    u16 temp_r3_2;
    u16 var_r24;
    u16 var_r23;
    s32 temp_r23;

    temp_r23 = fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r30 = fightPokemon_GetEntryId(fightOutPokemon_GetFightPokemonPtr(arg1));
    if (arg1 == NULL) {
        return 0U;
    }
    if (fightTrainerIsAllyFightTargetPtr(arg0, arg1, temp_r23) == 0) {
        var_r31 = 0;
        var_r5 = 0;
loop_9:
        while (var_r5 < 8U) {
            if (arg2 != NULL) {
                *((u16 *)((u8 *)arg2 + ((var_r5 * 2) & 0x1FFFE))) = 0;
            }
            if (arg3 != NULL) {
                *((s16 *)((u8 *)arg3 + ((var_r5 * 2) & 0x1FFFE))) = -1;
            }
            var_r5 += 1;
        }
        var_r23 = 0;
loop_22:
        while (var_r23 < 4U) {
            temp_r3 = fightTrainer_GetEnemyStoreWazaData(arg0, temp_r30, var_r23);
            if ((temp_r3 != 0) && (temp_r3 != 0x176) && (temp_r3 != 0x163) && ((arg4 != 1) || ((u8)fightTrainerAiCheckFightOutPokemonCanOutOkWazaBanme(arg0, arg1, var_r23) != 0))) {
                if (arg2 != NULL) {
                    *((u16 *)((u8 *)arg2 + ((var_r31 * 2) & 0x1FFFE))) = temp_r3;
                }
                if (arg3 != NULL) {
                    *((s16 *)((u8 *)arg3 + ((var_r31 * 2) & 0x1FFFE))) = var_r23;
                }
                var_r31 += 1;
            }
            var_r23 += 1;
        }
    } else {
        var_r5 = 0;
        var_r31 = 0;
        u16 zero=var_r5;
loop_30:
        while (var_r5 < 4U) {
            if (arg2 != NULL) {
                *((u16 *)((u8 *)arg2 + ((var_r5 * 2) & 0x1FFFE))) = zero;
            }
            if (arg3 != NULL) {
                *((s16 *)((u8 *)arg3 + ((var_r5 * 2) & 0x1FFFE))) = -1;
            }
            var_r5 += 1;
        }
        var_r24 = 0;
loop_43:
        while (var_r24 < 4U) {
            temp_r3_2 = fightTrainerAiGetFightOutPokemonWazaDataId(arg0, arg1, var_r24);
            if ((temp_r3_2 != 0) && (temp_r3_2 != 0x176) && (temp_r3_2 != 0x163) && ((arg4 != 1) || ((u8)fightTrainerAiCheckFightOutPokemonCanOutOkWazaBanme(arg0, arg1, var_r24) != 0))) {
                if (arg2 != NULL) {
                    *((u16 *)((u8 *)arg2 + ((var_r31 * 2) & 0x1FFFE))) = temp_r3_2;
                }
                if (arg3 != NULL) {
                    *((s16 *)((u8 *)arg3 + ((var_r31 * 2) & 0x1FFFE))) = var_r24;
                }
                var_r31 += 1;
            }
            var_r24 += 1;
        }
    }
    return var_r31;
}

u16 fightTrainerAiGetFightPokemonWazaDataIdAry(FIGHT_TRAINER *arg0, FightPokemon *arg1, u16 *arg2, s16 *arg3, u8 arg4) {
    u16 var_r5;
    u16 temp_r3;
    u16 var_r31;
    s16 temp_r30;
    u16 temp_r3_2;
    u16 var_r24;
    u16 var_r23;
    s32 temp_r23;

    temp_r23 = fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r30 = fightPokemon_GetEntryId(arg1);
    if (arg1 == NULL) {
        return 0U;
    }
    if (fightTrainerIsAllyFightTargetPtr(arg0, arg1, temp_r23) == 0) {
        var_r31 = 0;
        var_r5 = 0;
loop_9:
        while (var_r5 < 8U) {
            if (arg2 != NULL) {
                *((u16 *)((u8 *)arg2 + ((var_r5 * 2) & 0x1FFFE))) = 0;
            }
            if (arg3 != NULL) {
                *((s16 *)((u8 *)arg3 + ((var_r5 * 2) & 0x1FFFE))) = -1;
            }
            var_r5 += 1;
        }
        var_r23 = 0;
loop_22:
        while (var_r23 < 8U) {
            temp_r3 = fightTrainer_GetEnemyExpectWazaData(arg0, temp_r30, var_r23);
            if ((temp_r3 != 0) && (temp_r3 != 0x176) && (temp_r3 != 0x163) && ((arg4 != 1) || (((u8 (*)(FIGHT_TRAINER *, FightPokemon *, u8))fightTrainerAiGetFightPokemonWazaNowPp)(arg0, arg1, var_r23) != 0))) {
                if (arg2 != NULL) {
                    *((u16 *)((u8 *)arg2 + ((var_r31 * 2) & 0x1FFFE))) = temp_r3;
                }
                if (arg3 != NULL) {
                    *((s16 *)((u8 *)arg3 + ((var_r31 * 2) & 0x1FFFE))) = var_r23;
                }
                var_r31 += 1;
            }
            var_r23 += 1;
        }
    } else {
        var_r5 = 0;
        var_r31 = 0;
loop_30:
        while (var_r5 < 4U) {
            if (arg2 != NULL) {
                *((u16 *)((u8 *)arg2 + ((var_r5 * 2) & 0x1FFFE))) = 0;
            }
            if (arg3 != NULL) {
                *((s16 *)((u8 *)arg3 + ((var_r5 * 2) & 0x1FFFE))) = -1;
            }
            var_r5 += 1;
        }
        var_r24 = 0;
loop_43:
        while (var_r24 < 4U) {
            temp_r3_2 = fightTrainerAiGetFightPokemonWazaDataId(arg0, arg1, var_r24);
            if ((temp_r3_2 != 0) && (temp_r3_2 != 0x176) && (temp_r3_2 != 0x163) && ((arg4 != 1) || (((u8 (*)(FIGHT_TRAINER *, FightPokemon *, u8))fightTrainerAiGetFightPokemonWazaNowPp)(arg0, arg1, var_r24) != 0))) {
                if (arg2 != NULL) {
                    *((u16 *)((u8 *)arg2 + ((var_r31 * 2) & 0x1FFFE))) = temp_r3_2;
                }
                if (arg3 != NULL) {
                    *((s16 *)((u8 *)arg3 + ((var_r31 * 2) & 0x1FFFE))) = var_r24;
                }
                var_r31 += 1;
            }
            var_r24 += 1;
        }
    }
    return var_r31;
}

s32 fightTrainerAiCheckFightOutPokemonCanOutOkWazaBanme(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u8 arg2) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    u32 r = fightOutPokemonCheckCanOutOkWazaBanme(arg1, arg2, 0U, 0U) == 0 ? 1 : 0;
    return r;
}

u16 fightTrainerAiGetFightOutPokemonUsedItemDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return fightOutPokemon_GetUsedItemDataId(arg1);
}

u8 fightTrainerAiIsFightOutPokemonJoutaiDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u16 arg2) {
    if (fightTrainerAiDB_GetPokemonJoutaiFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0))) == 1) {
        return fightOutPokemonIsJoutaiDataId(arg1, arg2);
    }
    return 0U;
}

u8 fightTrainerAiGetFightOutPokemonPartDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonPartDataId(arg0, temp_r4);
}

s32 fightTrainerAiCmpFightOutPokemonSubayasa(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, FightOutPokemon *arg2) {
    u16 s1;
    u16 s2;
    u8 a1;
    u8 a2;

    s1 = ((u16 (*)(Pokemon *)) pokemon_GetNimbleness)(fightOutPokemonGetPokemonPtr(arg1));
    s2 = ((u16 (*)(Pokemon *)) pokemon_GetNimbleness)(fightOutPokemonGetPokemonPtr(arg2));
    a1 = fightOutPokemon_GetAbicntNimbleness(arg1);
    a2 = fightOutPokemon_GetAbicntNimbleness(arg2);
    s1 = fightAbicntDoKakeWaru(a1, s1);
    s2 = fightAbicntDoKakeWaru(a2, s2);
    return s1 - s2;
}

u16 fightTrainerAiGetFightOutPokemonBasisSubayasa(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonBasisSubayasa(arg0, temp_r4);
}

u32 fightTrainerAiGetFightOutPokemonBasisSpeDef(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonBasisSpeDef(arg0, temp_r4);
}

u16 fightTrainerAiGetFightOutPokemonBasisSpeAtk(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonBasisSpeAtk(arg0, temp_r4);
}

u32 fightTrainerAiGetFightOutPokemonBasisPhyDef(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonBasisPhyDef(arg0, temp_r4);
}

u16 fightTrainerAiGetFightOutPokemonBasisPhyAtk(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonBasisPhyAtk(arg0, temp_r4);
}

u16 fightTrainerAiGetFightOutPokemonBasisMaxHp(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonBasisMaxHp(arg0, temp_r4);
}

u8 fightTrainerAiIsFightOutPokemonJoutaiKaragenki(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    if (fightTrainerAiDB_GetPokemonJoutaiFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0))) == 1) {
        return fightOutPokemonIsJoutaiKaragenki(arg1);
    }
    return 0U;
}

u32 fightTrainerAiIsFightOutPokemonJoutaiKie(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    if (fightTrainerAiDB_GetPokemonJoutaiFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0))) == 1) {
        if (fightOutPokemonIsJoutaiKie(arg1) != 0) {
            return 1;
        }
        return 0;
    }
    return 0U;
}

u8 fightTrainerAiIsFightOutPokemonJoutaiNormal(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiIsFightPokemonJoutaiNormal(arg0, temp_r4);
}

u8 fightTrainerAiIsFightOutPokemonNokoriHp(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, s32 arg2, f32 farg0) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiIsFightPokemonNokoriHp(arg0, temp_r4, arg2, farg0);
}

u32 fightTrainerAiIsFightOutPokemonNokoriHpHikui(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiIsFightPokemonNokoriHpHikui(arg0, temp_r4);
}

u16 fightTrainerAiGetFightOutPokemonMaxHp(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonMaxHp(arg0, temp_r4);
}

u16 fightTrainerAiGetFightOutPokemonNowHp(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonNowHp(arg0, temp_r4);
}

u8 fightTrainerAiGetFightOutPokemonLevel(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonLevel(arg0, temp_r4);
}

u16 fightTrainerAiGetFightOutPokemonPokemonDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonPokemonDataId(arg0, temp_r4);
}

u8 fightTrainerAiGetFightOutPokemonKeyPlayerFlag(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonKeyPlayerFlag(arg0, temp_r4);
}

u16 fightTrainerAiGetFightOutPokemonZokuseiDataIdWazaJoutaiDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u16 arg2, u16 arg3) {
    u16 sp8[2];
    u16 var_r5;
    u16 temp_r3;
    u16 temp_r3_2;
    u16 var_r27;

    if (arg2 == 9) {
        return 0x3FU;
    }
    if ((fightTrainerAiIsFightOutPokemonTokuseiDataId(arg0, arg1, 0x1AU) == 1) && (arg2 == 4)) {
        return 0x43U;
    }
    temp_r3 = fightTrainerAiGetFightOutPokemonZokuseiDataIdAry(arg0, arg1, sp8);
    if (temp_r3 == 0) {
        return 0x3FU;
    }
    var_r27 = zokuseiGetWazaJoutaiAsDefenseZokuseiAry(arg2, sp8, temp_r3);
    if (((arg2 == 0) || (arg2 == 1)) && (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x19U) == 1)) {
        var_r5 = 0;
loop_15:
        while (var_r5 < temp_r3) {
            temp_r3_2 = *(u16 *)((u8 *)sp8 + ((var_r5 * 2) & 0x1FFFE));
            if ((temp_r3_2 != 9) && (temp_r3_2 == 7)) {
                var_r27 = 0x3F;
            }
            var_r5 += 1;
        }
    }
    if ((fightTrainerAiIsFightOutPokemonTokuseiDataId(arg0, arg1, 0x19U) == 1) && (var_r27 != 0x41) && ((s16) arg3 > 0)) {
        return 0x43U;
    }
    return var_r27;
}

u16 fightTrainerAiGetFightOutPokemonZokuseiDataIdAry(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u16 *arg2) {
    u16 temp_r3;
    u16 var_r31;
    u8 var_r30;
    s32 temp_r0;

    var_r31 = 0;
    var_r30 = 0;
loop_4:
    while (var_r30 < 2U) {
        temp_r3 = fightTrainerAiGetFightOutPokemonZokuseiDataId(arg0, arg1, var_r30);
        if (temp_r3 != 9) {
            temp_r0 = (var_r31 * 2) & 0x1FFFE;
            var_r31 += 1;
            *(u16 *)((u8 *)arg2 + temp_r0) = temp_r3;
        }
        var_r30 += 1;
    }
    return var_r31;
}

u8 fightTrainerAiIsFightOutPokemonZokuseiDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u16 arg2) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    if ((arg2 == fightTrainerAiGetFightOutPokemonZokuseiDataId(arg0, arg1, 0U)) || (arg2 == fightTrainerAiGetFightOutPokemonZokuseiDataId(arg0, arg1, 1U))) {
        return 1U;
    }
    return 0U;
}

u8 fightTrainerAiIsFightOutPokemonTokuseiDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u16 arg2) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    if (arg2 == 0) {
        return 0U;
    }
    return (u8) (arg2 == (u16)_fightTrainerAiGetFightOutPokemonTokuseiDataId__FP13FIGHT_TRAINERP15FightOutPokemon(arg0, arg1));
}

static u32 _fightTrainerAiGetFightOutPokemonTokuseiDataId__FP13FIGHT_TRAINERP15FightOutPokemon(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    Pokemon *temp_r3_2;
    u8 temp_r29;
    u32 temp_r30;
    u32 var_r28;
    s16 temp_r28;
    u8 temp_r27;
    u8 temp_r26;
    u8 var_r29;
    u32 temp_r3;

    temp_r29 = (u8) (fightFloor_GetFightType(NULL));
    temp_r30 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r28 = fightPokemon_GetEntryId(fightOutPokemon_GetFightPokemonPtr(arg1));
    temp_r3_2 = fightOutPokemonGetPokemonPtr(arg1);
    temp_r27 = (u8) (pokemonDB_GetTokuseiDataId(pokemon_GetPokemonDataId(temp_r3_2), 0U));
    temp_r26 = (u8) (pokemonDB_GetTokuseiDataId(pokemon_GetPokemonDataId(temp_r3_2), 1U));
    if (fightTrainerAiDB_GetTokuseiCheckFlag(temp_r30) == 1) {
        if (fightTrainerIsAllyFightTargetPtr(arg0, arg1, temp_r29) == 0) {
            temp_r3 = ((u32 (*)(FIGHT_TRAINER *, s16))fightTrainer_GetEnemyStoreTokuseiData)(arg0, temp_r28);
            if ((u16)temp_r3 != 0) {
                return temp_r3;
            }
            var_r28 = 0;
            for (temp_r29 = 0; temp_r29 < 0x44U; temp_r29++) {
                if (expect_tokusei_data_2[temp_r29] == pokemon_GetPokemonDataId(temp_r3_2)) {
                    var_r28 = temp_r26;
                    break;
                }
            }
            if ((u16)var_r28 == 0) {
                var_r28 = temp_r27;
            }
            for (temp_r29 = 0; temp_r29 < 8U; temp_r29++) {
                if (expect_tokusei_data_0[temp_r29] == pokemon_GetPokemonDataId(temp_r3_2)) {
                    var_r28 = 0;
                    break;
                }
            }
            return var_r28;
        }
        return ((u32 (*)(FightOutPokemon *))fightOutPokemonGetTokuseiDataId)(arg1);
    }
    return 0U;
}

u16 fightTrainerAiGetFightOutPokemonZokuseiDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u8 arg2) {
    s32 temp_r31;

    temp_r31 = (u8) (fightFloor_GetFightType(NULL));
    if (fightTrainerAiDB_GetZokuseiCheckFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0))) == 1) {
        if (fightTrainerIsAllyFightTargetPtr(arg0, arg1, temp_r31) == 0) {
            return fightOutPokemonGetZokuseiDataId(arg1, arg2);
        }
        return fightOutPokemonGetZokuseiDataId(arg1, arg2);
    }
    return 9U;
}

u32 fightTrainerAiIsFightOutPokemonNokoriWazaPpHikui(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u32 arg2) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiIsFightPokemonNokoriWazaPpHikui(arg0, temp_r4, arg2);
}

u8 fightTrainerAiGetFightOutPokemonWazaNowPp(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u32 arg2) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonWazaNowPp(arg0, temp_r4, arg2);
}

u16 fightTrainerAiGetFightOutPokemonWazaDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u8 arg2) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonWazaDataId(arg0, temp_r4, arg2);
}

u16 fightTrainerAiGetFightOutPokemonSoubiItemSoubiDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonSoubiItemSoubiDataId(arg0, temp_r4);
}

u16 fightTrainerAiGetFightOutPokemonSoubiItemDataId(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonSoubiItemDataId(arg0, temp_r4);
}

u32 fightTrainerAiGetFightOutPokemonFriend(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg1);
    return fightTrainerAiGetFightPokemonFriend(arg0, temp_r4);
}

u8 fightTrainerAiIsFightPokemonJoutaiDataId(FIGHT_TRAINER *arg0, FightPokemon *arg1, u16 arg2) {
    if (fightTrainerAiDB_GetPokemonJoutaiFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0))) == 1) {
        return fightPokemonIsJoutaiDataId(arg1, arg2);
    }
    return 0U;
}

u8 fightTrainerAiGetFightPokemonPartDataId(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    u16 temp_r31;
    u32 temp_r31_2;

    fightFloor_GetFightType(NULL);
    temp_r31_2 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r31 = pokemon_GetFightTrainerPokemonDataId(fightPokemonGetPokemonPtr(arg1));
    if (fightTrainerAiDB_GetPartFlag(temp_r31_2) == 1) {
        return fightTrainerPokemonDB_GetPartDataId(temp_r31);
    }
    return 1U;
}

u8 fightTrainerAiGetFightPokemonKeyPlayerFlag(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    u16 temp_r31;
    u32 temp_r31_2;

    fightFloor_GetFightType(NULL);
    temp_r31_2 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r31 = pokemon_GetFightTrainerPokemonDataId(fightPokemonGetPokemonPtr(arg1));
    if (fightTrainerAiDB_GetKeyPlayerFlag(temp_r31_2) == 1) {
        return fightTrainerPokemonDB_GetKeyPlayerFlag(temp_r31);
    }
    return 0U;
}

u16 fightTrainerAiGetFightPokemonBasisSubayasa(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return pokemonDB_GetBasisNimbleness(pokemon_GetPokemonDataId(fightPokemonGetPokemonPtr(arg1)));
}

u32 fightTrainerAiGetFightPokemonBasisSpeDef(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return pokemonDB_GetBasisSpeDef(pokemon_GetPokemonDataId(fightPokemonGetPokemonPtr(arg1)));
}

u16 fightTrainerAiGetFightPokemonBasisSpeAtk(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return pokemonDB_GetBasisSpeAtk(pokemon_GetPokemonDataId(fightPokemonGetPokemonPtr(arg1)));
}

u32 fightTrainerAiGetFightPokemonBasisPhyDef(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return pokemonDB_GetBasisPhyDef(pokemon_GetPokemonDataId(fightPokemonGetPokemonPtr(arg1)));
}

u16 fightTrainerAiGetFightPokemonBasisPhyAtk(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return pokemonDB_GetBasisPhyAtk(pokemon_GetPokemonDataId(fightPokemonGetPokemonPtr(arg1)));
}

u16 fightTrainerAiGetFightPokemonBasisMaxHp(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return pokemonDB_GetBasisMaxHp(pokemon_GetPokemonDataId(fightPokemonGetPokemonPtr(arg1)));
}

u32 fightTrainerAiGetFightPokemonSubayasa(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return pokemon_GetNimbleness(fightPokemonGetPokemonPtr(arg1));
}

u32 fightTrainerAiGetFightOutPokemonSpeDef(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return pokemon_GetSpeDef(fightOutPokemonGetPokemonPtr(arg1));
}

u32 fightTrainerAiGetFightOutPokemonSpeAtk(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return pokemon_GetSpeAtk(fightOutPokemonGetPokemonPtr(arg1));
}

u32 fightTrainerAiGetFightOutPokemonPhyDef(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return pokemon_GetPhyDef(fightOutPokemonGetPokemonPtr(arg1));
}

u32 fightTrainerAiGetFightOutPokemonPhyAtk(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return pokemon_GetPhyAtk(fightOutPokemonGetPokemonPtr(arg1));
}

u8 fightTrainerAiIsFightPokemonJoutaiNormal(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    if (fightTrainerAiDB_GetPokemonJoutaiFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0))) == 1) {
        return pokemonIsJoutaiNormal(fightPokemonGetPokemonPtr(arg1));
    }
    return 1U;
}

u32 fightTrainerAiGetFightOutPokemonNowHpPercentage(FIGHT_TRAINER *arg0, FightOutPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return fightOutPokemonGetNowHpPercentage(arg1);
}

u8 fightTrainerAiIsFightPokemonNokoriHp(FIGHT_TRAINER *arg0, FightPokemon *arg1, s32 arg2, f32 farg0) {
    u16 temp_r3;
    u16 temp_r31;
    s32 temp_r3_2;
    f32 var_f31;

    var_f31 = farg0;
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r31 = fightTrainerAiGetFightPokemonNowHp(arg0, arg1);
    temp_r3 = fightTrainerAiGetFightPokemonMaxHp(arg0, arg1);
    if (var_f31 == 0.0f) {
        var_f31 = 1.0f;
    }
    temp_r3_2 = (s32) ((f32) temp_r3 * var_f31);
    if ((s8) arg2 == 0) {
        if ((s32) temp_r31 == temp_r3_2) {
            return 1U;
        }
        goto block_11;
    }
    if ((s8) arg2 > 0) {
        if ((s32) temp_r31 >= temp_r3_2) {
            return 1U;
        }
        goto block_11;
    }
    if (((s8) arg2 < 0) && ((s32) temp_r31 <= temp_r3_2)) {
        return 1U;
    }
block_11:
    return 0U;
}

u32 fightTrainerAiIsFightPokemonNokoriHpHikui(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    s32 temp_r31;
    s32 temp_r30;
    u32 temp_r29;

    temp_r29 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r30 = ((u32 (*)(FIGHT_TRAINER *, FightPokemon *)) fightTrainerAiGetFightPokemonNowHp)(arg0, arg1);
    temp_r31 = ((u32 (*)(FIGHT_TRAINER *, FightPokemon *)) fightTrainerAiGetFightPokemonMaxHp)(arg0, arg1);
    u8 limit = fightTrainerAiDB_GetNokoriHpValue(temp_r29);
    s32 percent = (s32) ((u16) temp_r30 * 0x64) / (s32) (u16) temp_r31;
    return (u8) (percent <= (s32) limit);
}

u16 fightTrainerAiGetFightPokemonMaxHp(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return pokemon_GetMaxHp(fightPokemonGetPokemonPtr(arg1));
}

u16 fightTrainerAiGetFightPokemonNowHp(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return pokemon_GetHp(fightPokemonGetPokemonPtr(arg1));
}

u8 fightTrainerAiGetFightPokemonLevel(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return figthPokemonGetLevel(arg1);
}

u16 fightTrainerAiGetFightPokemonPokemonDataId(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return figthPokemonGetPokemonDataId(arg1);
}

s32 fightTrainerAiGetFightPokemonZokuseiAisyouValue(FIGHT_TRAINER *arg0, FightPokemon *arg1, u16 arg2) {
    u16 temp_r3;
    u8 var_r31;
    s32 var_r30;
    u16 var_r29;

    var_r29 = 9;
    var_r30 = 0;
    for (var_r31 = 0; var_r31 < 2U; var_r31++) {
        temp_r3 = ((u16 (*)(FIGHT_TRAINER *, FightPokemon *, u8))fightTrainerAiGetFightPokemonZokuseiDataId)(arg0, arg1, var_r31);
        if (temp_r3 != 9) {
            if (var_r29 != temp_r3) {
                var_r29 = temp_r3;
                var_r30 += zokuseiGetAisyouValue(temp_r3, 0U, arg2);
            } else {
                break;
            }
        }
    }
    return var_r30;
}

u16 fightTrainerAiGetFightPokemonZokuseiDataIdWazaJoutaiDataId(FIGHT_TRAINER *arg0, FightPokemon *arg1, u16 arg2, u16 arg3) {
    u16 sp8[2];
    u16 temp_r3;
    u16 temp_r31;

    if (arg2 == 9) {
        return 0x3FU;
    }
    if ((fightTrainerAiIsFightPokemonTokuseiDataId(arg0, arg1, 0x1AU) == 1) && (arg2 == 4)) {
        return 0x43U;
    }
    temp_r3 = fightTrainerAiGetFightPokemonZokuseiDataIdAry(arg0, arg1, sp8);
    if (temp_r3 == 0) {
        return 0x3FU;
    }
    temp_r31 = zokuseiGetWazaJoutaiAsDefenseZokuseiAry(arg2, sp8, temp_r3);
    if ((fightTrainerAiIsFightPokemonTokuseiDataId(arg0, arg1, 0x19U) == 1) && (temp_r31 != 0x41) && ((s16) arg3 > 0)) {
        return 0x43U;
    }
    return temp_r31;
}

u16 fightTrainerAiGetFightPokemonZokuseiDataIdAry(FIGHT_TRAINER *arg0, FightPokemon *arg1, u16 *arg2) {
    u16 temp_r3;
    u16 var_r31;
    u8 var_r30;
    s32 temp_r0;

    var_r31 = 0;
    var_r30 = 0;
loop_4:
    while (var_r30 < 2U) {
        temp_r3 = ((u16 (*)(FIGHT_TRAINER *, FightPokemon *, u8))fightTrainerAiGetFightPokemonZokuseiDataId)(arg0, arg1, var_r30);
        if (temp_r3 != 9) {
            temp_r0 = (var_r31 * 2) & 0x1FFFE;
            var_r31 += 1;
            *(u16 *)((u8 *)arg2 + temp_r0) = temp_r3;
        }
        var_r30 += 1;
    }
    return var_r31;
}

u8 fightTrainerAiIsFightPokemonZokuseiDataId(FIGHT_TRAINER *arg0, FightPokemon *arg1, u16 arg2) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    if ((arg2 == fightTrainerAiGetFightPokemonZokuseiDataId(arg0, arg1, 0U)) || (arg2 == fightTrainerAiGetFightPokemonZokuseiDataId(arg0, arg1, 1U))) {
        return 1U;
    }
    return 0U;
}

u8 fightTrainerAiIsFightPokemonTokuseiDataId(FIGHT_TRAINER *arg0, FightPokemon *arg1, u16 arg2) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    if (arg2 == 0) {
        return 0U;
    }
    return (u8) (arg2 == _fightTrainerAiGetFightPokemonTokuseiDataId__FP13FIGHT_TRAINERP12FightPokemon(arg0, arg1));
}

static u16 _fightTrainerAiGetFightPokemonTokuseiDataId__FP13FIGHT_TRAINERP12FightPokemon(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    s16 temp_r31;
    u32 temp_r31_2;
    Pokemon *temp_r30;

    fightFloor_GetFightType(NULL);
    temp_r31_2 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r30 = fightPokemonGetPokemonPtr(arg1);
    temp_r31 = fightPokemon_GetEntryId(arg1);
    if (fightTrainerAiDB_GetTokuseiCheckFlag(temp_r31_2) == 1) {
        if (fightFloorGetFightPokemonPtrToFightTrainerPtr(NULL, arg1) != arg0) {
            return fightTrainer_GetEnemyStoreTokuseiData(arg0, temp_r31);
        }
        return pokemonGetTokuseiDataId(temp_r30);
    }
    return 0U;
}

u16 fightTrainerAiGetFightPokemonZokuseiDataId(FIGHT_TRAINER *arg0, FightPokemon *arg1, u32 arg2) {
    s32 temp_r31;
    u16 temp_r30;
    u32 temp_r30_2;

    temp_r31 = (u8) (fightFloor_GetFightType(NULL));
    temp_r30_2 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r30 = pokemon_GetPokemonDataId(fightPokemonGetPokemonPtr(arg1));
    if (fightTrainerAiDB_GetZokuseiCheckFlag(temp_r30_2) == 1) {
        if (fightTrainerIsAllyFightTargetPtr(arg0, arg1, temp_r31) == 0) {
            return (u16) pokemonDB_GetZokuseiDataId(temp_r30, arg2);
        }
        return (u16) pokemonDB_GetZokuseiDataId(temp_r30, arg2);
    }
    return 9U;
}

u32 fightTrainerAiIsFightPokemonNokoriWazaPpHikui(FIGHT_TRAINER *arg0, FightPokemon *arg1, u32 arg2) {
    s32 temp_r31;
    s32 temp_r30;
    u32 temp_r29;

    temp_r29 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r30 = ((u32 (*)(FIGHT_TRAINER *, FightPokemon *, u32)) fightTrainerAiGetFightPokemonWazaNowPp)(arg0, arg1, arg2);
    temp_r31 = ((u32 (*)(FIGHT_TRAINER *, FightPokemon *, u32)) fightTrainerAiGetFightPokemonWazaMaxPp)(arg0, arg1, arg2);
    u8 limit = fightTrainerAiDB_GetWazaNokoriPpValue(temp_r29);
    return (u8) (((s32) ((u8) temp_r30 * 0x64) / (s32) (u8) temp_r31) <= (s32) limit);
}

u8 fightTrainerAiGetFightPokemonWazaMaxPp(FIGHT_TRAINER *arg0, FightPokemon *arg1, u32 arg2) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    fightPokemonGetPokemonPtr(arg1);
    return pokemonWazaGetMaxPP(fightPokemonGetPokemonPtr(arg1), arg2);
}

u8 fightTrainerAiGetFightPokemonWazaNowPp(FIGHT_TRAINER *arg0, FightPokemon *arg1, u32 arg2) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    fightPokemonGetPokemonPtr(arg1);
    return pokemon_GetPokemonWazaPp(fightPokemonGetPokemonPtr(arg1), arg2);
}

u16 fightTrainerAiGetFightPokemonWazaDataId(FIGHT_TRAINER *arg0, FightPokemon *arg1, u8 arg2) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    fightPokemonGetPokemonPtr(arg1);
    return pokemon_GetPokemonWazaDataId(fightPokemonGetPokemonPtr(arg1), arg2);
}

u16 fightTrainerAiGetFightPokemonSoubiItemSoubiDataId(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return fightPokemonGetSoubiItemSoubiDataId(arg1);
}

u16 fightTrainerAiGetFightPokemonSoubiItemDataId(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    fightFloor_GetFightType(NULL);
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return fightPokemonGetSoubiItemDataId(arg1);
}

u32 fightTrainerAiGetFightPokemonFriend(FIGHT_TRAINER *arg0, FightPokemon *arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return pokemon_GetFriend(fightPokemonGetPokemonPtr(arg1));
}

u8 fightTrainerAiGetWazaRiskFlag(FIGHT_TRAINER *arg0, u16 arg1) {
    if (fightTrainerAiDB_GetWazaRiskFlag(fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0))) == 1) {
        return wazaDB_GetRiskFlag(arg1);
    }
    return 0U;
}

u8 fightTrainerAiGetWazaPp(FIGHT_TRAINER *arg0, u16 arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return wazaDB_GetPp(arg1);
}

u8 fightTrainerAiGetWazaRangeId(FIGHT_TRAINER *arg0, u16 arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return wazaDB_GetRangeId(arg1);
}

u8 fightTrainerAiIsWazaAvgTakai(FIGHT_TRAINER *arg0, u16 arg1) {
    u32 temp_r31;
    u32 temp_r30;
    s32 r;

    temp_r30 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r31 = ((u32 (*)(FIGHT_TRAINER *, u16))fightTrainerAiGetWazaAvg)(arg0, arg1);
    u8 limit = fightTrainerAiDB_GetWazaAvgValue(temp_r30);
    r = ((u8)temp_r31 >= limit);
    return r;
}

u8 fightTrainerAiGetWazaAvg(FIGHT_TRAINER *arg0, u16 arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    if (fightSeqIsTenkouHit(arg1) == 1) {
        return 0x64U;
    }
    if (fightSeqIsAllwaysHit(arg1) == 1) {
        return 0x64U;
    }
    return wazaDB_GetAvg(arg1);
}

u8 fightTrainerAiIsWazaTypeId(FIGHT_TRAINER *arg0, u16 arg1, u8 arg2) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return wazaIsWazaTypeId(arg1, arg2);
}

u8 fightTrainerAiGetWazaTypeId(FIGHT_TRAINER *arg0, u16 arg1, u32 arg2) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return wazaDB_GetTypeId(arg1, arg2);
}

u16 fightTrainerAiGetWazaIryoku(FIGHT_TRAINER *arg0, u16 arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return wazaDB_GetIryoku(arg1);
}

u8 fightTrainerAiGetWazaAddKoukaAvg(FIGHT_TRAINER *arg0, u16 arg1) {
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    return wazaDB_GetAddFightKoukaAvg(arg1);
}

u16 fightTrainerAiGetWazaZokuseiDataId(FIGHT_TRAINER *arg0, u16 arg1, FightOutPokemon *arg2) {
    u16 sp8;
    s32 temp_r31;
    u32 temp_r30;

    temp_r30 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    temp_r31 = ((u32 (*)(FIGHT_TRAINER *, void *, u8)) fightTrainerAiGetFightFloorNowTenkouDataId)(arg0, NULL, 1U);
    if (fightTrainerAiDB_GetZokuseiCheckFlag(temp_r30) == 1) {
        if ((arg1 == 0xA5) || (wazaCheckDarkWaza(arg1) == 1) || (arg1 == 0xF8) || (arg1 == 0x161)) {
            return 9U;
        }
        if (arg1 == 0xED) {
            pokemonGetMezamerupower(fightOutPokemonGetPokemonPtr(arg2), NULL, &sp8);
            return sp8;
        } else if (arg1 == 0x137) {
            if ((u8) temp_r31 == 2) {
                sp8 = 0xB;
            } else if ((u8) temp_r31 == 3) {
                sp8 = 5;
            } else if ((u8) temp_r31 == 1) {
                sp8 = 0xA;
            } else if ((u8) temp_r31 == 4) {
                sp8 = 0xF;
            } else if ((u8) temp_r31 == 5) {
                sp8 = 0;
            } else {
                sp8 = 0;
            }
            return sp8;
        } else {
            return (u16) wazaDB_GetZokuseiDataId(arg1);
        }
    } else {
        return 9U;
    }
}

s32 fightTrainerAiGetValueAryMaxBanme(s32 *arg0, u16 arg1, u8 arg2) {
    s32 sp8[16];
    s32 var_r9;
    u16 var_r8;
    u16 var_r7;
    s32 temp_r6;
    u16 var_r31;
    u16 var_r0;

    var_r9 = -0xC8;
    var_r31 = 0;
    for (var_r8 = 0; var_r8 < 0x10U; var_r8++) {
        sp8[var_r8] = -1;
    }
    for (var_r7 = 0; var_r7 < arg1; var_r7++) {
        temp_r6 = arg0[var_r7];
        if (var_r9 < temp_r6) {
            var_r9 = temp_r6;
        }
    }
    for (var_r8 = 0; var_r8 < arg1; var_r8++) {
        if (var_r9 <= arg0[var_r8]) {
            sp8[var_r31] = var_r8;
            var_r31 += 1;
        }
        if (var_r31 >= 0x10U) {
            break;
        }
    }
    if (var_r31 == 0) {
        return -1;
    }
    if (var_r31 == 1) {
        var_r0 = 0;
    } else if (arg2 == 1) {
        var_r0 = HSD_Rand() % var_r31;
    } else {
        var_r0 = 0;
    }
    return sp8[var_r0];
}

s32 fightTrainerAiReviseValueByAddsubDataId(s32 arg0, u8 arg1, FIGHT_TRAINER *arg2, u16 arg3) {
    return fightTrainerAiReviseValue(arg0, arg1, fightTrainerAiValueAddsubDB_GetValue(arg3));
}

s32 fightTrainerAiAddValueByAddsubDataId(s32 arg0, FIGHT_TRAINER *arg1, u16 arg2) {
    return fightTrainerAiAddValue(arg0, fightTrainerAiValueAddsubDB_GetValue(arg2));
}

s32 fightTrainerAiReviseValue(s32 arg0, u8 arg1, s32 arg2) {
    s16 temp_r4;
    s32 temp_r5;

    temp_r4 = (arg1 * 0x64) / 100;
    temp_r5 = (temp_r4 - 0x32) * arg2;
    return fightTrainerAiAddValue(arg0, (s16) (temp_r5 / 50));
}

s32 fightTrainerAiAddValue(s32 arg0, s32 arg1) {
    if (arg1 > 0) {
        if (arg0 + arg1 > 0xC8) {
            arg0 = 0xC8;
        } else {
            arg0 += arg1;
        }
    } else if (arg1 < 0) {
        if (arg0 + arg1 < -0xC8) {
            arg0 = -0xC8;
        } else {
            arg0 += arg1;
        }
    }
    return arg0;
}

u8 fightAi_AppointWazaKoukaFlag(FightOutPokemon *arg0, FightOutPokemon *arg1, u16 arg2) {
    u16 spC[2];
    u16 sp8[2];
    u16 temp_r3;
    u16 temp_r3_0;
    u16 temp_r31;
    s32 temp_r29;
    u8 var_r28;

    if (arg0 == NULL) {
        return 0U;
    }
    if (arg1 == NULL) {
        return 0U;
    }
    for (var_r28 = 0; var_r28 < 2U; var_r28++) {
        temp_r3_0 = fightOutPokemon_GetZokuseiDataId(arg0, var_r28);
        temp_r29 = (var_r28 * 2) & 0x1FE;
        *(u16 *)((u8 *)spC + temp_r29) = temp_r3_0;
        *(u16 *)((u8 *)sp8 + temp_r29) = fightOutPokemon_GetZokuseiDataId(arg1, var_r28);
    }
    if ((sp8[0] == arg2) || (sp8[1] == arg2)) {
        temp_r31 = zokuseiGetWazaJoutai(arg2, spC[0]);
        temp_r3 = zokuseiGetWazaJoutai(arg2, spC[1]);
        if ((temp_r31 == 0x43) || (temp_r3 == 0x43)) {
            return 0x43U;
        }
        switch ((s32) temp_r31) {                   /* switch 1; irregular */
        case 0x42:                                  /* switch 1 */
            switch ((s32) temp_r3) {                /* switch 2; irregular */
            case 0x3F:                              /* switch 2 */
            case 0x42:                              /* switch 2 */
                return 0x42U;
            case 0x41:                              /* switch 2 */
                return 0x3FU;
            }
            break;
        case 0x3F:
            switch ((s32) temp_r3) {
            case 0x42:
                return 0x42U;
            case 0x3F:
                return 0x3FU;
            case 0x41:
                return 0x41U;
            }
            break;
        case 0x41:
            switch ((s32) temp_r3) {
            case 0x42:
                return 0x3FU;
            case 0x41:
            case 0x3F:
                return 0x41U;
            }
            break;
        }
    }
    return 0U;
}

s32 fightAi_HitCheckWazaAboutJoutaiAndType(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, FightOutPokemon *arg2, u16 arg3) {
    FightOutPokemon *sp8[8];
    FightPokemon *temp_r31;
    u16 temp_r30;
    u16 temp_r29;
    u16 temp_r28;
    FightPokemon *temp_r27;
    u32 temp_r27_2;

    if (arg0 == NULL) {
        return 0;
    }
    if (arg1 == NULL) {
        return 0;
    }
    if (arg2 == NULL) {
        return 0;
    }
    if (arg3 == 0) {
        return 0;
    }
    temp_r27 = fightOutPokemon_GetFightPokemonPtr(arg1);
    temp_r31 = fightOutPokemon_GetFightPokemonPtr(arg2);
    fightPokemon_GetPokemonBuffPtr(temp_r27);
    fightPokemon_GetPokemonBuffPtr(temp_r31);
    temp_r30 = fightOutPokemonGetZokuseiDataId(arg2, 0U);
    temp_r29 = fightOutPokemonGetZokuseiDataId(arg2, 1U);
    temp_r28 = fightTrainerAiGetWazaZokuseiDataId(arg0, arg3, arg1);
    temp_r27_2 = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    fightFloorGetFightTrainerFightOutPokemonPtrAry(NULL, arg0, sp8, 1U, 1U);
    if ((fightTrainerAiDB_GetPokemonJoutaiFlag(temp_r27_2) == 1) && (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg2, 0x1DU) == 0) && (arg3 != 0xC3) && (fightAi_LateDefPokeThanAllyPoke(sp8, arg2) != 1)) {
        if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg2, 0x1FU) == 1) && ((arg3 != 0x57) || (arg3 != 0x147) || (arg3 != 0x10) || (arg3 != 0xEF))) {
            return 0;
        }
        if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg2, 0x20U) == 1) {
            if ((arg3 != 0x59) || (arg3 != 0xDE)) {
                return 0;
            }
            if (_fightTrainerAiGetFightPokemonTokuseiDataId__FP13FIGHT_TRAINERP12FightPokemon(arg0, temp_r31) == 0x1A) {
                return 0;
            }
            if ((temp_r30 == 2) || (temp_r29 == 2)) {
                return 0;
            }
            goto block_27;
        }
block_27:
        if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg2, 0x21U) == 1) && ((arg3 != 0xFA) || (arg3 != 0x39))) {
            return 0;
        }
        goto block_31;
    }
block_31:
    if ((fightTrainerAiDB_GetZokuseiCheckFlag(temp_r27_2) == 1) && ((zokuseiGetWazaJoutai(temp_r28, temp_r30) == 0x43) || (zokuseiGetWazaJoutai(temp_r28, temp_r29) == 0x43))) {
        return 0;
    }
    return 1;
}

FightOutPokemon* fightAi_SelectDefPoke(FIGHT_TRAINER* t, FightOutPokemon* self, FightOutPokemon** cand, u16 count, u16 waza, s8 mode) {
    u8 i;
    s16 best;
    s16 value;
    u8 candidates[64];
    u8 num;
    u8 type = ((u32(*)(u32))fightFloor_GetFightType)(0);
    switch (wazaDB_GetRangeId(waza)) {
    case 0:
        best = -0xff;
        for (i = 0; i < count; i++) {
            value = fightAi_ThreatEnemyValue(t, self, cand[i], (u16)mode, 0, -1, -1);
            if (best < value) {
                candidates[0] = i;
                best = value;
                num = 1;
            } else if (best == value && best > -0xff) {
                candidates[num] = i;
                num++;
            }
        }
        return cand[candidates[HSD_Rand() % num]];
    }
    return (FightOutPokemon*)fightSeqSelectDefensePokemonPtr(self, waza, type, 0, 1, 1, -1);
}

void fightAi_InitAllWazaValid(void) {
    u8 var_r30;

    var_r30 = 0;
    ai_allwaza_valid_work.count = 0;
loop_2:
    while (var_r30 < 0x40U) {
        fightAi_InitAllWazaValidSub(&ai_allwaza_valid_tbl[var_r30]);
        var_r30 += 1;
    }
}

s32 fightAi_CreateFightActionAttckIrekae(FightOutPokemon *arg0, s32 arg1) {
    if (arg0 == NULL) {
        return 0;
    }
    if ((s16) arg1 < 0) {
        return 0;
    }
    fightOutPokemonCreateFightAction(arg0, 0U, 9U, NULL, &fight_action_data_turn, arg1);
    return 1;
}

s32 fightAi_CreateFightActionAttckWaza(FightOutPokemon *attacker, FightOutPokemon *defender, u32 move, s16 slot) {
    u32 rawType=((u32 (*)(void*))fightFloor_GetFightType)(NULL);
    if(!attacker)return 0;
    if(!defender)return 0;
    if((u16)move==0)return 0;
    if(slot<0)return 0;
    u8 type=rawType;
    FightOutPokemon* selected=((FightOutPokemon* (*)(FightOutPokemon*,u32,u8,void*,u8,u8,s16))fightSeqSelectDefensePokemonPtr)(attacker,move,type,(void*)&fightTrainerAiWazaSelectDefensePokemon,1,0,-1);
    if(selected)defender=selected;
    if(!defender)return 0;
    u32 target=fightTargetGetTragetPtrToRelativeHostSideFightTargetId(defender,type);
    fightOutPokemonCreateFightActionAttackWaza(attacker,0,0x13,0,fight_action_data_waza,(u16)move,target,(s8)slot,0);
    return 1;
}

void fightTrainerAiSetAllyPokemon(FIGHT_TRAINER *arg0) {
    s32 var_r15;
    FightOutPokemon *temp_r31;
    FightPokemon *temp_r30;
    u16 var_r29;
    u32 temp_r17;
    u16 var_r28;
    u32 temp_r15;
    FightOutPokemon * sp18[8];
    u16 temp_r23;
    u32 temp_r15_2;
    u16 var_r27;
    s32 temp_r26;
    FightPokemon * sp38[24];
    u16 sp8[8];
    u16 temp_r25;

    temp_r17 = ((s32 (*)(void *, FIGHT_TRAINER *, FightOutPokemon **, u8, u8))fightFloorGetFightTrainerFightOutPokemonPtrAry)(NULL, arg0, sp18, 0U, 1U);
    temp_r23 = fightFloorGetFightTrainerFightPokemonPtrAry(NULL, arg0, sp38, 1U, 1U);
    for (var_r29 = 0; var_r29 < temp_r23; var_r29++) {
        temp_r30 = sp38[var_r29];
        if (temp_r30 != NULL) {
            for (var_r28 = 0; var_r28 < (u16)temp_r17; var_r28++) {
                temp_r31 = sp18[var_r28];
                if ((temp_r31 != NULL) && (fightOutPokemonGetFightEntryId(temp_r31) >= 0)) {
                    temp_r15 = ((s32 (*)(FIGHT_TRAINER *, FightOutPokemon *, u16 *, s16 *, u8))fightTrainerAiGetFightOutPokemonWazaDataIdAry)(arg0, temp_r31, sp8, NULL, 0U);
                    temp_r26 = fightOutPokemonMaxHpWaruValue(temp_r31, 1U);
                    for (var_r27 = 0; var_r27 < (u16)temp_r15; var_r27++) {
                        var_r15 = 0;
                        temp_r25 = sp8[var_r27];
                        if ((temp_r25 != 0) && (temp_r25 != 0x176) && (fightTrainerAiGetWazaZokuseiDataId(arg0, temp_r25, temp_r31) != 9)) {
                            if (fightTrainerAiIsWazaTypeId(arg0, temp_r25, 1U) == 1) {
                                var_r15 = fightTrainerAiWazaDoWazaDamageFightPokemonFunc(arg0, temp_r31, temp_r25, temp_r30, 0U);
                            }
                            temp_r15_2 = var_r28 + var_r27;
                            fightPokemon_SetAiDamage(temp_r30, temp_r15_2, 0U, (var_r15 * 0x64) / temp_r26);
                            fightPokemon_SetAiDamage(temp_r30, temp_r15_2, 1U, temp_r25);
                        }
                    }
                }
            }
        }
    }
}

void fightTrainerAiSetEnemyPokemon(FIGHT_TRAINER *arg0) {
    FightOutPokemon *enemyAry[8];
    s32 damageAry[8];
    s32 percentAry[8];
    FightOutPokemon *allyAry[8];
    s32 paramAry[8];
    u16 wazaAry[8];
    s32 percentMax;
    u16 pokemonId;
    u16 i;
    FightOutPokemon *enemy;
    u8 lv;
    FightOutPokemon *ally;
    s16 entry;
    u16 j;
    u16 def;
    u16 k;
    u16 allyNum;
    u16 tmp;
    u16 enemyNum;
    u16 hpMin;
    u16 defMin;
    u16 hp;
    u16 waza;
    u16 wazaNum;
    u8 lvMin;
    s32 paramMax;

    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    fightTrainerInitEnemyPokemonFightOutStatus(arg0, 1U);
    for (i = 0; i < 8; i++) {
        damageAry[i] = 0;
        paramAry[i] = 0;
    }
    enemyNum = fightFloorGetFightTrainerFightOutPokemonPtrAry(NULL, arg0, enemyAry, 0U, 1U);
    allyNum = fightFloorGetFightTrainerFightOutPokemonPtrAry(NULL, arg0, allyAry, 1U, 1U);
    hpMin = 0xFFFF;
    percentMax = -0xFFFF;
    defMin = 0xFFFF;
    paramMax = -0xFFFF;
    lvMin = 0xFF;
    for (i = 0; i < enemyNum; i++) {
        enemy = enemyAry[i];
        if (enemy != NULL) {
            entry = fightOutPokemonGetFightEntryId(enemy);
            if (entry >= 0) {
                pokemonId = fightTrainerAiGetFightOutPokemonPokemonDataId(arg0, enemy);
                wazaNum = fightTrainerAiGetFightOutPokemonWazaDataIdAry(arg0, enemy, wazaAry, NULL, 0U);
                tmp = fightTrainerAiGetFightOutPokemonNowHpPercentage(arg0, enemy);
                if (hpMin > tmp) {
                    hpMin = tmp;
                }
                lv = fightTrainerAiGetFightOutPokemonLevel(arg0, enemy);
                if (lvMin > lv) {
                    lvMin = lv;
                }
                def = ((u16 (*)(FIGHT_TRAINER *, u16))fightTrainerAiGetPokemonDataDefense)(arg0, pokemonId);
                if (defMin > def) {
                    defMin = def;
                }
                paramAry[i] += fightTrainerAiGetFightOutPokemonBasisMaxHp(arg0, enemy);
                paramAry[i] += fightTrainerAiGetFightOutPokemonBasisPhyAtk(arg0, enemy);
                paramAry[i] += (u16)fightTrainerAiGetFightOutPokemonBasisPhyDef(arg0, enemy);
                paramAry[i] += fightTrainerAiGetFightOutPokemonBasisSpeAtk(arg0, enemy);
                paramAry[i] += (u16)fightTrainerAiGetFightOutPokemonBasisSpeDef(arg0, enemy);
                paramAry[i] += fightTrainerAiGetFightOutPokemonBasisSubayasa(arg0, enemy);
                paramAry[i] *= fightTrainerAiGetFightOutPokemonLevel(arg0, enemy);
                if (paramMax < paramAry[i]) {
                    paramMax = paramAry[i];
                }
                fightAi_AddStoreTokusei(enemy, arg0);
                hp = pokemon_GetHp(fightOutPokemonGetPokemonPtr(enemy));
                for (j = 0; j < allyNum; j++) {
                    ally = allyAry[j];
                    if (ally != NULL) {
                        for (k = 0; k < wazaNum; k++) {
                            waza = wazaAry[k];
                            if (waza != 0 && waza != 0x176 && fightTrainerAiGetWazaZokuseiDataId(arg0, waza, enemy) != 9 &&
                                fightTrainerAiIsWazaTypeId(arg0, waza, 1U) != 0) {
                                damageAry[i] += fightTrainerAiWazaDoWazaDamageFunc(arg0, enemy, waza, ally, 0U);
                                percentAry[i] = damageAry[i] * 100 / hp;
                            }
                        }
                    }
                }
                if (percentMax < percentAry[i]) {
                    percentMax = percentAry[i];
                }
                for (j = 0; j < 150; j++) {
                    if (expect_waza_data[j][0] == pokemon_GetPokemonDataId(fightOutPokemonGetPokemonPtr(enemy))) {
                        for (k = 0; k < 8; k++) {
                            waza = expect_waza_data[j][k + 1];
                            if (waza == 0 || fightTrainer_GetEnemyExpectWazaData(arg0, entry, k) != 0) {
                                break;
                            }
                            fightTrainer_SetEnemyExpectWazaData(arg0, entry, k, waza);
                            fightTrainer_SetEnemyExpectWazaNum(arg0, entry, enemyNum);
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < enemyNum; i++) {
        enemy = enemyAry[i];
        if (enemy != NULL) {
            entry = fightOutPokemonGetFightEntryId(enemy);
            if (entry >= 0) {
                pokemonId = fightTrainerAiGetFightOutPokemonPokemonDataId(arg0, enemy);
                if ((s32)hpMin >= (s32)fightTrainerAiGetFightOutPokemonNowHpPercentage(arg0, enemy)) {
                    fightTrainer_SetEnemyNowhp1banhikuiFlag(arg0, entry, 1U);
                }
                if (lvMin >= fightTrainerAiGetFightOutPokemonLevel(arg0, enemy)) {
                    fightTrainer_SetEnemyLv1banhikuiFlag(arg0, entry, 1U);
                }
                if (defMin >= (u16)fightTrainerAiGetPokemonDataDefense(arg0, pokemonId)) {
                    fightTrainer_SetEnemyDefense1banhikuiFlag(arg0, entry, 1U);
                }
                if (percentMax <= percentAry[i]) {
                    fightTrainer_SetEnemyBadwazaHaveFlag(arg0, entry, 1U);
                }
                if (paramMax <= paramAry[i]) {
                    fightTrainer_SetEnemyParam1bantakaiFlag(arg0, entry, 1U);
                }
            }
        }
    }
}

u8 fightAi_LateDefPokeThanAllyPoke(FightOutPokemon **arg0, FightOutPokemon *arg1) {
    FightOutPokemon *temp_r4;
    FightOutPokemon *temp_r4_2;

    temp_r4 = arg0[0];
    if ((temp_r4 != NULL) || ((FightOutPokemon *) arg0[1] != NULL)) {
        if ((temp_r4 != NULL) && ((FightOutPokemon *) arg0[1] != NULL)) {
            if ((fightFloorCmpfightOutPokemonNimbleness(NULL, temp_r4, arg1, 1U) == 1) && (fightFloorCmpfightOutPokemonNimbleness(NULL, arg0[1], arg1, 1U) == 1)) {
                return 1U;
            }
            goto block_13;
        }
        if (temp_r4 != NULL) {
            if (fightFloorCmpfightOutPokemonNimbleness(NULL, temp_r4, arg1, 1U) == 1) {
                return 1U;
            }
            goto block_13;
        }
        temp_r4_2 = arg0[1];
        if ((temp_r4_2 != NULL) && (fightFloorCmpfightOutPokemonNimbleness(NULL, temp_r4_2, arg1, 1U) == 1)) {
            return 1U;
        }
        goto block_13;
    }
block_13:
    return 0U;
}

u8 fightAi_DamageKizetsuFlag(FightOutPokemon **arg0, s32 arg1) {
    FightOutPokemon *temp_r3;
    u8 var_r31;

    for (var_r31 = 0; var_r31 < 8U; var_r31++) {
        temp_r3 = arg0[var_r31];
        if (temp_r3 != NULL && arg1 >= (s32) pokemon_GetHp(fightOutPokemonGetPokemonPtr(temp_r3))) {
            return 1U;
        }
    }
    return 0U;
}

u8 fightAi_PokemonTokuseiMoukaFlag(FightOutPokemon *arg0) {
    FIGHT_TRAINER *temp_r31;
    FightPokemon *temp_r4;

    temp_r4 = fightOutPokemon_GetFightPokemonPtr(arg0);
    temp_r31 = fightFloorGetFightPokemonPtrToFightTrainerPtr(NULL, temp_r4);
    if (fightOutPokemonIsNokoriHpFollowing(arg0, 3U) == 1) {
        if ((fightAi_GetTokuseiHaveFlag(temp_r31, arg0, 0x42U) == 2) || (fightAi_GetTokuseiHaveFlag(temp_r31, arg0, 0x44U) == 2) || (fightAi_GetTokuseiHaveFlag(temp_r31, arg0, 0x41U) == 2) || (fightAi_GetTokuseiHaveFlag(temp_r31, arg0, 0x43U) == 2)) {
            return 2U;
        }
        if ((fightAi_GetTokuseiHaveFlag(temp_r31, arg0, 0x42U) == 1) || (fightAi_GetTokuseiHaveFlag(temp_r31, arg0, 0x44U) == 1) || (fightAi_GetTokuseiHaveFlag(temp_r31, arg0, 0x41U) == 1) || (fightAi_GetTokuseiHaveFlag(temp_r31, arg0, 0x43U) == 1)) {
            return 1U;
        }
        goto block_11;
    }
block_11:
    return 0U;
}

u16 fightAi_GetWazaZokuseiData_ThinkWeatherBall(u16 arg0, u16 arg1) {
    u16 var_r3;

    var_r3 = wazaDB_GetZokuseiDataId(arg0);
    if (arg0 == 0x137) {
        switch ((s32) arg1) {
        case 1: return 0xAU;
        case 2: return 0xBU;
        case 3: return 5U;
        case 5: return 0U;
        case 4: return 0xFU;
        }
    }
    return var_r3;
}

u8 fightAi_CreateAllWazaValid_GetDefense(u16 arg0, u8 arg1) {
    s32 temp_r3;

    temp_r3 = (u8) (wazaDB_GetRangeId(arg0));
    switch (temp_r3) {
    case 0:
        return arg1;
    case 2:
    case 4:
    case 6:
        return 2;
    case 1:
    case 7:
        return 3;
    case 5:
        return 4;
    case 3:
        return 5;
    default:
        return 0;
    }
}

s32 fightAi_AttackResult(FIGHT_TRAINER* t, FightOutPokemon* def, u16 waza1, u16 waza2, u16 damage) {
    FightPokemon* defFp;
    Pokemon* buff;
    u16 defType1;
    u16 defType2;
    u16 zokusei1;
    u16 zokusei2;
    u8 ai;
    FightOutPokemon* ally[8];
    if (def == 0) {
        return 0;
    }
    defFp = fightOutPokemon_GetFightPokemonPtr(def);
    buff = fightPokemon_GetPokemonBuffPtr(defFp);
    defType1 = fightOutPokemonGetZokuseiDataId(def, 0);
    defType2 = fightOutPokemonGetZokuseiDataId(def, 1);
    zokusei1 = wazaDB_GetZokuseiDataId(waza1);
    zokusei2 = wazaDB_GetZokuseiDataId(waza2);
    ai = ((u8(*)(u16))fightTrainerDB_GetAiDataId)(fightTrainer_GetFightTrainerDataId(t));
    fightFloorGetFightTrainerFightOutPokemonPtrAry(0, t, ally, 1, 1);
    if (((u8(*)(u8))fightTrainerAiDB_GetZokuseiCheckFlag)(ai) == 1 &&
        (zokuseiGetWazaJoutai(zokusei1, defType1) == 0x43 || zokuseiGetWazaJoutai(zokusei1, defType2) == 0x43) &&
        (zokuseiGetWazaJoutai(zokusei2, defType1) == 0x43 || zokuseiGetWazaJoutai(zokusei2, defType2) == 0x43)) {
        return 1;
    }
    if (((u8(*)(u8))fightTrainerAiDB_GetPokemonJoutaiFlag)(ai) == 1 && fightTrainerAiIsFightOutPokemonJoutaiDataId(t, def, 0x1D) == 0 &&
        waza1 != 0xC3 && waza2 != 0xC3 && fightAi_LateDefPokeThanAllyPoke(ally, def) != 1) {
        if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, def, 0x1F) == 1 && waza1 != 0x57 && waza1 != 0x147 &&
            waza1 != 0x10 && waza1 != 0xEF && waza2 != 0x57 && waza2 != 0x147 && waza2 != 0x10 && waza2 != 0xEF) {
            return 2;
        }
        if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, def, 0x20) == 1) {
            if (waza1 != 0x59 && waza1 != 0xDE && waza2 != 0x59 && waza2 != 0xDE) {
                return 2;
            }
            if (_fightTrainerAiGetFightPokemonTokuseiDataId__FP13FIGHT_TRAINERP12FightPokemon(t, defFp) == 0x1A) {
                return 2;
            }
            if (defType1 == 2 || defType2 == 2) {
                return 2;
            }
        }
        if (fightTrainerAiIsFightOutPokemonJoutaiDataId(t, def, 0x21) == 1 && waza1 != 0xFA && waza1 != 0x39 &&
            waza2 != 0xFA && waza2 != 0x39) {
            return 2;
        }
    }
    u16 hp = pokemon_GetHp((Pokemon*)buff);
    return hp <= damage ? 3 : 0;
}
s32 fightAi_CanMoveAppointWaza(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u16 arg2) {
    u32 temp_r30;
    s8 temp_r26;
    u8 var_r25;
    u8 var_r24;
    FightPokemon *temp_r3;
    Pokemon *temp_r3_2;
    s32 temp_r0;

    var_r24 = 0;
    if (arg1 == NULL) {
        return 0U;
    }
    if (arg0 == NULL) {
        return 0U;
    }
    if (arg2 == 0) {
        return 0U;
    }
    fightTrainerAiGetWazaIryoku(arg0, arg2);
    temp_r3 = fightOutPokemon_GetFightPokemonPtr(arg1);
    temp_r3_2 = fightPokemon_GetPokemonBuffPtr(temp_r3);
    temp_r26 = pokemonSearchWazaDataId(temp_r3_2, arg2);
    for (var_r25 = 0; var_r25 < 4U; var_r25++) {
        if (arg2 == fightTrainerAiGetFightPokemonWazaDataId(arg0, temp_r3, var_r25)) {
            var_r24 = 1;
            break;
        }
    }
    if (var_r24 == 0) {
        return 0U;
    }
    if (((u8 (*)(Pokemon *, s32))pokemon_GetPokemonWazaPp)(temp_r3_2, temp_r26) == 0) {
        return 0U;
    }
    if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x2AU) == 1) && (arg2 != ((u16 (*)(Pokemon *, u8))pokemon_GetPokemonWazaDataId)(temp_r3_2, fightOutPokemonGetBuffJoutaiDataId(arg1, 0x2AU)))) {
        return 0U;
    }
    if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x29U) == 1) && (arg2 == (s32)fightOutPokemonGetBuffJoutaiDataId(arg1, 0x29U))) {
        return 0U;
    }
    if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x30U) == 1) && (fightTrainerAiIsWazaTypeId(arg0, arg2, 1U) == 0)) {
        return 0U;
    }
    if (fightFloorCheckHuuinWazaFightOutPokemon(NULL, arg1, arg2) == 1) {
        return 0U;
    }
    if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x1BU) == 1) && (arg2 == fightOutPokemon_GetMotoWazaDataId(arg1))) {
        return 0U;
    }
    if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 8U) == 1) && (arg2 != 0xD6) && (arg2 != 0xAD)) {
        return 0U;
    }
    if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 7U) == 1) && (arg2 != 0xAC) && (arg2 != 0xDD)) {
        return 0U;
    }
    if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x36U) == 1) && (arg2 != (s32)fightOutPokemonGetBuffJoutaiDataId(arg1, 0x36U))) {
        return 0U;
    }
    if ((_fightTrainerAiGetFightPokemonTokuseiDataId__FP13FIGHT_TRAINERP12FightPokemon(arg0, temp_r3) == 0x36) && (fightOutPokemon_GetNamakeFlag(arg1) == 1)) {
        return 0U;
    }
    if ((fightOutPokemon_GetFightoutTurnCount(arg1) >= 2U) && (arg2 == 0xFC)) {
        return 0U;
    }
    if (arg2 == 0x42 || arg2 == 0x26 || arg2 == 0x24) {
        return 1U;
    }
    if (arg2 == 0xAE) {
        if (fightTrainerAiIsFightPokemonZokuseiDataId(arg0, temp_r3, 7U) == 1) {
            temp_r30 = (u16) (fightOutPokemonNowHpWaruValue(arg1, 1U));
            if (fightOutPokemonMaxHpWaruValue(arg1, 2U) >= temp_r30) {
                return 1U;
            }
        }
    }
    if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 9U) == 1) || (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0xAU) == 1)) {
        return 2U;
    }
    return fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 5U) == 1 ? 3 : 4;
}

u8 fightAi_WazaSuccessProbability(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, FightOutPokemon **arg2, u16 arg3) {
    u16 sp8[2];
    FightOutPokemon *temp_r3;
    u8 var_r31;
    u8 var_r30;
    s32 temp_r3_2;
    u8 var_r29;
    u16 temp_r23;
    Pokemon *temp_r22;

    var_r29 = 0;
    if (arg1 == NULL) {
        return 0U;
    }
    if (arg0 == NULL) {
        return 0U;
    }
    if (arg3 == 0) {
        return 0U;
    }
    temp_r22 = fightPokemon_GetPokemonBuffPtr(fightOutPokemon_GetFightPokemonPtr(arg1));
    var_r31 = wazaDB_GetAvg(arg3);
    temp_r23 = ((u16 (*)(Pokemon *)) pokemon_GetNimbleness)(temp_r22);
    for (var_r30 = 0; var_r30 < 2U; var_r30++) {
        temp_r3 = arg2[var_r30];
        if (temp_r3 != NULL) {
            sp8[var_r30] = pokemon_GetNimbleness(fightPokemon_GetPokemonBuffPtr(fightOutPokemon_GetFightPokemonPtr(temp_r3)));
        } else {
            sp8[var_r30] = 0;
        }
        if (temp_r23 < sp8[var_r30]) {
            var_r29 = (u8)var_r29 + 1;
        }
    }
    if (var_r29 == 1) {
        var_r31 = (u8) ((s32) (var_r31 * 0x4B) / 100);
    } else if (var_r29 == 2) {
        var_r31 = (u8) ((s32) (var_r31 * 0x32) / 100);
    }
    temp_r3_2 = (u8) (fightAi_CanMoveAppointWaza(arg0, arg1, arg3));
    switch ((s32) temp_r3_2) {                      /* irregular */
    case 0:
        var_r31 = 0;
        break;
    case 1:
    case 2:
        var_r31 = (u8) ((s32) (var_r31 * 0x32) / 100);
        break;
    case 4:
    default:
        break;
    case 3:
        var_r31 = (u8) ((s32) (var_r31 * 0x4B) / 100);
        break;
    }
    return var_r31;
}

void fightAi_AddStoreTokusei(FightOutPokemon *arg0, FIGHT_TRAINER *arg1) {
    s16 temp_r31;
    u8 temp_r30;
    u8 temp_r29;
    u16 temp_r28_2;
    Pokemon *temp_r28;
    FightPokemon *temp_r3;

    if ((arg0 != NULL) && (arg1 != NULL)) {
        temp_r3 = fightOutPokemon_GetFightPokemonPtr(arg0);
        temp_r28 = fightPokemon_GetPokemonBuffPtr(temp_r3);
        temp_r31 = fightPokemon_GetEntryId(temp_r3);
        temp_r30 = (u8) (pokemonDB_GetTokuseiDataId(pokemon_GetPokemonDataId(temp_r28), 0U));
        temp_r29 = (u8) (pokemonDB_GetTokuseiDataId(pokemon_GetPokemonDataId(temp_r28), 1U));
        temp_r28_2 = fightOutPokemon_GetTokuseiDataId(arg0);
        if ((fightTrainer_GetEnemyTokuseiFlag(arg1, temp_r31) == 0) && ((temp_r29 == 0) || (temp_r30 == temp_r29))) {
            fightTrainer_SetEnemyTokuseiFlag(arg1, temp_r31, 1U);
            fightTrainer_SetEnemyStoreTokuseiData(arg1, temp_r31, temp_r28_2);
        }
    }
}

u8 fightAi_GetTokuseiHaveFlag(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u16 arg2) {
    Pokemon *temp_r3;
    u8 temp_r30;
    u16 var_r29;
    u8 temp_r24;
    u8 temp_r23;
    u8 var_r22;
    u8 var_r24;

    temp_r30 = (u8) (fightFloor_GetFightType(NULL));
    if (arg1 == NULL) {
        return 0U;
    }
    if (arg0 == NULL) {
        return 0U;
    }
    temp_r3 = fightPokemon_GetPokemonBuffPtr(fightOutPokemon_GetFightPokemonPtr(arg1));
    temp_r24 = (u8) (pokemonDB_GetTokuseiDataId(pokemon_GetPokemonDataId(temp_r3), 0U));
    temp_r23 = (u8) (pokemonDB_GetTokuseiDataId(pokemon_GetPokemonDataId(temp_r3), 1U));
    fightOutPokemon_GetTokuseiDataId(arg1);
    var_r29 = 0;
    for (var_r22 = 0; var_r22 < 0x44U; var_r22++) {
        if (expect_tokusei_data_2[var_r22] == pokemon_GetPokemonDataId(temp_r3)) {
            var_r29 = temp_r23;
            break;
        }
    }
    if ((u16) var_r29 == 0) {
        var_r29 = temp_r24;
    }
    for (temp_r24 = 0; temp_r24 < 8U; temp_r24++) {
        if (expect_tokusei_data_0[temp_r24] == pokemon_GetPokemonDataId(temp_r3)) {
            var_r29 = 0;
            break;
        }
    }
    if (fightTrainerAiIsFightOutPokemonTokuseiDataId(arg0, arg1, arg2) == 1) {
        return 2U;
    }
    if ((fightTrainerIsAllyFightTargetPtr(arg0, arg1, temp_r30) == 0) && ((u16) var_r29 == arg2)) {
        return 1U;
    }
    return 0U;
}

void fightAi_DereteExpectWaza(FightOutPokemon *arg0, FIGHT_TRAINER *arg1, u16 arg2) {
    s32 temp_r31;
    u8 var_r30;
    u8 var_r30_2;
    s16 temp_r29;

    if ((arg0 != NULL) && (arg1 != NULL)) {
        temp_r29 = fightPokemon_GetEntryId(fightOutPokemon_GetFightPokemonPtr(arg0));
        for (var_r30 = 0; var_r30 < 8U; var_r30++) {
            if (arg2 == fightTrainer_GetEnemyExpectWazaData(arg1, temp_r29, var_r30)) {
                fightTrainer_SetEnemyExpectWazaData(arg1, temp_r29, var_r30, 0U);
            }
        }
        for (var_r30_2 = 0; var_r30_2 < 7U; var_r30_2++) {
            if (fightTrainer_GetEnemyExpectWazaData(arg1, temp_r29, var_r30_2) == 0) {
                temp_r31 = var_r30_2 + 1;
                fightTrainer_SetEnemyExpectWazaData(arg1, temp_r29, var_r30_2, fightTrainer_GetEnemyExpectWazaData(arg1, temp_r29, temp_r31));
                fightTrainer_SetEnemyExpectWazaData(arg1, temp_r29, temp_r31, 0U);
            }
        }
    }
}

void fightAi_AddStoreWaza(FightOutPokemon *arg0, FIGHT_TRAINER *arg1, u16 arg2) {
    u8 var_r31;
    u8 var_r30;
    s16 temp_r29;
    u8 temp_r4;

    if ((arg0 != NULL) && (arg1 != NULL)) {
        temp_r29 = fightPokemon_GetEntryId(fightOutPokemon_GetFightPokemonPtr(arg0));
        for (var_r30 = 0; var_r30 < 4U; var_r30++) {
            if (arg2 == fightTrainer_GetEnemyStoreWazaData(arg1, temp_r29, var_r30)) {
                break;
            }
            if (fightTrainer_GetEnemyStoreWazaData(arg1, temp_r29, var_r30) == 0) {
                fightTrainer_SetEnemyStoreWazaData(arg1, temp_r29, var_r30, arg2);
                temp_r4 = fightTrainer_GetEnemyStoreWazaNum(arg1, temp_r29);
                fightTrainer_SetEnemyStoreWazaNum(arg1, temp_r29, (u8) (temp_r4 + 1));
                break;
            }
        }
        if (fightTrainer_GetEnemyStoreWazaNum(arg1, temp_r29) >= 4U) {
            for (var_r31 = 0; var_r31 < 8U; var_r31++) {
                fightTrainer_SetEnemyExpectWazaData(arg1, temp_r29, var_r31, 0U);
            }
        }
    }
}

u32 fightAi_GetEnemyWazaAndFlag(FIGHT_TRAINER *arg0, FightPokemon *arg1, u16 *arg2, u8 arg3) {
    if (arg1 == NULL) {
        return 0;
    }
    if (arg2 == NULL) {
        return 0;
    }
    s16 entry = fightPokemon_GetEntryId(arg1);
    if (arg3 < 4) {
        *arg2 = fightTrainer_GetEnemyStoreWazaData(arg0, entry, arg3);
        if (*arg2 == 0) {
            return 0;
        }
        return *arg2 > 0x176 ? 0 : 2;
    }
    if (arg3 >= 4 && arg3 < 12) {
        *arg2 = fightTrainer_GetEnemyExpectWazaData(arg0, entry, arg3 - 4);
        if (*arg2 == 0) {
            return 0;
        }
        if (*arg2 <= 0x176) {
            return 1;
        }
        return 0;
    }
    return 0;
}

u8 fightAi_GetWazaHaveFlag(FIGHT_TRAINER *arg0, FightPokemon *arg1, u16 arg2) {
    u32 side;
    s16 entry;
    u8 i;
    Pokemon *poke;

    if (arg0 == NULL) {
        return 0;
    }
    if (arg1 == NULL) {
        return 0;
    }
    if (arg2 == 0) {
        return 0;
    }
    entry = fightPokemon_GetEntryId(arg1);
    poke = fightPokemon_GetPokemonBuffPtr(arg1);
    side = fightFloorGetStatus(0, 0, 0x14, 0);
    if (fightTrainerIsAllyFightTargetPtr(arg0, arg1, side) == 0) {
        for (i = 0; i < 4; i++) {
            if (arg2 == fightTrainer_GetEnemyStoreWazaData(arg0, entry, i)) {
                return 2;
            }
        }
        for (i = 0; i < 8; i++) {
            if (arg2 == fightTrainer_GetEnemyExpectWazaData(arg0, entry, i)) {
                return 1;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (pokemonWazaCheckValid(poke, i) != 0 && arg2 == pokemon_GetPokemonWazaDataId(poke, i)) {
                return 2;
            }
        }
    }
    return 0;
}

FightOutPokemon **fightAi_JudgeMoveFightOutPokemon(FIGHT_TRAINER *arg0, FightOutPokemon **arg1, u16 *arg2) {
    FightOutPokemon *temp_r4;
    s32 temp_r31;
    s32 temp_r30;
    u8 var_r29;

    var_r29 = 0;
    temp_r30 = (u16) (*arg2);
loop_14:
    while ((s32) var_r29 < (s32) temp_r30) {
        temp_r31 = (var_r29 * 4) & 0x3FC;
        temp_r4 = *(FightOutPokemon **)((u8 *)arg1 + temp_r31);
        if (temp_r4 != NULL) {
            if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, temp_r4, 0x12U) == 1) || (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, *(FightOutPokemon **)((u8 *)arg1 + temp_r31), 0x22U) == 1)) {
                *(FightOutPokemon **)((u8 *)arg1 + temp_r31) = 0;
                *arg2 -= 1;
            }
            if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, *(FightOutPokemon **)((u8 *)arg1 + temp_r31), 8U) == 1) || (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, *(FightOutPokemon **)((u8 *)arg1 + temp_r31), 7U) == 1)) {
                *(FightOutPokemon **)((u8 *)arg1 + temp_r31) = 0;
                *arg2 -= 1;
            }
            if (fightFloorGetFightOutPokemonPtrToFightTrainerPtr(NULL, *(FightOutPokemon **)((u8 *)arg1 + temp_r31)) != arg0) {
                *(FightOutPokemon **)((u8 *)arg1 + temp_r31) = 0;
                *arg2 -= 1;
            }
            if ((fightAi_GetTokuseiHaveFlag(arg0, *(FightOutPokemon **)((u8 *)arg1 + temp_r31), 0x36U) == 2) && (fightOutPokemon_GetNamakeFlag(*(FightOutPokemon **)((u8 *)arg1 + temp_r31)) == 1)) {
                *(FightOutPokemon **)((u8 *)arg1 + temp_r31) = 0;
                *arg2 -= 1;
            }
        }
        var_r29 += 1;
    }
    for (var_r29 = 0; var_r29 < temp_r30; var_r29++) {
        if (arg1[var_r29] == NULL && var_r29 + 1 < temp_r30) {
            if (arg1[var_r29 + 1] != NULL) {
                arg1[var_r29] = arg1[var_r29 + 1];
                arg1[var_r29 + 1] = NULL;
            }
        }
    }
    return arg1;
}

void fightTrainerAiSelectFightAction(FIGHT_TRAINER *arg0, s32 arg1) {
    FightOutPokemon *spC[8];
    s32 num;
    u8 i;
    FightOutPokemon *p;
    u8 count;
    u16 sp8;

    fightTrainerAiSetEnemyPokemon(arg0);
    fightTrainerAiSetAllyPokemon(arg0);
    num = (u8)fightTypeDataBiosGetFightoutPokemonNum(fightTypeDataBiosGetPtr(arg1));
    for (count = 0; count < num; count++) {
        p = fightTrainerGetValidFightOutPokemonPtr(arg0, count);
        if (p != NULL && fightOutPokemonCheckFightActionSelect(p, 1U) != 0) {
            fightOutPokemonInitFightActionBuff(p);
        }
    }
    fightAi_FixedAct(arg0, arg1);
    sp8 = fightFloorGetFightTrainerFightOutPokemonPtrAry(NULL, arg0, spC, 1U, 1U);
    fightAi_CreateAllWazaValid(arg0, fightAi_JudgeMoveFightOutPokemon(arg0, spC, &sp8), (u8) sp8);
    for (i = 0; i < num; i++) {
        p = fightTrainerGetNoActionFightOutPokemonPtr(arg0, i);
        if (p != NULL) {
            fightAiCombo_ActContinue(arg0, p, arg1);
        }
    }
    fightAi_CheckDoFightActionStroke(arg0);
    if (fightTrainerAiCheckDoFightActionIrekae(arg0) == 1) {
        for (i = 0; i < num; i++) {
            p = fightTrainerGetNoActionFightOutPokemonPtr(arg0, i);
            if (p != NULL && fightFloorCheckFightActionFightOutPokemonIrekaeSelect(NULL, p, 0U) == 0) {
                fightTrainerAiSelectFightActionIrekae(arg0, p, arg1);
            }
        }
    }
    if (fightFloor_GetFightKindUseItemFlag(NULL) == 1 && fightTrainerAiCheckDoFightActionItem(arg0) == 1) {
        for (i = 0; i < num; i++) {
            p = fightTrainerGetNoActionFightOutPokemonPtr(arg0, i);
            if (p != NULL) {
                fightTrainerAiSelectFightActionItem(arg0, p, arg1);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        spC[i] = NULL;
    }
    i = count = 0;
    for (; i < num; i++) {
        p = fightTrainerGetNoActionFightOutPokemonPtr(arg0, i);
        if (p != NULL) {
            spC[count++] = p;
        }
    }
    if (count != 0) {
        fightAiCombo_Act(arg0, spC, count, arg1);
    }
    for (i = 0; i < 8; i++) {
        spC[i] = NULL;
    }
    count = 0;
    for (i = 0; i < num; i++) {
        p = fightTrainerGetNoActionFightOutPokemonPtr(arg0, i);
        if (p != NULL && fightOutPokemonCheckFightActionWazaSelect(p, 1U) == 0) {
            spC[count++] = p;
        }
    }
    if (count != 0) {
        fightFloorSortFightOutPokemonPtrArySub(NULL, spC, 8U, 0U);
        for (i = 0; i < count; i++) {
            p = spC[i];
            if (p != NULL) {
                fightTrainerAiSelectFightActionWaza(arg0, p, arg1);
            }
        }
    }
}
s32 fightAi_CopyAllWazaValidTable(AiWazaCandidate *dst, AiWazaCandidate *src) {
    u8 i;
    if (!dst || !src) return 0;
    for (i = 0; i < 2; i++) {
        u8 j;
        for (j = 0; j < 2; j++) {
            dst->attackers[i] = src->attackers[i];
            dst->defenders[i] = src->defenders[i];
            dst->moves[i] = src->moves[i];
            dst->slots[i] = src->slots[i];
            dst->eligible[i] = src->eligible[i];
            dst->probability[i] = src->probability[i];
            dst->combination = src->combination;
            dst->damage[i][j] = src->damage[i][j];
            dst->result[j] = src->result[j];
        }
    }
    return 1;
}

void fightAi_InitAllWazaValidSub(AiWazaCandidate *entry) {
    if (entry) {
        u8 i;
        for (i = 0; i < 2; i++) {
            u8 j;
            for (j = 0; j < 2; j++) {
                entry->attackers[i] = 0;
                entry->defenders[i] = 0;
                entry->moves[i] = 0;
                entry->slots[i] = 0;
                entry->eligible[i] = 0;
                entry->probability[i] = 0;
                entry->combination = 0;
                entry->damage[i][j] = 0;
                entry->result[j] = 0;
            }
        }
    }
}

void fightAi_AllWazaValid_DelListFromSpeed(FIGHT_TRAINER *trainer, AiWazaCandidate *list, u8 *count, u16 wazaId, u8 faster) {
    AiWazaCandidate *entry;
    s8 k;
    s8 i;
    s8 j;
    u8 remove;
    u8 abiCnt[2];
    s32 nimble[2];
    s32 speed[2];
    for (i = 0; i < *count; i++) {
        remove = 0;
        entry = &list[i];
        for (j = 0; j < 2; j++) {
            nimble[j] = (u16) pokemon_GetNimbleness(fightOutPokemonGetPokemonPtr(entry->attackers[j]));
            abiCnt[j] = fightTrainerAiGetFightOutPokemonAbiCntSubayasa(trainer, entry->attackers[j]);
            if (abiCnt[j] != 6) {
                speed[j] = fightAbicntDoKakeWaru(abiCnt[j], nimble[j]);
            } else {
                speed[j] = nimble[j];
            }
        }
        if (faster == 1) {
            if (wazaId == entry->moves[0] && speed[0] < speed[1]) {
                remove = 1;
            } else if (wazaId == entry->moves[1] && speed[0] > speed[1]) {
                remove = 1;
            }
        } else if (wazaId == entry->moves[0] && speed[0] > speed[1]) {
            remove = 1;
        } else if (wazaId == entry->moves[1] && speed[0] < speed[1]) {
            remove = 1;
        }
        if (remove == 1) {
            fightAi_InitAllWazaValidSub(entry);
            k = 0;
            i -= 1;
            *count -= 1;
            while (k < *count) {
                list[k] = list[k + 1];
                fightAi_CopyAllWazaValidTable(&list[k], &list[k + 1]);
                k += 1;
            }
        }
    }
    for (k = *count; k < 0x40; k++) {
        fightAi_InitAllWazaValidSub(&list[k]);
    }
}

void fightAi_AllWazaValid_AddComboList(FIGHT_TRAINER *trainer, AiWazaCandidate *out, u8 *count, u8 kind0, s32 val0, u8 kind1, s32 val1) {
    u8 kinds[2];
    s32 vals[2];
    u8 hits[2];
    u16 *move0;
    u16 *move1;
    FightOutPokemon **atk1;
    AiWazaCandidate *entry;
    u8 idx;
    u8 side;
    u8 n;
    kinds[0] = kind0;
    kinds[1] = kind1;
    vals[0] = val0;
    vals[1] = val1;
    n = *count;
    for (idx = 0; idx < 0x40; idx++) {
        hits[0] = 0;
        side = 0;
        hits[1] = hits[0];
        entry = &ai_allwaza_valid_tbl[idx];
        move0 = &entry->moves[0];
        move1 = &entry->moves[1];
        atk1 = &entry->attackers[1];
        for (; side < 2; side++) {
            switch (kinds[side]) {
            case 0:
                hits[0] += 1;
                hits[1] += 1;
                break;
            case 1:
                if (vals[side] != 0) {
                    if (*move0 == vals[side]) {
                        if (side == 0) {
                            hits[0] = (u8)hits[0] + 1;
                        }
                        if (side == 1) {
                            hits[1] += 1;
                        }
                    }
                    if (*move1 == vals[side]) {
                        if (side == 0) {
                            hits[1] = (u8)hits[1] + 1;
                        }
                        if (side == 1) {
                            hits[0] += 1;
                        }
                    }
                }
                break;
            case 2: {
                if (vals[side] != 0) {
                    if (wazaIsWazaTypeId(*move0, vals[side]) == 1) {
                        if (side == 0) {
                            hits[0] = (u8)hits[0] + 1;
                        }
                        if (side == 1) {
                            hits[1] += 1;
                        }
                    }
                    if (wazaIsWazaTypeId(*move1, vals[side]) == 1) {
                        if (side == 0) {
                            hits[1] = (u8)hits[1] + 1;
                        }
                        if (side == 1) {
                            hits[0] += 1;
                        }
                    }
                }
                break;
            }
            case 3:
                if (vals[side] != -1) {
                    if (vals[side] == fightTrainerAiGetWazaZokuseiDataId(trainer, *move0, entry->attackers[0])) {
                        if (side == 0) {
                            hits[0] = (u8)hits[0] + 1;
                        }
                        if (side == 1) {
                            hits[1] += 1;
                        }
                    }
                    if (vals[side] == fightTrainerAiGetWazaZokuseiDataId(trainer, *move1, *atk1)) {
                        if (side == 0) {
                            hits[1] = (u8)hits[1] + 1;
                        }
                        if (side == 1) {
                            hits[0] += 1;
                        }
                    }
                }
                break;
            }
        }
        if (hits[0] == 2 || hits[1] == 2) {
            fightAi_CopyAllWazaValidTable(&out[n], entry);
            n += 1;
        }
    }
    *count = n;
}

void fightAi_AllWazaValid_DelComboList(FIGHT_TRAINER *trainer, AiWazaCandidate *list, u8 *count, u8 kind0, s32 val0, u8 kind1, s32 val1, u8 mode) {
    u8 kinds[2];
    s32 vals[2];
    AiWazaCandidate tmp[64];
    u8 hits[2];
    FightOutPokemon **atk1;
    AiWazaCandidate *cand;
    AiWazaCandidate *tblEntry;
    u8 idx;
    u8 side;
    u8 n;
    u8 k;
    kinds[0] = kind0;
    kinds[1] = kind1;
    n = 0;
    idx = 0;
    vals[0] = val0;
    vals[1] = val1;
    for (; idx < *count; idx++) {
        hits[0] = 0;
        hits[1] = hits[0];
        fightAi_InitAllWazaValidSub(&tmp[idx]);
        tblEntry = &ai_allwaza_valid_tbl[idx];
        cand = &list[idx];
        atk1 = &tblEntry->attackers[1];
        for (side = 0; side < 2; side++) {
            switch (kinds[side]) {
            case 0:
                hits[0] += 1;
                hits[1] += 1;
                break;
            case 1:
                if (vals[side] != 0) {
                    if (cand->moves[0] == vals[side]) {
                        if (side == 0) {
                            hits[0] = (u8)hits[0] + 1;
                        }
                        if (side == 1) {
                            hits[1] += 1;
                        }
                    }
                    if (cand->moves[1] == vals[side]) {
                        if (side == 0) {
                            hits[1] = (u8)hits[1] + 1;
                        }
                        if (side == 1) {
                            hits[0] += 1;
                        }
                    }
                }
                break;
            case 2: {
                if (vals[side] != 0) {
                    if (wazaIsWazaTypeId(cand->moves[0], vals[side]) == 1) {
                        if (side == 0) {
                            hits[0] = (u8)hits[0] + 1;
                        }
                        if (side == 1) {
                            hits[1] += 1;
                        }
                    }
                    if (wazaIsWazaTypeId(cand->moves[1], vals[side]) == 1) {
                        if (side == 0) {
                            hits[1] = (u8)hits[1] + 1;
                        }
                        if (side == 1) {
                            hits[0] += 1;
                        }
                    }
                }
                break;
            }
            case 3:
                if (vals[side] != -1) {
                    if (vals[side] == fightTrainerAiGetWazaZokuseiDataId(trainer, cand->moves[0], tblEntry->attackers[0])) {
                        if (side == 0) {
                            hits[0] = (u8)hits[0] + 1;
                        }
                        if (side == 1) {
                            hits[1] += 1;
                        }
                    }
                    if (vals[side] == fightTrainerAiGetWazaZokuseiDataId(trainer, cand->moves[1], *atk1)) {
                        if (side == 0) {
                            hits[1] = (u8)hits[1] + 1;
                        }
                        if (side == 1) {
                            hits[0] += 1;
                        }
                    }
                }
                break;
            }
        }
        if (hits[0] == 2 || hits[1] == 2) {
            if (mode == 1) {
                fightAi_CopyAllWazaValidTable(&tmp[n], cand);
                n += 1;
            }
        } else if (mode == 0) {
            fightAi_CopyAllWazaValidTable(&tmp[n], cand);
            n += 1;
        }
    }
    *count = n;
    for (k = 0; k < 0x40; k++) {
        fightAi_CopyAllWazaValidTable(&list[k], &tmp[k]);
    }
}

void fightAi_CreateAction_FromAllWazaValid(FIGHT_TRAINER *trainer, AiWazaCandidate *entry) {
    s32 fightType;
    u8 i;
    FightOutPokemon *attacker;
    u16 move;
    u32 target;
    FightOutPokemon *selected;
    FightOutPokemon *defender;
    s8 slot;
    fightType = (u8)fightFloor_GetFightType(0);
    for (i = 0; i < 2; i++) {
        attacker = entry->attackers[i];
        move = entry->moves[i];
        slot = entry->slots[i];
        defender = entry->defenders[i];
        if (attacker && defender && fightActionCheckValid(fightOutPokemon_GetFightActionBuffPtr(attacker)) != 1) {
            selected = fightSeqSelectDefensePokemonPtr(attacker, move, fightType, (void *)&fightTrainerAiWazaSelectDefensePokemon, 1, 0, -1);
            if (selected) defender = selected;
            if (!defender) return;
            target = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(defender, fightType);
            fightOutPokemonCreateFightActionAttackWaza(attacker, 0, 0x13, 0, fight_action_data_waza, move, target, slot, 0);
        }
    }
}

u8 _fightAi_CheckDoFightActionStrokeCheckIgnoreWaza__FUs(u16 move) {
    u16 ignored[3] = {0x11d, 0x78, 0x99};
    u8 i;
    for (i = 0; i < 3; i++) {
        if (move == ignored[i]) return 1;
    }
    return 0;
}

s32 fightAi_GetWazaCombValue(FightOutPokemon **pokemon, u16 *damage, u8 *probability) {
    struct { u16 *value; } column;
    Pokemon *records[2];
    u16 total[2] = {0, 0};
    f32 fraction[2] = {0.0f, 0.0f};
    u16 average[2] = {0, 0};
    u8 i;
    u8 defeated = 0;
    for (i = 0; i < 2; i++) {
        if (pokemon[i]) {
            column.value = damage + i;
            total[i] = column.value[2] + column.value[0];
            records[i] = fightOutPokemonGetPokemonPtr(pokemon[i]);
            if (records[i]) {
                f32 hp = pokemon_GetHp(records[i]);
                if (hp != 0.0f) {
                    fraction[i] = total[i] / hp;
                    if (fraction[i] > 1.0f) {
                        fraction[i] = 1.0f;
                        defeated++;
                    }
                    average[i] = 0;
                    if (column.value[0] != 0 && column.value[2] != 0)
                        average[i] = (probability[0] + probability[1]) / 2;
                    else if (column.value[0] != 0)
                        average[i] = probability[0];
                    else if (column.value[2] != 0)
                        average[i] = probability[1];
                }
            }
        }
    }
    if (defeated == 2) {
        return (u8)((probability[0] + probability[1]) / 2);
    } else if (defeated == 1) {
        return (s32)(0.5 * (f64)fraction[0] * (f64)average[0] + 0.5 * (f64)fraction[1] * (f64)average[1]);
    } else {
        return (s32)(0.25 * (f64)fraction[0] * (f64)average[0] + 0.25 * (f64)fraction[1] * (f64)average[1]);
    }
}

s16 fightAi_ThreatEnemyValue(FIGHT_TRAINER *trainer,FightOutPokemon *attacker,FightOutPokemon *defender,s16 weather,u16 mode,s8 canHit,s8 canKnockout) {
    FightPokemon *allyParty[24],*enemyParty[24];
    FightOutPokemon *allies[8],*enemies[8];
    u16 move;
    s16 value=0;
    u8 highestLevel=0;
    u8 trainers=((u32 (*)(void *))fightFloor_GetFightTypeTrainerNum)(0);
    u8 entries=((u32 (*)(void *))fightFloor_GetFightTypeEntryPokemonNum)(0);
    u8 outCount=((u32 (*)(void *))fightFloor_GetFightTypeFightoutPokemonNum)(0);
    if(!attacker)return 0;
    if(!defender)return 0;
    FightPokemon *attackFight=fightOutPokemon_GetFightPokemonPtr(attacker);
    FightPokemon *defendFight=fightOutPokemon_GetFightPokemonPtr(defender);
    Pokemon *attackPokemon=fightPokemon_GetPokemonBuffPtr(attackFight);
    Pokemon *defendPokemon=fightPokemon_GetPokemonBuffPtr(defendFight);
    fightFloorGetFightPokemonPtrToFightTrainerPtr(0,attackFight);
    FIGHT_TRAINER *enemyTrainer=fightFloorGetFightPokemonPtrToFightTrainerPtr(0,defendFight);
    u32 level=((u32 (*)(Pokemon *))pokemon_GetLevel)(defendPokemon);
    void *side=fightTargetGetPtrAsNowFightType(2,(FightOutPokemon*)trainer);
    u32 attackSpeed=pokemon_GetNimbleness(attackPokemon);
    u32 defendSpeed=pokemon_GetNimbleness(defendPokemon);
    u16 allyCount=fightFloorGetFightTrainerFightOutPokemonPtrAry(0,trainer,allies,1,1);
    fightFloorGetFightTrainerFightOutPokemonPtrAry(0,trainer,enemies,0,1);
    fightFloorGetFightTrainerFightPokemonPtrAry(0,trainer,allyParty,1,1);
    fightFloorGetFightTrainerFightPokemonPtrAry(0,trainer,enemyParty,0,1);
    u16 hp=fightTrainerAiGetFightOutPokemonNowHp(trainer,defender);
    for(u8 i=0;i<4;i++){
        move=pokemon_GetPokemonWazaDataId(attackPokemon,i);
        if(move!=0x176&&move!=0&&move!=0x163){
            u8 hit=fightTrainerAiWazaDoWazaHitFunc(trainer,attacker,move,defender);
            if(hit==1&&canHit==-1)canHit=1;
            if(fightTrainerAiIsWazaTypeId(trainer,move,1)!=0){
                fightTrainerAiWazaDoWazaDamageFunc(trainer,attacker,move,defender,1);
                if((s32)hp<fightTrainerAiWazaDoWazaDamageFunc(trainer,attacker,move,defender,0)&&hit==1&&canKnockout==-1)canKnockout=1;
            }
        }
    }
    if(weather==-1)weather=fightFloorGetNowTenkouDataId(0,0);
    for(u8 i=0;i<allyCount;i++){
        if(highestLevel<pokemon_GetLevel(fightOutPokemonGetPokemonPtr(allies[i])))highestLevel=pokemon_GetLevel(fightOutPokemonGetPokemonPtr(allies[i]));
    }
    fightSideGetHikaeFightPokemonNum(side,trainers,entries,outCount);
    for(u8 i=0;i<8;i++){
        u32 flag=((u32 (*)(FIGHT_TRAINER *,FightPokemon *,u16 *,u8))fightAi_GetEnemyWazaAndFlag)(trainer,defendFight,&move,i);
        if(move&&fightAi_AppointWazaKoukaFlag(attacker,defender,fightAi_GetWazaZokuseiData_ThinkWeatherBall(move,(u16)weather))==0x41){
            if((u8)flag==2)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,0x288);
            if((u8)flag==1)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,0x289);
        }
    }
    for(u8 i=0;i<4;i++){
        move=pokemon_GetPokemonWazaDataId(attackPokemon,i);
        if(move&&fightAi_AppointWazaKoukaFlag(attacker,defender,fightAi_GetWazaZokuseiData_ThinkWeatherBall(move,(u16)weather))==0x41)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,0x28A);
    }
    value+=(s16)(((u8)level-highestLevel)*fightTrainerAiValueAddsubDB_GetValue(0x28B));
    for(u8 i=3;i<12;i++){
        fightAi_GetEnemyWazaAndFlag(trainer,defendFight,&move,i);
        if(move==0x78||move==0x99)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,0x28C);
        if(move==0x59)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,0x28E);
    }
    for(u8 i=0;i<12;i++){
        u32 flag=((u32 (*)(FIGHT_TRAINER *,FightPokemon *,u16 *,u8))fightAi_GetEnemyWazaAndFlag)(trainer,defendFight,&move,i);
        if(fightAi_DamageKizetsuFlag(allies,fightTrainerAiWazaDoWazaDamageFunc(trainer,defender,move,attacker,0))==1){
            if((u8)flag==2)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,0x28F);
            if((u8)flag==1)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,0x290);
        }
    }
    if((u16)attackSpeed<(u16)defendSpeed)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,0x291);
    u16 abilities=fightTrainerAiGetFightOutPokemonAllAbiCnt(enemyTrainer,defender);
    s16 addition=(abilities-0x2A)*fightTrainerAiValueAddsubDB_GetValue(0x292);
    if(addition>0)value+=addition;
    if(fightAi_PokemonTokuseiMoukaFlag(defender)==2)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,0x293);
    if(fightAi_PokemonTokuseiMoukaFlag(defender)==1)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,0x294);
    if(canHit==0)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,0x295);
    if(canKnockout==1)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,0x296);
    return value;
}

s32 _fightTrainerAiSortFirstSelectPokemonArySubSelect__FP13FIGHT_TRAINERP4HeroPP7PokemonUsUcPP7Pokemon(FIGHT_TRAINER *trainer,Hero *hero,Pokemon **selected,u16 selectedCount,u8 mode,Pokemon **out) {
    u16 i;
    FightPokemon *secondFight;
    u16 j;
    u32 count;
    Pokemon *candidate;
    AiFightPokemonRecord first;
    AiFightPokemonRecord second;
    FightPokemon *firstFight;
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(trainer));
    for(i=0;i<6;i++)out[i]=0;
    firstFight=fightTrainer_GetFightPokemonPtr(trainer,0);
    if(!firstFight)return 0;
    secondFight=fightTrainer_GetFightPokemonPtr(trainer,1);
    if(!secondFight)return 0;
    first = *(AiFightPokemonRecord*)firstFight;
    second = *(AiFightPokemonRecord*)secondFight;
    for(i=0;i<selectedCount;i++){}
    count=0;
    for(i=0;i<6;i++){
        candidate=heroGetStatus(hero,3,i);
        if(candidate&&pokemonCheckValid(candidate)!=0&&pokemonCheckFightOut(candidate)!=0){
            for(j=0;j<selectedCount;j++)if(selected[j]&&selected[j]==candidate)break;
            if(j>=selectedCount){
                fightPokemonCreate(trainer,firstFight,candidate,fightFloorGetFightPokemonEntryCntInc(0));
                if(mode!=0){
                    if(mode==1){
                        if(fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer,firstFight)!=2)continue;
                    }else if(mode==2){
                        if(fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer,firstFight)!=3)continue;
                    }else if(mode==3){
                        if(fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer,firstFight)==2||fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer,firstFight)==3)continue;
                    }
                }
                out[(u16)count]=candidate;
                count++;
            }
        }
    }
    *(AiFightPokemonRecord*)firstFight = first;
    *(AiFightPokemonRecord*)secondFight = second;
    return count;
}

void fightTrainerAiSortFirstSelectPokemonAry(FIGHT_TRAINER *trainer, Hero *hero, Pokemon **out, u16 count, u16 aceCount) {
    u16 selected;
    AiFightPokemonRecord first, second;
    Pokemon *candidates[6];
    u8 flags[6];
    u16 i;
    s32 ai = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(trainer));
    u8 hasCombo = 0;
    FightPokemon *firstFight;
    u8 comboCount = 0;
    firstFight = fightTrainer_GetFightPokemonPtr(trainer, 0);
    if (firstFight) {
        FightPokemon *secondFight = fightTrainer_GetFightPokemonPtr(trainer, 1);
        if (secondFight) {
            first = *(AiFightPokemonRecord*)firstFight;
            second = *(AiFightPokemonRecord*)secondFight;
            for (i = 0; i < count; i++) out[i] = 0;
            selected = 0;
            for (i = 0; i < 6; i++) flags[i] = 0;
            u8 order = fightTrainerAiDB_GetPokemonDataOrderAceBossFlag(ai);
            u16 limit = 1;
            if (order != 1) limit = aceCount;
            void *deck = getDeckTrainerObj__11DeckTrainerFUl(fightTrainer_GetFightTrainerDataId(trainer));
            for (i = 0; i < 4; i++) {
                if (getComboID__11DeckTrainerCFUc(deck, (u8)i) != 0) {
                    hasCombo = 1;
                    break;
                }
            }
            if (fightTrainerAiDB_GetPokemonSelectRandomFlag(ai) == 1) {
                while (1) {
                    if (selected >= count) break;
                    u32 available =
                        _fightTrainerAiSortFirstSelectPokemonArySubSelect__FP13FIGHT_TRAINERP4HeroPP7PokemonUsUcPP7Pokemon(
                            trainer, hero, out, (u8)count, 0, candidates);
                    if (!(u16)available) break;
                    out[selected] = candidates[(u16)(HSD_Rand() % (u16)available)];
                    fightPokemonCreate(trainer, firstFight, out[selected], fightFloorGetFightPokemonEntryCntInc(0));
                    flags[selected] = fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer, firstFight);
                    selected++;
                }
            } else {
                if (hasCombo == 1) {
                    u32 available =
                        _fightTrainerAiSortFirstSelectPokemonArySubSelect__FP13FIGHT_TRAINERP4HeroPP7PokemonUsUcPP7Pokemon(
                            trainer, hero, out, count, 0, candidates);
                    comboCount = fightTrainerAi_SelComboPartner(candidates, out, available, trainer);
                    selected = comboCount;
                }
                u16 aceIndex = 0;
                while (1) {
                    if (aceIndex >= limit) break;
                    u32 available =
                        _fightTrainerAiSortFirstSelectPokemonArySubSelect__FP13FIGHT_TRAINERP4HeroPP7PokemonUsUcPP7Pokemon(
                            trainer, hero, out, count, 1, candidates);
                    if (!(u16)available) break;
                    u16 randomIndex = HSD_Rand() % (u16)available;
                    out[selected] = candidates[randomIndex];
                    flags[selected] = 2;
                    selected++;
                    aceIndex++;
                }
                u16 bossIndex = 0;
                while (1) {
                    if (bossIndex >= limit) break;
                    u32 available =
                        _fightTrainerAiSortFirstSelectPokemonArySubSelect__FP13FIGHT_TRAINERP4HeroPP7PokemonUsUcPP7Pokemon(
                            trainer, hero, out, count, 2, candidates);
                    if (!(u16)available) break;
                    u16 randomIndex = HSD_Rand() % (u16)available;
                    out[selected] = candidates[randomIndex];
                    flags[selected] = 3;
                    selected++;
                    bossIndex++;
                }
                while (1) {
                    if (selected >= count) break;
                    u32 available =
                        _fightTrainerAiSortFirstSelectPokemonArySubSelect__FP13FIGHT_TRAINERP4HeroPP7PokemonUsUcPP7Pokemon(
                            trainer, hero, out, count, 3, candidates);
                    if (!(u16)available) break;
                    out[selected] = candidates[(u16)(HSD_Rand() % (u16)available)];
                    fightPokemonCreate(trainer, firstFight, out[selected], fightFloorGetFightPokemonEntryCntInc(0));
                    flags[selected] = fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer, firstFight);
                    selected++;
                }
                while (1) {
                    if (selected >= count) break;
                    u32 available =
                        _fightTrainerAiSortFirstSelectPokemonArySubSelect__FP13FIGHT_TRAINERP4HeroPP7PokemonUsUcPP7Pokemon(
                            trainer, hero, out, count, 0, candidates);
                    if (!(u16)available) break;
                    out[selected] = candidates[(u16)(HSD_Rand() % (u16)available)];
                    fightPokemonCreate(trainer, firstFight, out[selected], fightFloorGetFightPokemonEntryCntInc(0));
                    flags[selected] = fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer, firstFight);
                    if (flags[selected] == 2) flags[selected] = 3;
                    selected++;
                }
            }
            if (fightTrainerAiDB_GetPokemonSelectRandomFlag(ai) != 1) {
                if (fightTrainerAiDB_GetPokemonDataOrderOutFlag(ai) == 1) {
                    for (i = 0; i < count; i++) if (out[i]) {
                        for (u16 j = i + 1; j < count; j++) if (out[j]) {
                            u16 data = pokemon_GetFightTrainerPokemonDataId(out[i]);
                            u16 otherData = pokemon_GetFightTrainerPokemonDataId(out[j]);
                            if (data > otherData) {
                                Pokemon *old = out[i];
                                out[i] = out[j];
                                u8 flag = flags[i];
                                flags[i] = flags[j];
                                out[j] = old;
                                flags[j] = flag;
                            }
                        }
                    }
                } else {
                    for (i = comboCount; i < count; i++) if (out[i]) {
                        for (u16 j = i + 1; j < count; j++) {
                            if (out[j] && flags[i] != 2 && flags[j] == 2) {
                                Pokemon *old = out[i];
                                out[i] = out[j];
                                out[j] = old;
                                u8 flag = flags[i];
                                flags[i] = flags[j];
                                flags[j] = flag;
                            }
                        }
                    }
                }
            }
            *(AiFightPokemonRecord*)firstFight = first;
            *(AiFightPokemonRecord*)secondFight = second;
        }
    }
}

void fightAi_CreateAllWazaValid(FIGHT_TRAINER *trainer,FightOutPokemon **attackers,u8 attackerCount) {
    u16 damage[2][4][2];
    s16 slots[2][4];u16 moves[2][4];
    FightOutPokemon *enemies[2],*defense[2];
    s16 firstSlots[4],secondSlots[4];u16 firstMoves[4],secondMoves[4];
    u8 eligible[2][4];
    u16 totals[2][2],selectedMoves[2];
    u8 probability[2],result[2];
    if(trainer){
        fightAi_InitAllWazaValid();
        for(u8 i=0;i<2;i++){
            for(u8 j=0;j<4;j++){
                for(u8 k=0;k<2;k++){damage[i][j][k]=0;totals[i][k]=0;result[k]=0;}
                eligible[i][j]=0;slots[i][j]=0;moves[i][j]=0;
            }
            enemies[i]=0;probability[i]=0;selectedMoves[i]=0;defense[i]=0;
        }
        if(attackers[0])fightTrainerAiGetFightOutPokemonWazaDataIdAry(trainer,attackers[0],firstMoves,firstSlots,1);
        if(attackers[1])fightTrainerAiGetFightOutPokemonWazaDataIdAry(trainer,attackers[1],secondMoves,secondSlots,1);
        u16 enemyCount=fightFloorGetFightTrainerFightOutPokemonPtrAry(0,trainer,enemies,0,1);
        for(u8 i=0;i<2;i++)if(attackers[i]){
            for(u8 j=0;j<4;j++){
                if(i==0){moves[i][j]=firstMoves[j];slots[i][j]=firstSlots[j];}
                else{moves[i][j]=secondMoves[j];slots[i][j]=secondSlots[j];}
                if(moves[i][j]){
                    probability[i]=fightAi_WazaSuccessProbability(trainer,attackers[i],enemies,moves[i][j]);
                    for(u8 k=0;k<2;k++)if(enemies[k])damage[i][j][k]=fightTrainerAiWazaDoWazaDamageFunc(trainer,attackers[i],moves[i][j],enemies[k],0);
                }
            }
        }
        ai_allwaza_valid_work.count=attackerCount;
        AiWazaCandidate *table=ai_allwaza_valid_tbl;
        for(u8 first=0;first<4;first++){
        u8 second;u8 firstTarget;
        for(firstTarget=0;firstTarget<2;firstTarget++)for(second=0;second<4;second++)for(u8 secondTarget=0;secondTarget<2;secondTarget++){
            AiDirectHitFunction hit;u8 hitFirst;u8 hitSecond;
            totals[0][1]=0;totals[0][0]=0;totals[1][1]=0;totals[1][0]=0;selectedMoves[0]=0;selectedMoves[1]=0;
            if(attackers[0]&&moves[0][first]){
                eligible[0][first]=fightAi_CreateAllWazaValid_GetDefense(moves[0][first],firstTarget);
                switch(eligible[0][first]){
                case 0:totals[0][0]+=damage[0][first][0];defense[0]=enemies[0];break;
                case 1:totals[0][1]+=damage[0][first][1];defense[0]=enemies[1];break;
                case 2:totals[0][0]+=damage[0][first][0];totals[0][1]+=damage[0][first][1];defense[0]=enemies[0];break;
                case 3:defense[0]=enemies[0];break;
                case 4:defense[0]=attackers[0];break;
                case 5:defense[0]=enemies[HSD_Rand()%enemyCount];break;
                }
                if(eligible[0][first]==2){
                    hit=wazaDB_GetFightTrainerAiWazaHitFuncPtr(moves[0][first]);
                    hitFirst=0;hitSecond=0;
                    if(enemies[0]&&hit(trainer,attackers[0],moves[0][first],enemies[0])==1&&fightTrainerAiWazaDoWazaHitFunc(trainer,attackers[0],moves[0][first],enemies[0])==1)hitFirst=1;
                    if(enemies[1]&&hit(trainer,attackers[0],moves[0][first],enemies[1])==1&&fightTrainerAiWazaDoWazaHitFunc(trainer,attackers[0],moves[0][first],enemies[1])==1)hitSecond=1;
                    if(hitFirst==1||hitSecond==1)selectedMoves[0]=moves[0][first];else selectedMoves[0]=0;
                }else{
                    AiDirectHitFunction hit=wazaDB_GetFightTrainerAiWazaHitFuncPtr(moves[0][first]);
                    if(defense[0]&&hit(trainer,attackers[0],moves[0][first],defense[0])==1&&fightTrainerAiWazaDoWazaHitFunc(trainer,attackers[0],moves[0][first],defense[0])==1)selectedMoves[0]=moves[0][first];else selectedMoves[0]=0;
                }
            }
            if(attackers[1]&&moves[1][second]){
                eligible[1][second]=fightAi_CreateAllWazaValid_GetDefense(moves[1][second],secondTarget);
                switch(eligible[1][second]){
                case 0:totals[1][0]+=damage[1][second][0];defense[1]=enemies[0];break;
                case 1:totals[1][1]+=damage[1][second][1];defense[1]=enemies[1];break;
                case 3:defense[1]=enemies[0];break;
                case 4:defense[1]=attackers[1];break;
                case 2:totals[1][0]+=damage[1][second][0];totals[1][1]+=damage[1][second][1];defense[1]=enemies[1];break;
                case 5:defense[1]=enemies[HSD_Rand()%enemyCount];break;
                }
                if(eligible[1][second]==2){
                    hit=wazaDB_GetFightTrainerAiWazaHitFuncPtr(moves[1][second]);
                    hitFirst=0;hitSecond=0;
                    if(enemies[0]&&hit(trainer,attackers[1],moves[1][second],enemies[0])==1&&fightTrainerAiWazaDoWazaHitFunc(trainer,attackers[1],moves[1][second],enemies[0])==1)hitFirst=1;
                    if(enemies[1]&&hit(trainer,attackers[1],moves[1][second],enemies[1])==1&&fightTrainerAiWazaDoWazaHitFunc(trainer,attackers[1],moves[1][second],enemies[1])==1)hitSecond=1;
                    if(hitFirst==1||hitSecond==1)selectedMoves[1]=moves[1][second];else selectedMoves[1]=0;
                }else{
                    AiDirectHitFunction hit=wazaDB_GetFightTrainerAiWazaHitFuncPtr(moves[1][second]);
                    if(defense[1]&&hit(trainer,attackers[1],moves[1][second],defense[1])==1&&fightTrainerAiWazaDoWazaHitFunc(trainer,attackers[1],moves[1][second],defense[1])==1)selectedMoves[1]=moves[1][second];else selectedMoves[1]=0;
                }
            }
            u8 combination=((u8 (*)(FightOutPokemon **, u16 *, u8 *))fightAi_GetWazaCombValue)(enemies,&totals[0][0],probability);
            result[0]=((u8(*)(FIGHT_TRAINER*,FightOutPokemon*,u16,u16,u16))fightAi_AttackResult)(trainer,enemies[0],selectedMoves[0],selectedMoves[1],totals[0][0]+totals[1][0]);
            u8 secondResult=((u8(*)(FIGHT_TRAINER*,FightOutPokemon*,u16,u16,u16))fightAi_AttackResult)(trainer,enemies[1],selectedMoves[0],selectedMoves[1],totals[0][1]+totals[1][1]);
            s16 index=firstTarget*8+first*16+second*2+secondTarget;
            FightOutPokemon *firstAttacker=attackers[0];
            table[index].attackers[0]=firstAttacker;table[index].attackers[1]=attackers[1];table[index].defenders[0]=defense[0];table[index].defenders[1]=defense[1];
            table[index].moves[0]=selectedMoves[0];table[index].moves[1]=selectedMoves[1];table[index].slots[0]=slots[0][first];table[index].slots[1]=slots[1][second];
            table[index].eligible[0]=eligible[0][first];table[index].eligible[1]=eligible[1][second];table[index].probability[0]=probability[0];table[index].probability[1]=probability[1];table[index].combination=combination;
            table[index].damage[0][0]=totals[0][0];table[index].damage[0][1]=totals[0][1];table[index].damage[1][0]=totals[1][0];table[index].damage[1][1]=totals[1][1];table[index].result[0]=result[0];result[1]=secondResult;table[index].result[1]=secondResult;
        }}
    }
}

void fightAi_CheckDoFightActionStroke(FIGHT_TRAINER *trainer) {
    const u8 *combination;
    AiWazaCandidate *entry;
    u8 probability;
    AiWazaCandidate *other;
    u8 j;
    u8 i;
    u8 row;

    u8 bestScore = 0;
    u32 fightType = fightFloor_GetFightType(0);
    u8 actionCount = 0;
    if (trainer) {
        u8 stroke = fightTrainerAiDB_GetStrokeValue(
            fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(trainer)));
        if (stroke) {
            AiWazaCandidate best;
            fightAi_InitAllWazaValidSub(&best);
            for (row = 0; row < 63; row++) {
                j = row + 1;
                entry = &ai_allwaza_valid_tbl[row];
                combination = &entry->combination;
                for (; j < 64; j++) {
                    other = &ai_allwaza_valid_tbl[j];
                    if (*combination < other->combination) {
                        fightAi_CopyAllWazaValidTable(&best, entry);
                        fightAi_CopyAllWazaValidTable(entry, other);
                        fightAi_CopyAllWazaValidTable(other, &best);
                    }
                }
            }

            fightAi_InitAllWazaValidSub(&best);
            for (i = 0; i < 64; i++) {
                u8 present = 0;
                probability = 0;
                entry = &ai_allwaza_valid_tbl[i];
                for (j = 0; j < 2; j++) {
                    if (entry->attackers[j]) {
                        present++;
                        probability += entry->probability[j];
                    }
                }
                if (present == ai_allwaza_valid_work.count) {
                    probability = (s32)probability / (s32)ai_allwaza_valid_work.count;
                }
                FightActionBuff *first = fightOutPokemon_GetFightActionBuffPtr(entry->attackers[0]);
                if (first) {
                    FightActionBuff *second = fightOutPokemon_GetFightActionBuffPtr(entry->attackers[1]);
                    if (second &&
                        fightActionCheckValid(first) != 1 &&
                        fightActionCheckValid(second) != 1 &&
                        entry->result[0] == 3 &&
                        entry->result[1] == 3 &&
                        _fightAi_CheckDoFightActionStrokeCheckIgnoreWaza__FUs(entry->moves[0]) == 0 &&
                        _fightAi_CheckDoFightActionStrokeCheckIgnoreWaza__FUs(entry->moves[1]) == 0) {
                        s32 total = probability + stroke;
                        if (total >= 100 && bestScore < total) {
                            fightAi_CopyAllWazaValidTable(&best, entry);
                            bestScore = total;
                        }
                    }
                }
            }
            if (best.attackers[0] && best.moves[0] && best.moves[0] != 0x176 && best.moves[0] != 0x163) {
                FightOutPokemon *target;
                switch (best.eligible[0]) {
                case 0:
                    target = fightTargetGetPtr(0xF, best.attackers[0], fightType);
                    break;
                case 1:
                    target = fightTargetGetPtr(0x10, best.attackers[0], fightType);
                    break;
                default:
                    target = fightTargetGetPtr(0xF, best.attackers[0], fightType);
                    break;
                }
                u32 relative = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(target, fightType);
                fightOutPokemonCreateFightActionAttackWaza(best.attackers[0], 0, 0x13, 0, fight_action_data_waza,
                                                          best.moves[0], relative, best.slots[0], 0);
                actionCount++;
            }
            if (best.attackers[1] && best.moves[1] && best.moves[1] != 0x176 && best.moves[1] != 0x163) {
                FightOutPokemon *target;
                switch (best.eligible[1]) {
                case 0:
                    target = fightTargetGetPtr(0xF, best.attackers[1], fightType);
                    break;
                case 1:
                    target = fightTargetGetPtr(0x10, best.attackers[1], fightType);
                    break;
                default:
                    target = fightTargetGetPtr(0xF, best.attackers[1], fightType);
                    break;
                }
                u32 relative = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(target, fightType);
                fightOutPokemonCreateFightActionAttackWaza(best.attackers[1], 0, 0x13, 0, fight_action_data_waza,
                                                          best.moves[1], relative, best.slots[1], 0);
                actionCount++;
            }

            if (actionCount == 0) {
                fightAi_InitAllWazaValidSub(&best);
                actionCount = 0;
                for (i = 0; i < 64; i++) {
                    u8 present = 0;
                    probability = 0;
                    entry = &ai_allwaza_valid_tbl[i];
                    for (j = 0; j < 2; j++) {
                        if (entry->attackers[j]) {
                            present++;
                            probability += entry->probability[j];
                        }
                    }
                    if (present == ai_allwaza_valid_work.count) {
                        probability = (s32)probability / (s32)ai_allwaza_valid_work.count;
                    }
                    FightActionBuff *first = fightOutPokemon_GetFightActionBuffPtr(entry->attackers[0]);
                    if (first) {
                        FightActionBuff *second = fightOutPokemon_GetFightActionBuffPtr(entry->attackers[1]);
                        if (second &&
                            fightActionCheckValid(first) != 1 &&
                            fightActionCheckValid(second) != 1 &&
                            (entry->result[0] == 3 || entry->result[1] == 3) &&
                            _fightAi_CheckDoFightActionStrokeCheckIgnoreWaza__FUs(entry->moves[0]) == 0 &&
                            _fightAi_CheckDoFightActionStrokeCheckIgnoreWaza__FUs(entry->moves[1]) == 0 &&
                            probability + stroke >= 100) {
                            fightAi_CopyAllWazaValidTable(&best, entry);
                            if (best.attackers[0] && best.moves[0] && best.moves[0] != 0x176 && best.moves[0] != 0x163) {
                                FightOutPokemon *target;
                                switch (best.eligible[0]) {
                                case 0:
                                    target = fightTargetGetPtr(0xF, best.attackers[0], fightType);
                                    break;
                                case 1:
                                    target = fightTargetGetPtr(0x10, best.attackers[0], fightType);
                                    break;
                                default:
                                    target = fightTargetGetPtr(0xF, best.attackers[0], fightType);
                                    break;
                                }
                                u32 relative = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(target, fightType);
                                fightOutPokemonCreateFightActionAttackWaza(best.attackers[0], 0, 0x13, 0, fight_action_data_waza,
                                                                          best.moves[0], relative, best.slots[0], 0);
                                actionCount++;
                            }
                            if (best.attackers[1] && best.moves[1] && best.moves[1] != 0x176 && best.moves[1] != 0x163) {
                                FightOutPokemon *target;
                                switch (best.eligible[1]) {
                                case 0:
                                    target = fightTargetGetPtr(0xF, best.attackers[1], fightType);
                                    break;
                                case 1:
                                    target = fightTargetGetPtr(0x10, best.attackers[1], fightType);
                                    break;
                                default:
                                    target = fightTargetGetPtr(0xF, best.attackers[1], fightType);
                                    break;
                                }
                                u32 relative = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(target, fightType);
                                fightOutPokemonCreateFightActionAttackWaza(best.attackers[1], 0, 0x13, 0, fight_action_data_waza,
                                                                          best.moves[1], relative, best.slots[1], 0);
                                actionCount++;
                            }
                            break;
                        }
                    }
                }
                // Retail tests the fallback count even though both paths return.
                if (actionCount == 0) return;
            }
        }
    }
}

u8 pokemon_GetComboPartner(Pokemon*,u8,u8);
static inline u32 isPokemonComboPartner(Pokemon *pokemon,u8 slot,u8 side) {
    return pokemon_GetComboPartner(pokemon,slot,side)!=0;
}
#pragma push
#pragma opt_propagation off
#pragma opt_dead_assignments off
u8 fightTrainerAi_SelComboPartner(Pokemon **candidates, Pokemon **out, u8 count, FIGHT_TRAINER *trainer) {
    FightComboId *combo;
    u8 inverted;
    u16 id;
    u8 j;
    u8 firstCount;
    u8 secondCount;
    u8 singleCount;
    u8 order[4] = {0, 1, 2, 3};
    // Each of the six candidates can qualify on both sides of a single selection.
    u8 single[12], first[6], second[6];
    void *deck = getDeckTrainerObj__11DeckTrainerFUl(fightTrainer_GetFightTrainerDataId(trainer));
    u8 outCount = fightFloor_GetFightTypeFightoutPokemonNum(0);
    u8 i;
    for (i = 0; i < 20; i++) {
        s32 a = (u16)HSD_Rand();
        s32 b = (u16)HSD_Rand();
        u8 x = a % 4, y = b % 4, tmp = order[x];
        order[x] = order[y];
        order[y] = tmp;
    }

    u8 selected = 0;
    u8 slot;
    for (slot = 0; slot < 4; slot++) {
        id = getComboID__11DeckTrainerCFUc(deck, order[slot]);
        if (id) {
            combo = &comboid[id];
            inverted = combo->inverted;
            if (combo->count == 2) {
                if (outCount == 1) continue;
                firstCount = 0;
                for (j = 0; j < count; j++) {
                    if ((u8)isPokemonComboPartner(candidates[j], order[slot], 1) != 0) first[firstCount++] = j;
                }
                secondCount = 0;
                for (j = 0; j < count; j++) {
                    u32 partner = (u8)isPokemonComboPartner(candidates[j], order[slot], 0);
                    if (inverted == 0) {
                        if (partner) {
                            second[secondCount] = j;
                            secondCount++;
                        }
                    } else {
                        // Retail branches past the insertion when an inverted match is excluded.
                        if (partner == 1) {
                            partner = 0;
                        } else {
                            second[secondCount++] = j;
                        }
                    }
                }
                if (firstCount && secondCount) {
                    u8 attempts = 0, x, y;
                    do {
                        x = HSD_Rand() % firstCount;
                        y = HSD_Rand() % secondCount;
                        attempts++;
                    } while (attempts <= 100 && first[x] == second[y]);
                    if (inverted == 1) {
                        u8 valid = 1;
                        if (valid == 1) {
                            u8 current = selected;
                            out[current] = candidates[first[x]];
                            out[(u8)(current + 1)] = candidates[second[y]];
                            selected = current + 2;
                            return selected;
                        }
                    } else {
                        u8 current = selected;
                        out[current] = candidates[first[x]];
                        out[(u8)(current + 1)] = candidates[second[y]];
                        selected = current + 2;
                        return selected;
                    }
                }
            }
            if (combo->count == 1) {
                singleCount = 0;
                for (j = 0; j < count; j++) {
                    if ((u8)isPokemonComboPartner(candidates[j], order[slot], 1) != 0) single[singleCount++] = j;
                }
                for (j = 0; j < count; j++) {
                    if ((u8)isPokemonComboPartner(candidates[j], order[slot], 0) != 0) single[singleCount++] = j;
                }
                if (singleCount) {
                    out[selected++] = candidates[single[(u8)(HSD_Rand() % singleCount)]];
                    if (selected >= outCount) return selected;
                }
            }
        }
    }
    return selected;
}
#pragma pop

#ifdef __cplusplus
}
#endif
