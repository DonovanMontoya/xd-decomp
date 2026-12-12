#include <game/pxdvs/app/fight/fightMenuMessage.hpp>
#include <game/pxdvs/app/fight/fightPokemonDarkEffects.hpp>
#include <game/pxdvs/app/fight/fightSeq/fightSeqDamage.hpp>
#include <game/pxdvs/app/fight/fightSeq/fightSeq.hpp>
#define FIGHT_POKEMON_MENUS_NO_PROTOTYPES
#include <game/pxdvs/app/fight/fightPokemonMenus.hpp>
#undef FIGHT_POKEMON_MENUS_NO_PROTOTYPES
#undef NULL
#define NULL 0

extern "C" {
typedef struct FIGHT_TRAINER FIGHT_TRAINER; typedef FIGHT_TRAINER FightTrainer;
typedef struct FightOutPokemon FightOutPokemon;
typedef struct FightPokemon FightPokemon;
typedef struct FightSide FightSide;
typedef struct FightTarget FightTarget;
typedef struct FightWaza FightWaza;
typedef struct Hero Hero;
typedef struct HeroPokemonGetParam HeroPokemonGetParam;
typedef struct Pokemon Pokemon;
typedef struct WazaSequence WazaSequence;
void Sequence_Free(void*);
void Sequence_GetPosition(void*,f32*);
void Sequence_GetRotation(void*,f32*);
void battleGridBackupModelVisibilityFlags();
void battleGridResetModelVisibilityFlags();
void battleGridRestoreModelVisibilityFlags();
FIGHT_TRAINER *fightFloorGetGcHeroFightTrainerPtr(void*);
u16 fightFloor_GetEncountDataId(void*);
u8 fightFloor_GetFightKindDoHizukiMiyaburiFlag(void*);
FightPokemon *fightOutPokemon_GetFightPokemonPtr(FightOutPokemon*);
u8 fightPokemon_GetDarkOutFlag(FightPokemon*);
void fightPokemon_SetDarkOutFlag(FightPokemon*,u8);
u16 fightTrainer_GetFightTrainerDataId(FIGHT_TRAINER*);
void *fightTrainer_GetSequencePtr(FIGHT_TRAINER*);
Hero *savedataGetStatus(void*,u32);
u8 getHeroStyle__4HeroCFv(Hero*);
void pokemonAddDpFormPokemonDpFilterId(Pokemon*,u16,u16);
char * GSmsgGetGSchar(u32);
void GSthreadSwitch();
u16 HSD_Rand(void);
WazaSequence* Sequence_GetWaza(void*, u16, u32);
void * Sequence_LoadTrainer(u8);
void Sequence_LoadWaza(void*, u16, u32, u8);
void Sequence_SetPosition(void *,f32 *);
void Sequence_SetRotation(void *,f32 *);
void Sequence_SetVisibility(u32, s32);
void WazaSequence_Free(WazaSequence*);
u8 WazaSequence_IsActive(WazaSequence*);
void WazaSequence_Start(WazaSequence*, u32);
void battleGridStoreModelVisibilityFlags();
u32 fightAbicntDoKakeWaru(u16, u32);
void fightAi_FixedActIrekaeInit(u8 *);
u16 fightFloorCheckFightOutPokemonPtrAryJoutaiDataId(void *, s32);
u16 fightFloorCheckFightOutPokemonPtrAryPokemonTokuseiDataId(void *,u16,u8,FightOutPokemon *);
u8 fightFloorCheckHuuinWazaFightOutPokemon(void*, FightOutPokemon*, u32);
u8 fightFloorCheckWriteJoutaiDataId(void *, s32);
void fightFloorCreateFightOutPokemonPtrAry(void *);
FightOutPokemon * fightFloorGetFightOutPokemonPtrRandom(void *,u8,u8,FightOutPokemon *);
FightTrainer* fightFloorGetFightOutPokemonPtrToFightTrainerPtr(void*, FightOutPokemon*);
void * fightFloorGetFightOutPokemonPtrToHeroPtr(void *,FightOutPokemon *);
FIGHT_TRAINER * fightFloorGetFightPokemonPtrToFightTrainerPtr(void *, FightPokemon *);
s8 fightFloorGetKaisuuJoutaiDataId(void *, s32);
s8 fightFloorGetNowKaisuuJoutaiDataId(void *, s32);
u32 fightFloorGetNowTenkouDataId(void *, u8);
u16 fightFloorGetValidFightOutPokemonCount(void *,u8,FightOutPokemon *,u8);
FightSide * fightFloorGetValidFightSidePtr(void *,u8);
void fightFloorInitJoutaiDataId(void *, s32);
u8 fightFloorIsJoutaiDataId(void *, s32);
void fightFloorLoopValidFightOutPokemon(void *,s32 (*)(void *,u16,void *),void *,u8);
void fightFloorSetNowKaisuuJoutaiDataId(void *, s32, s32);
void fightFloorSortFightOutPokemonPtrAry(void *, s32);
void fightFloorWriteJoutaiDataId(void *, s32, s32);
FightOutPokemon * fightFloor_GetAttackPokemonPtr(void *);
u8 fightFloor_GetFightKindDarkpokemonHypermodeFlag(void *);
u32 fightFloor_GetFightKindDoBadgeCheckFlag(void *);
s32 fightFloor_GetFightKindDoItemSoubiTokukoutokubouupFlag(void *);
u16 fightFloor_GetFightSideFightOutPokemonSideMax(void *);
u32 fightFloor_GetFightType(void*);
s32 fightFloor_SetAppointItemDataId(void *, u16);
void fightFloor_SetAppointPokemonPtr(void *,FightOutPokemon *);
void fightFloor_SetAttackPokemonPtr(void *, u8 *);
void fightFloor_SetDefPokemonAndAtkFightWazaTargetId(void *,FightOutPokemon *);
void fightFloor_SetDefensePokemonPtr(void *, u8 *);
void fightFloor_SetItemPokemonPtr(void *,FightOutPokemon *);
void fightFloor_SetKizetuPokemonPtr(void *,FightOutPokemon *);
void fightFloor_SetTuikakoukaPokemonPtr(void *,FightOutPokemon *);
u16 fightGetFightResultId();
void fightMainAllCamera(u32, u32);
void fightMainSetAllDispFlag(s32);
void fightMenuCloseMsg();
void fightMenuFightOutPokemonCloseStatusMenu(FightOutPokemon*, u8, u32);
void fightMenuFightOutPokemonCloseStatusMenuAnotherMine(s32, FightOutPokemon*, u8, u32, u32);
void fightMenuFightOutPokemonOpenStatusMenu(FightOutPokemon*, u8, u32);
void fightMenuFightOutPokemonRenewStatusMenu(FightOutPokemon*, u8, u32);
void fightMsgctrlSetValue(u32,u32);
u8 fightOutPokemonCheckFightOut(FightOutPokemon *);
u8 fightOutPokemonCheckNoAttackFlag(FightOutPokemon *);
u8 fightOutPokemonCheckWriteJoutaiDataId(FightOutPokemon*, u16);
void fightOutPokemonCopyAllAbiCnt(FightOutPokemon*, FightOutPokemon*);
void fightOutPokemonCopyJoutaiDataId(FightOutPokemon*, FightOutPokemon*, u16);
u32 fightOutPokemonGetBuffJoutaiDataId(FightOutPokemon *,u16);
u32 fightOutPokemonGetCountAsJoutaiDataId(FightOutPokemon*, u16);
u16 fightOutPokemonGetIdBuffJoutaiDataId(FightOutPokemon*, u16);
u32 fightOutPokemonGetKaisuuJoutaiDataId(FightOutPokemon*, u16);
char * fightOutPokemonGetNicknamePtr(FightOutPokemon *);
s8 fightOutPokemonGetNowKaisuuJoutaiDataId(FightOutPokemon *,u16);
Pokemon* fightOutPokemonGetPokemonPtr(FightOutPokemon*);
u8 fightOutPokemonGetSex(FightOutPokemon *);
u16 fightOutPokemonGetSoubiItemDataId(FightOutPokemon *);
u32 fightOutPokemonGetSoubiItemSoubiDataId(FightOutPokemon*);
s8 fightOutPokemonGetTasteLike(FightOutPokemon *, u16);
u16 fightOutPokemonGetTokuseiDataId(FightOutPokemon *);
u32 fightOutPokemonGetUserFightTargetIdJoutaiDataId(FightOutPokemon*, u16);
u16 fightOutPokemonGetWazaZokuseiDataId(FightOutPokemon *);
void fightOutPokemonInitFightPokemonEnemyAry(FightOutPokemon *, u8 *);
void fightOutPokemonInitJoutaiDataId(FightOutPokemon*, u16);
void fightOutPokemonInitJoutaiKeep(FightOutPokemon*);
u8 fightOutPokemonIsAlly(FightOutPokemon *,FightOutPokemon *);
u8 fightOutPokemonIsGcHeroFightOutPokemon(FightOutPokemon*);
u8 fightOutPokemonIsHpMantan(FightOutPokemon *);
u8 fightOutPokemonIsJoutaiDataId(FightOutPokemon*, u16);
u8 fightOutPokemonIsJoutaiNormal(FightOutPokemon *);
u8 fightOutPokemonIsNokoriHpFollowing(FightOutPokemon *, u16);
u8 fightOutPokemonIsUseHensinBuff(FightOutPokemon *);
u8 fightOutPokemonIsZokuseiDataId(FightOutPokemon *, u16);
u16 fightOutPokemonMaxHpWaruValue(FightOutPokemon *,u16);
void fightOutPokemonResetSeqStatus(FightOutPokemon*, u16);
void fightOutPokemonSetHensinFightPokemonStatusId(FightOutPokemon*, u16, u8);
void fightOutPokemonSetHensinPokemonStatusId(FightOutPokemon *,u16,s8,s32);
void fightOutPokemonSetNowKaisuuJoutaiDataId(FightOutPokemon*, u16, s8);
void fightOutPokemonSetOumuWazaDataId(FightOutPokemon *,FightOutPokemon *,u16);
void fightOutPokemonSetTokuseiDataId(FightOutPokemon *, u16);
void fightOutPokemonSetZokuseiDataId(FightOutPokemon *, u8, u16);
void fightOutPokemonWriteJoutaiDataId(FightOutPokemon*, u16, u16);
u8 fightOutPokemon_GetAbicntPhyAtk(FightOutPokemon*);
u8 fightOutPokemon_GetAbicntPhyDef(FightOutPokemon*);
u8 fightOutPokemon_GetAbicntSpeAtk(FightOutPokemon*);
u8 fightOutPokemon_GetAbicntSpeDef(FightOutPokemon*);
u8 fightOutPokemon_GetDoIkakuFlag(FightOutPokemon*);
u8 fightOutPokemon_GetDoTraceFlag(FightOutPokemon*);
FightWaza* fightOutPokemon_GetFightWazaPtr(FightOutPokemon*);
u16 fightOutPokemon_GetFightoutTurnCount(FightOutPokemon*);
u16 fightOutPokemon_GetGamanDamageTargetId(FightOutPokemon*);
int fightOutPokemon_GetGamanDamageValue(FightOutPokemon*);
s32 fightOutPokemon_GetKaigaraDamageValue(FightOutPokemon*);
u8 fightOutPokemon_GetKizetuFlag(FightOutPokemon*);
u8 fightOutPokemon_GetKonranMyselfAttackFlag(FightOutPokemon*);
FightPokemon* fightOutPokemon_GetMotoFightPokemonPtr(FightOutPokemon*);
u16 fightOutPokemon_GetMotoWazaDataId(FightOutPokemon*);
int fightOutPokemon_GetMyselfDamageAtkValue(FightOutPokemon*);
int fightOutPokemon_GetMyselfDamageSpeValue(FightOutPokemon*);
u8 fightOutPokemon_GetNamakeFlag(FightOutPokemon*);
u8 fightOutPokemon_GetPassPpdecFlag(FightOutPokemon*);
void* fightOutPokemon_GetSequencePtr(FightOutPokemon*);
u16 fightOutPokemon_GetUseWazaDataId(FightOutPokemon*);
void fightOutPokemon_SetChouhatsuNoAttackFlag(FightOutPokemon*, u8);
void fightOutPokemon_SetComboFuncId(FightOutPokemon*, u8);
void fightOutPokemon_SetDoIkakuFlag(FightOutPokemon*, u8);
void fightOutPokemon_SetDoTraceFlag(FightOutPokemon*, u8);
void fightOutPokemon_SetHirumuNoAttackFlag(FightOutPokemon*, u8);
void fightOutPokemon_SetHuuinNoAttackFlag(FightOutPokemon*, u8);
void fightOutPokemon_SetKaigaraDamageValue(FightOutPokemon*, s32);
void fightOutPokemon_SetKanashibariNoAttackFlag(FightOutPokemon*, u8);
void fightOutPokemon_SetKonranMyselfAttackFlag(FightOutPokemon*, u8);
void fightOutPokemon_SetMahiNoAttackFlag(FightOutPokemon*, u8);
void fightOutPokemon_SetMeroMeroNoAttackFlag(FightOutPokemon*, u8);
void fightOutPokemon_SetNamakeFlag(FightOutPokemon*, u32);
void fightOutPokemon_SetOumuWazaAllyDataId(FightOutPokemon*, u16);
Pokemon* fightPokemonGetPokemonPtr(FightPokemon*);
Pokemon* fightPokemon_GetPokemonBuffPtr(FightPokemon*);
u16 fightSeqCondChgActTypeToPokemonStatusId(u8);
void fightSeqExec(void *,u8 *,void *);
void fightSeqPpdecMonomane(FightOutPokemon *,u8,s32);
u8 fightSeqRegulationOverTwoCheck(u16, FightOutPokemon *);
u8 fightSeqSawaguCheck(u8 *);
FightOutPokemon * fightSeqSelectDefensePokemonPtr(FightOutPokemon *, u16, u8, void *, u8, u8, s16);
void fightSeqTuikaAct(u8,u8);
s8 fightSideGetKaisuuJoutaiDataId(u8 *, s32);
s8 fightSideGetNowKaisuuJoutaiDataId(u8 *, s32);
void fightSideInitJoutaiDataId(u8 *, s32);
u8 fightSideIsJoutaiDataId(FightSide *, u16);
void fightSideSetNowKaisuuJoutaiDataId(u8 *, s32, s32);
FightOutPokemon * fightTargetGetPtr(u16,FightOutPokemon *,u16);
void * fightTargetGetPtrAsNowFightType(u8, FightOutPokemon *);
FightOutPokemon* fightTargetGetRelativeHostSideFightTargetIdToTragetPtr(u32, u16);
u16 fightTargetGetTragetPtrToRelativeHostSideFightTargetId(FightOutPokemon*, u16);
Hero * fightTrainer_GetHeroPtr(FIGHT_TRAINER *);
void fightTrainer_SetOkaneBai(FIGHT_TRAINER *, s32);
u8 fightWazaCheckWriteJoutaiDataId(FightWaza*, u16);
void fightWazaCreate(void *, s32, u16, u16, s32);
u8 fightWazaIsHit(FightWaza*);
void fightWazaSetUseWazaStatus(void *, s32);
void fightWazaWriteJoutaiDataId(FightWaza*, u16, u32);
u8 fightWaza_GetCritical(FightWaza*);
u32 fightWaza_GetDamage(FightWaza*);
void fightWaza_SetDamage(FightWaza*, u32);
u8 figthOutPokemonGetLevel(FightOutPokemon *);
u16 figthOutPokemonGetPokemonDataId(FightOutPokemon *);
u32 figthOutPokemonGetSoubiItemBuff(FightOutPokemon*);
u32 heroGetStatus(Hero*, u32, u32);
u32 joutaiDataBiosGetName(u16);
u8 pokemonDB_GetTokuseiDataId(u16, u8);
u32 pokemonGetDarkPokemonHyperJoutaiKakuritu(Pokemon*);
u32 pokemonGetJoutaiMsgId(Pokemon *);
u16 pokemonGetSoubiItemBuff(Pokemon*);
u16 pokemonGetSoubiItemSoubiDataId(Pokemon*);
s32 pokemonGetStatus(Pokemon *,u32,u16,u16);
void pokemonInitJoutai(Pokemon *);
u8 pokemonIsDarkPokemon(Pokemon *);
u8 pokemonIsJoutaiNormal(Pokemon *);
s8 pokemonSearchWazaDataId(Pokemon *, u16);
void pokemonSetStatus(Pokemon *,u32,u16,u16,u32);
u32 pokemonTokuseiDataBiosGetName(void *);
void * pokemonTokuseiDataBiosGetPtr(u16);
u8 pokemonWazaCheckValid(Pokemon*, u16);
u8 pokemonWazaGetMaxPP(Pokemon *, u16);
u16 pokemon_GetHp(Pokemon *);
u16 pokemon_GetMaxHp(Pokemon*);
u16 pokemon_GetPhyAtk(Pokemon*);
u16 pokemon_GetPhyDef(Pokemon*);
u16 pokemon_GetPokemonDataId(Pokemon *);
u16 pokemon_GetPokemonWazaDataId(Pokemon *, u16);
u32 pokemon_GetPokemonWazaPp(Pokemon*, u16);
u16 pokemon_GetSpeAtk(Pokemon*);
u16 pokemon_GetSpeDef(Pokemon*);
u8 pokemon_GetTokuseiFlag(Pokemon *);
void pokemon_SetPokemonWazaPp(Pokemon *,u16,u32);
u32 tasteDataGetNigateMsgDataId(void *);
void * tasteDataGetPtr(u16);
u8 tenkouDataBiosGetSolarFlag(u8);
u8 wazaCheckDarkWaza(u16);
u8 wazaDB_GetBouon(u16);
u8 wazaDB_GetDageki(u16);
u32 wazaDB_GetIryoku(u16);
u32 wazaDB_GetName(u16);
u8 wazaDB_GetOujanosirusi(u16);
u8 wazaDB_GetRangeId(u16);
u16 wazaDB_GetSeqId(u16);
u8 wazaDB_GetZokuseiDataId(u16);
void wazaSequenceSysFreeAllWaza(void);
u8 waza_GetZokuseiKindData(u16);
u32 zokuseiBiosGetName(u16);
u8 zokuseiBiosGetWazaKind(u32);
s32 _SideConditionCheck2SubHorobinouta__FPvUsPv(void *arg0, u16 arg1, void *arg2);
s32 _SideConditionCheck2SubMiraiyoti__FPvUsPv(void *arg0, u16 arg1, void *arg2);
u8 _fightSeqCheckFightOutPokemonJoutaiUserFightTargetId__FP15FightOutPokemonP15FightOutPokemonUsUs(FightOutPokemon *arg0, FightOutPokemon *arg1, u16 arg2, u16 arg3);
s32 _fightSeqFightOutPokemonTokuseiCheckIkakuSub__FPvUsPv(void *arg0, u16 arg1, void *arg2);
s32 _fightSeqFightOutPokemonTokuseiCheckTenkiyaSub__FPvUsPv(void *arg0, u16 arg1, void *arg2);
s32 _fightSeqFightOutPokemonTokuseiCheckTraceSub__FPvUsPv(void *arg0, u16 arg1, void *arg2);
s32 _fightSeqFightOutPokemonTokuseiCheckWazaHitAfterAllSub__FPvUsPv(void *arg0, u16 arg1, void *arg2);
s32 _fightSeqFloorJoutaiCheckSubGetSeqFightOutPokemonPtr__FPvUsPv(void *arg0, u16 arg1, void *arg2);
s32 _fightSeqFloorJoutaiCheckSubNegaigoto__FPvUsPv(void *arg0, u16 arg1, void *arg2);
s32 _fightSeqGetExpCheckSubSoubiItemCheckTurn__FPvUsPv(void *arg0, u16 arg1, void *arg2);
s32 _fightSeqGetExpCheckSub__FPvUsPv(void *arg0, u16 arg1, void *arg2);
u8 _fightSeqInitFightOutPokemonJoutaiUserFightTargetId__FP15FightOutPokemonP15FightOutPokemonUsUs(FightOutPokemon *arg0, FightOutPokemon *arg1, u16 arg2, u16 arg3);
s32 _fightSeqIrekaeInitSub__FPvUsPv(void *arg0, u16 arg1, void *arg2);
s32 _fightSeqKizetuInitSub__FPvUsPv(void *arg0, u16 arg1, void *arg2);
s32 _fightSeqSideJoutaiCheckSubSawagu__FPvUsPv(void *arg0, u16 arg1, void *arg2);
s32 _fightSeqSideJoutaiCheckSub__FPvUsPv(void *arg0, u16 arg1, void *arg2);
u8 *_fightSeqSoubiItemCheckTurnSubAbiCntUp__FP15FightOutPokemonUclUcUcUc(FightOutPokemon *arg0, u8 arg1, s32 arg2, u8 arg3, u8 arg4, u8 arg5);
u8 *_fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(FightOutPokemon *arg0, u16 arg1, u8 *arg2);
u8 *_fightSeqSoubiItemCheckTurnSubTasteHpkaihuku__FP15FightOutPokemonUsUcUsUslP10FIGHT_WAZA(FightOutPokemon *arg0, u16 arg1, u8 arg2, u16 arg3, u16 arg4, s32 arg5, FightWaza *arg6);
s32 _fightSeqSoubiItemCheckWazaHitAfterAllSub__FPvUsPv(void *arg0, u16 arg1, void *arg2);
void fightSeqCheckSetHensinBuffToMotoFightPokemon(FightOutPokemon *arg0, u16 arg1);
void fightSeqCheckSetHensinBuffToMotoPokemon(FightOutPokemon *arg0, u16 arg1);
void fightSeqCheckZenmetu(void);
u8 fightSeqFightOutPokemonTokuseiCheckTenkiya(void);
u8 fightSeqTokuseiTenkiyaAct__FP15FightOutPokemon(FightOutPokemon *arg0);
s32 fightSeqWazaDamageCalc(FightOutPokemon *attacker, FightOutPokemon *defender, FightSide *side, u16 moveId, u16 powerOverride, s32 typeOverride);
u8 fightSeqAttackPokemonJoutaiCheck(void);
void fightSeqCheckSetHensinBuffToMotoPokemon2(FightOutPokemon *arg0, u16 arg1, s8 arg2, s32 arg3);
void fightSeqFightOutPokemonTokuseiCheckSinkuroAtk(FightOutPokemon *arg0, FightOutPokemon *arg1);
void fightSeqFightOutPokemonTokuseiCheckSinkuroDef(FightOutPokemon *arg0, FightOutPokemon *arg1);
u8 fightSeqFightOutPokemonTokuseiCheckWazaHit(FightOutPokemon *arg0, FightOutPokemon *arg1, u16 arg2);
u8 fightSeqFightOutPokemonTokuseiCheckWazaHitAfter(FightOutPokemon *arg0, FightOutPokemon *arg1);
void fightSeqFightOutPokemonTokuseiCheckWazaHitAfterAll(void);
u8 fightSeqFightOutPokemonTokuseiCheckWazaHitBefore(FightOutPokemon *arg0, FightOutPokemon *arg1);
void fightSeqKizetuInit(FightOutPokemon *arg0);
void fightSeqPressurePpdecCheck(FightOutPokemon *arg0, FightOutPokemon *arg1, u16 arg2);
u8 fightSeqSoubiItemCheckWazaHitAfter(FightOutPokemon *arg0, FightOutPokemon *arg1);
void fightSeqSoubiItemCheckWazaHitAfterAll(void);
void fightSeq_CallWazaSeq(u8 *arg0);
u8 *fightSeq_GetWazaSeqPtr_u8(u8 arg0);
void fightSeq_JumpWazaSeq(u8 *arg0);
void fightSeq_NextWazaSeq(u32 arg0);
u8 *fightSeq_GetWazaSeq(void);
void fightSeq_CallWazaSeqCustom(void *arg0, u8 *arg1, void *arg2);
u8 *fightSeq_GetWazaSeqAdr(u32 arg0);
void fightSeq_ClearUserWork(void);
void *fightEvtGetSequence(void);
void fightEvtSetSequence(void *arg0);
extern SeqServerWork ServerWork;
extern u8 *UserWork;
extern void *fight_seq_now_fight_action_ptr;
extern void *kureinSequencePtr;
extern u8 *TSUIKASeqTbl[];
extern const SeqItemTypePower SoubiItemWazaTypePowUpTbl[];
extern const u16 fight_seq_status_id[];
extern s32 ServerStatusFlag;
extern s32 fight_seq_gaman_damage;
extern u8 fight_seq_tuika_param;
extern u8 fightseq_attack_pokemon_joutai_check_buff;
extern u8 WAZA_AbareruEnd[];
extern u8 WAZA_AddNemuri2[];
extern u8 WAZA_Akumu[];
extern u8 WAZA_Amefuri[];
extern u8 WAZA_Amehurashi[];
extern u8 WAZA_Ameukezara[];
extern u8 WAZA_Bouon[];
extern u8 WAZA_Chouhatsu2[];
extern u8 WAZA_Dappi[];
extern u8 WAZA_Dokudoku[];
extern u8 WAZA_EncoreEnd[];
extern u8 WAZA_Gaman[];
extern u8 WAZA_GamanFaild[];
extern u8 WAZA_GamanOff[];
extern u8 WAZA_GetEXP[];
extern u8 WAZA_Handou[];
extern u8 WAZA_Hare[];
extern u8 WAZA_HareEnd[];
extern u8 WAZA_Hensyoku[];
extern u8 WAZA_Hideri[];
extern u8 WAZA_Hirumu[];
extern u8 WAZA_Honoonokarada[];
extern u8 WAZA_Horobinouta[];
extern u8 WAZA_Horobinoutaing[];
extern u8 WAZA_Huuin[];
extern u8 WAZA_Ikaku[];
extern u8 WAZA_IkakuAct[];
extern u8 WAZA_ItemAbiKaifuku[];
extern u8 WAZA_ItemAbiKaifuku2[];
extern u8 WAZA_ItemCondUp[];
extern u8 WAZA_ItemCriticalUp[];
extern u8 WAZA_ItemHPKaifuku[];
extern u8 WAZA_ItemHPKaifukuEveryTurn[];
extern u8 WAZA_ItemHPKaifukuEveryTurn2[];
extern u8 WAZA_ItemHPKaifukuKonran[];
extern u8 WAZA_ItemNoDoku[];
extern u8 WAZA_ItemNoDoku2[];
extern u8 WAZA_ItemNoJoutaiijou[];
extern u8 WAZA_ItemNoJoutaiijou2[];
extern u8 WAZA_ItemNoKonran[];
extern u8 WAZA_ItemNoKonran2[];
extern u8 WAZA_ItemNoKoori[];
extern u8 WAZA_ItemNoKoori2[];
extern u8 WAZA_ItemNoMahi[];
extern u8 WAZA_ItemNoMahi2[];
extern u8 WAZA_ItemNoNemuri[];
extern u8 WAZA_ItemNoNemuri2[];
extern u8 WAZA_ItemNoYakedo[];
extern u8 WAZA_ItemNoYakedo2[];
extern u8 WAZA_ItemPPKaifuku[];
extern u8 WAZA_Kanashibari[];
extern u8 WAZA_KanashibariEnd[];
extern u8 WAZA_Kasokusouti[];
extern u8 WAZA_Konran[];
extern u8 WAZA_KonranEnd[];
extern u8 WAZA_Koori[];
extern u8 WAZA_Mahi[];
extern u8 WAZA_Melt[];
extern u8 WAZA_Meromero[];
extern u8 WAZA_MeromeroBody[];
extern u8 WAZA_MeromeroNext[];
extern u8 WAZA_Mezame[];
extern u8 WAZA_Miraiyochi[];
extern u8 WAZA_Moraibi[];
extern u8 WAZA_MoraibiPPDec[];
extern u8 WAZA_NOKaifuku[];
extern u8 WAZA_NOKaifukuPPDec[];
extern u8 WAZA_Namakeru[];
extern u8 WAZA_Negaigoto[];
extern u8 WAZA_Nemuru[];
extern u8 WAZA_Newoharu[];
extern u8 WAZA_Noroi[];
extern u8 WAZA_Null[];
extern u8 WAZA_ReflecEnd[];
extern u8 WAZA_Revers[];
extern u8 WAZA_Samehada[];
extern u8 WAZA_Sawagu[];
extern u8 WAZA_SawaguMezame[];
extern u8 WAZA_Shime[];
extern u8 WAZA_ShimeEnd[];
extern u8 WAZA_ShinpiEnd[];
extern u8 WAZA_Sinkuro[];
extern u8 WAZA_SpeabiNoJoutaiijou[];
extern u8 WAZA_Sunaokosi[];
extern u8 WAZA_Tenkiya[];
extern u8 WAZA_Trace[];
extern u8 WAZA_Tyosui[];
extern u8 WAZA_TyosuiPPDec[];
extern u8 WAZA_WeatherDamage[];
extern u8 WAZA_WeatherDamageEnd[];
extern u8 WAZA_Yadorigi[];
extern u8 WAZA_Yakedo[];
extern u8 WAZA_Zenmetsu[];
extern u8 WAZA_AddDoku[];
extern u8 WAZA_AddDokudoku[];
extern u8 WAZA_AddHanekaeri[];
extern u8 WAZA_AddKonran[];
extern u8 WAZA_AddKoori[];
extern u8 WAZA_AddMahi[];
extern u8 WAZA_AddNekonikoban[];
extern u8 WAZA_AddNemuri[];
extern u8 WAZA_AddSawagu[];
extern u8 WAZA_AddShime[];
extern u8 WAZA_AddYakedo[];


// Shared sequence state: pointers, flags, and accumulated damage.
FightMenuLvupStatus old_menu_lvup_status;
u8 lbl_804EB918[8];
void *miyaburiSequencePtr;
u8 *UserWork;
s32 WazaDamage;
u16 PushWazaNo;
static u8 *_wazaSeqAdrs;
u8 ActionSeqNo;
s32 ServerStatusFlag;
u16 OboeWazaNo;
s32 fight_seq_gaman_damage;
u8 fight_seq_triple_kick_pow;
s8 fight_seq_server_work3_temp;
s8 fight_seq_renzoku_count;
u8 fight_seq_wkc_work;
u8 fight_seq_tuika_param;
u8 fight_seq_tame_msg;
void *fight_seq_now_fight_action_ptr;
FightOutPokemon *fight_seq_fightout_pokemon_ptr;
FightOutPokemon *fight_seq_fightout_pokemon_ptr2;
u32 fight_seq_ulong_buff;
u16 fight_seq_ushort_buff;
u8 fight_seq_uchar_buff;
u8 fight_seq_uchar_buff2;
u16 joutai_data_null;
FightPokemon *get_exp_fight_pokemon_ptr;
u8 waza_oboe_banme;
u8 fightseq_attack_pokemon_joutai_check_buff;
u8 fight_seq_banme_buff;
u8 fight_seq_banme_max;
u8 fight_seq_cond_chg_multi;
s16 msgFrame;
void *kureinSequencePtr;

SeqServerWork ServerWork = {{0,0,0,0,0,0,0,0}};
u16 joutai_data_waza_umakukimaran = 0x45;
u16 joutai_data_waza_koukanai = 0x43;
u16 joutai_data_waza_nohit = 0x40;
u16 joutai_data_waza_batugun = 0x41;
u16 joutai_data_waza_imahitotu = 0x42;
u32 fight_seq_value_20 = 20;
u32 fight_seq_value_40 = 40;

const SeqItemTypePower SoubiItemWazaTypePowUpTbl[17] = {
 {31,6},{42,8},{46,4},{47,5},{48,12},{49,17},{50,1},{51,13},{52,11},
 {53,2},{54,3},{55,15},{56,7},{57,14},{58,10},{59,16},{60,0}
};
__declspec(section ".rodata") u16 TSUIKATbl[60] = {
    0, 8, 3, 6, 7, 5, 4, 9, 17, 0,
    11, 0, 34, 14, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 18,
    0, 0, 22, 23, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 13, 0, 0, 0, 0, 0, 0,
};
__declspec(section ".rodata") u16 ShimeWazaNo[] = {20, 35, 83, 128, 250, 328, 0xffff};
__declspec(section ".rodata") u8 JitabataTbl[] = {1, 200, 4, 150, 9, 100, 16, 80, 32, 40, 48, 20};
__declspec(section ".rodata") u16 KetaguriTbl[] = {
    100, 20, 250, 40, 500, 60, 1000, 80, 2000, 100, 0xffff, 0xffff,
};
__declspec(section ".rodata") u16 YubihuriNGTbl[] = {
    355, 356, 357, 358, 359, 360, 361, 362, 363, 364,
    365, 366, 367, 368, 369, 370, 371, 372, 373, 374,
    118, 165, 166, 102, 0xfffe, 68, 243, 182, 197, 203,
    194, 214, 168, 266, 289, 270, 343, 271, 264, 0xffff,
};
const u16 fight_seq_status_id[7] = {0xe6,0xe7,0xe8,0xe9,0xea,0xeb,0xec};

struct ReplacementConditions { u16 values[11]; };
struct ItemCandidates { s32 values[5]; };

static const ReplacementConditions replacementConditions = {{15, 22, 9, 24, 20, 28, 29, 30, 37, 56, 57}};
static const ItemCandidates emptyItemCandidates = {{-1, -1, -1, -1, -1}};

u8 *TSUIKASeqTbl[0x27] = {
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddDoku,
    WAZA_AddYakedo,
    WAZA_AddKoori,
    WAZA_AddMahi,
    WAZA_AddDokudoku,
    WAZA_AddKonran,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddSawagu,
    WAZA_AddNekonikoban,
    WAZA_AddNemuri,
    WAZA_AddShime,
    WAZA_AddHanekaeri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddNemuri,
    WAZA_AddHanekaeri,
};


void fightSeq_ClearUserWork(void) {
    memset(UserWork, 0, 1U);
}

u8 *fightSeq_GetWazaSeqPtr_u8(u8 arg0) {
    return *(u8 **)(_wazaSeqAdrs + arg0);
}

void fightSeq_CallWazaSeqCustom(void *arg0, u8 *arg1, void *arg2) {
    fightSeqExec(arg0, arg1, arg2);
}

void fightSeq_CallWazaSeq(u8 *arg0) {
    fightSeqExec(fight_seq_now_fight_action_ptr, arg0, NULL);
}

void fightSeq_JumpWazaSeq(u8 *arg0) {
    _wazaSeqAdrs = arg0;
}

void fightSeq_NextWazaSeq(u32 arg0) {
    _wazaSeqAdrs = &_wazaSeqAdrs[arg0];
}

u8 *fightSeq_GetWazaSeqAdr(u32 arg0) {
    return &_wazaSeqAdrs[arg0];
}

u8 *fightSeq_GetWazaSeq(void) {
    return _wazaSeqAdrs;
}

void fightSeqSoubiItemCheckWazaHitAfterAll(void) {
    fightFloorLoopValidFightOutPokemon(NULL, _fightSeqSoubiItemCheckWazaHitAfterAllSub__FPvUsPv, NULL, 0U);
}

s32 _fightSeqSoubiItemCheckWazaHitAfterAllSub__FPvUsPv(void *rawPokemon, u16 arg1, void *arg2) {
    FightOutPokemon *arg0 = (FightOutPokemon *)rawPokemon;
    u8 var_r30;
    Pokemon *temp_r29;
    u8 *var_r28;
    u32 temp_r27;
    s32 temp_r27_2;
    u16 var_r26;
    u16 temp_r26;

    var_r30 = 0;
    temp_r29 = fightOutPokemonGetPokemonPtr(arg0);
    temp_r26 = fightOutPokemonGetSoubiItemDataId(arg0);
    temp_r27 = fightOutPokemonGetSoubiItemSoubiDataId(arg0);
    figthOutPokemonGetSoubiItemBuff(arg0);
    var_r28 = NULL;
    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 1;
    }
    fightFloor_SetAppointItemDataId(NULL, temp_r26);
    switch ((u16) temp_r27) {
    case 2:
        var_r28 = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(arg0, 5U, WAZA_ItemNoMahi2);
        if (var_r28 != NULL) {
            var_r30 = 1;
        }
        break;
    case 4:
        var_r28 = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(arg0, 3U, WAZA_ItemNoDoku2);
        if (var_r28 != NULL) {
            var_r30 = 1;
        } else {
            var_r28 = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(arg0, 4U, WAZA_ItemNoDoku2);
            if (var_r28 != NULL) {
                var_r30 = 1;
            }
        }
        break;
    case 5:
        var_r28 = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(arg0, 6U, WAZA_ItemNoYakedo2);
        if (var_r28 != NULL) {
            var_r30 = 1;
        }
        break;
    case 6:
        var_r28 = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(arg0, 7U, WAZA_ItemNoKoori2);
        if (var_r28 != NULL) {
            var_r30 = 1;
        }
        break;
    case 3:
        var_r28 = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(arg0, 8U, WAZA_ItemNoNemuri2);
        if (var_r28 != NULL) {
            var_r30 = 1;
        }
        break;
    case 8:
        var_r28 = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(arg0, 9U, WAZA_ItemNoKonran2);
        if (var_r28 != NULL) {
            var_r30 = 2;
        }
        break;
    case 28:
        var_r28 = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(arg0, 0xAU, WAZA_ItemNoJoutaiijou2);
        if (var_r28 != NULL) {
            fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(joutaiDataBiosGetName(0xAU))));
            ServerWork.flags[5] = 0;
            var_r30 = 2;
        }
        break;
    case 9:
        if ((fightOutPokemonIsJoutaiNormal(arg0) == 0) || (fightOutPokemonIsJoutaiDataId(arg0, 9U) == 1)) {
            ServerWork.flags[5] = 0;
            if ((fightOutPokemonIsJoutaiDataId(arg0, 3U) == 1) || (fightOutPokemonIsJoutaiDataId(arg0, 4U) == 1)) {
                fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(joutaiDataBiosGetName(3U))));
            }
            if (fightOutPokemonIsJoutaiDataId(arg0, 8U) == 1) {
                fightOutPokemonInitJoutaiDataId(arg0, 0x17U);
                fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(joutaiDataBiosGetName(8U))));
            }
            if (fightOutPokemonIsJoutaiDataId(arg0, 5U) == 1) {
                fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(joutaiDataBiosGetName(5U))));
            }
            if (fightOutPokemonIsJoutaiDataId(arg0, 6U) == 1) {
                fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(joutaiDataBiosGetName(6U))));
            }
            if (fightOutPokemonIsJoutaiDataId(arg0, 7U) == 1) {
                fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(joutaiDataBiosGetName(7U))));
            }
            if (fightOutPokemonIsJoutaiDataId(arg0, 9U) == 1) {
                fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(joutaiDataBiosGetName(9U))));
            }
            pokemonInitJoutai((Pokemon *) temp_r29);
            fightOutPokemonInitJoutaiDataId(arg0, 9U);
            fightOutPokemonResetSeqStatus(arg0, 0U);
            var_r30 = 1;
            var_r28 = WAZA_ItemNoJoutaiijou2;
        }
        break;
    case 23:
        var_r26 = 0;
        while (var_r26 < 7U) {
            temp_r27_2 = (var_r26 * 2) & 0x1FFFE;
            if (pokemonGetStatus((Pokemon *) arg0, 0U, *(const u16 *)((const u8 *)fight_seq_status_id + temp_r27_2), 0U) < 6) {
                pokemonSetStatus((Pokemon *) arg0, 0U, *(const u16 *)((const u8 *)fight_seq_status_id + temp_r27_2), 0U, 6U);
                var_r30 = 5;
            }
            var_r26 += 1;
        }
        if (var_r30 != 0) {
            var_r28 = WAZA_ItemAbiKaifuku2;
        }
        break;
    }
    if (var_r30 != 0) {
        fightFloor_SetAppointPokemonPtr(NULL, arg0);
        fightFloor_SetItemPokemonPtr(NULL, arg0);
        if (var_r30 == 1) {
            fightSeqCheckSetHensinBuffToMotoPokemon(arg0, 0x7CU);
        }
        if (var_r28 != NULL) {
            fightSeq_CallWazaSeq(var_r28);
        }
    }
    return 1;
}

u8 fightSeqSoubiItemCheckWazaHitAfter(FightOutPokemon *arg0, FightOutPokemon *arg1) {
    u16 temp_r21;
    u8 temp_r22;
    FightWaza *temp_r30;
    u8 result;
    s32 temp_r25;
    u8 *temp_r21_2;
    u32 temp_r26;
    u16 temp_r23;
    s32 var_r4;
    u32 temp_r31;
    s32 temp_r26_2;
    u8 temp_r23_2;
    s32 temp_r24;

    temp_r30 = fightOutPokemon_GetFightWazaPtr(arg0);
    temp_r21 = fightOutPokemonGetSoubiItemDataId(arg0);
    temp_r26 = fightOutPokemonGetSoubiItemSoubiDataId(arg0);
    temp_r31 = figthOutPokemonGetSoubiItemBuff(arg0);
    fightOutPokemonGetSoubiItemDataId(arg1);
    fightOutPokemonGetSoubiItemSoubiDataId(arg1);
    figthOutPokemonGetSoubiItemBuff(arg1);
    result = 0;
    if ((s32) fightWaza_GetDamage(temp_r30) == 0) {
        return 0;
    }
    temp_r23 = fightOutPokemon_GetUseWazaDataId(arg0);
    temp_r22 = fightWazaIsHit(temp_r30);
    temp_r23_2 = wazaDB_GetOujanosirusi(temp_r23);
    temp_r24 = fightOutPokemon_GetMyselfDamageAtkValue(arg1);
    temp_r25 = fightOutPokemon_GetMyselfDamageSpeValue(arg1);
    temp_r26_2 = fightOutPokemon_GetKaigaraDamageValue(arg1);
    switch ((s32) (u16) temp_r26) {                 /* irregular */
    case 0x1E:
        if ((temp_r22 == 1) && (((s16) temp_r24 != 0) || ((s16) temp_r25 != 0)) && (temp_r23_2 == 1) && ((s32) (HSD_Rand() % 100) < (s32) temp_r31) && (fightOutPokemonCheckFightOut(arg1) == 1)) {
            ServerWork.flags[3] = 8;
            temp_r21_2 = fightSeq_GetWazaSeq();
            fightSeqTuikaAct(0U, 0U);
            fightSeq_JumpWazaSeq(temp_r21_2);
        }
        break;
    case 0x3E:
        if ((temp_r22 == 1) && (temp_r26_2 != 0) && (temp_r26_2 != 0xFFFF) && (arg0 != arg1) && (fightOutPokemonIsHpMantan(arg0) == 0) && (fightOutPokemonCheckFightOut(arg0) == 1)) {
            fightFloor_SetAppointItemDataId(NULL, temp_r21);
            fightFloor_SetItemPokemonPtr(NULL, arg0);
            fightFloor_SetAppointPokemonPtr(NULL, arg0);
            var_r4 = -(temp_r26_2 / (s32) temp_r31);
            if (var_r4 == 0) {
                var_r4 = -1;
            }
            fightWaza_SetDamage(temp_r30, (u32) var_r4);
            fightOutPokemon_SetKaigaraDamageValue(arg1, 0);
            fightSeq_CallWazaSeq(WAZA_ItemHPKaifukuEveryTurn2);
            result = 1;
        }
        break;
    }
    return result;
}

extern "C" u8 fightSeqSoubiItemCheckTurn(FightOutPokemon *pokemon, u8 mode)
{
    u16 hp;
    u8 pp;
    Pokemon *originalRecord;
    s32 parameter;
    u8 *sequence;
    u16 maxHp;
    u16 slot;
    u16 move;
    u16 count;
    Pokemon *record;
    u8 category = 0;
    sequence = 0;
    u8 types[5] = {1, 2, 3,
        4, 5};
    ItemCandidates candidates = emptyItemCandidates;

    if (!fightOutPokemonCheckFightOut(pokemon)) return 0;

    u16 item = fightOutPokemonGetSoubiItemDataId(pokemon);
    u16 effect = ((u16(*)(FightOutPokemon*))fightOutPokemonGetSoubiItemSoubiDataId)(pokemon);
    parameter = figthOutPokemonGetSoubiItemBuff(pokemon);
    FightWaza *waza = fightOutPokemon_GetFightWazaPtr(pokemon);
    record = fightOutPokemonGetPokemonPtr(pokemon);
    hp = pokemon_GetHp(record);
    maxHp = pokemon_GetMaxHp(record);
    fightFloor_SetAppointItemDataId(0, item);

    switch (effect) {
    case 1:
        if ((fightOutPokemonIsNokoriHpFollowing(pokemon, 2) && mode == 0) ||
            (!fightOutPokemonIsHpMantan(pokemon) && mode == 2)) {
            s32 recovery = parameter;
            if (hp + parameter > maxHp) recovery = maxHp - hp;
            fightWaza_SetDamage(waza, -recovery);
            sequence = WAZA_ItemHPKaifuku;
            category = 4;
        }
        break;
    case 7:
        if (mode == 0 || mode == 2) {
            FightPokemon *original = fightOutPokemon_GetMotoFightPokemonPtr(pokemon);
            originalRecord = fightPokemonGetPokemonPtr(original);
            slot = 0;
            for (; slot < 4; ++slot) {
                if (pokemonWazaCheckValid(originalRecord, slot)) {
                    move = pokemon_GetPokemonWazaDataId(originalRecord, slot);
                    pp = ((u8(*)(Pokemon*,u16))pokemon_GetPokemonWazaPp)(originalRecord, slot);
                    if (pp == 0) break;
                }
            }
            if (slot == 4) break;
            u8 maxPp = pokemonWazaGetMaxPP(originalRecord, slot);
            u8 recoveredPp = pp + parameter;
            if (pp + parameter > maxPp) recoveredPp = maxPp;
            ((void(*)(Pokemon*,u16,u8))pokemon_SetPokemonWazaPp)(originalRecord, slot, recoveredPp);
            fightSeqPpdecMonomane(pokemon, (u8)slot, 1);
            fightMsgctrlSetValue(13, (unsigned long)GSmsgGetGSchar(wazaDB_GetName(move)));
            sequence = WAZA_ItemPPKaifuku;
            category = 3;
        }
        break;
    case 23:
        for (u16 index = 0; index < 7; ++index) {
            if (((s32(*)(void*,u16,s32,u16))pokemonGetStatus)((Pokemon*)pokemon, 0, fight_seq_status_id[index], 0) < 6) {
                pokemonSetStatus((Pokemon*)pokemon, 0, fight_seq_status_id[index], 0, 6);
                category = 5;
            }
        }
        if (category) sequence = WAZA_ItemAbiKaifuku;
        break;
    case 43:
        if ((!fightOutPokemonIsHpMantan(pokemon) && mode == 0) ||
            (!fightOutPokemonIsHpMantan(pokemon) && mode == 2)) {
            s32 recovery = fightOutPokemonMaxHpWaruValue(pokemon, 16);
            if (hp + recovery > maxHp) recovery = maxHp - hp;
            fightWaza_SetDamage(waza, -recovery);
            sequence = WAZA_ItemHPKaifukuEveryTurn;
            category = 4;
        }
        break;
    case 10:
        sequence = _fightSeqSoubiItemCheckTurnSubTasteHpkaihuku__FP15FightOutPokemonUsUcUsUslP10FIGHT_WAZA(pokemon, 0, mode, hp,
            maxHp, parameter, waza);
        if (sequence) category = 4;
        break;
    case 11:
        sequence = _fightSeqSoubiItemCheckTurnSubTasteHpkaihuku__FP15FightOutPokemonUsUcUsUslP10FIGHT_WAZA(pokemon, 1, mode, hp,
            maxHp, parameter, waza);
        if (sequence) category = 4;
        break;
    case 12:
        sequence = _fightSeqSoubiItemCheckTurnSubTasteHpkaihuku__FP15FightOutPokemonUsUcUsUslP10FIGHT_WAZA(pokemon, 2, mode, hp,
            maxHp, parameter, waza);
        if (sequence) category = 4;
        break;
    case 13:
        sequence = _fightSeqSoubiItemCheckTurnSubTasteHpkaihuku__FP15FightOutPokemonUsUcUsUslP10FIGHT_WAZA(pokemon, 3, mode, hp,
            maxHp, parameter, waza);
        if (sequence) category = 4;
        break;
    case 14:
        sequence = _fightSeqSoubiItemCheckTurnSubTasteHpkaihuku__FP15FightOutPokemonUsUcUsUslP10FIGHT_WAZA(pokemon, 4, mode, hp,
            maxHp, parameter, waza);
        if (sequence) category = 4;
        break;
    case 15:
        sequence = _fightSeqSoubiItemCheckTurnSubAbiCntUp__FP15FightOutPokemonUclUcUcUc(pokemon, mode, parameter, 1, 16, 15);
        if (sequence) category = 5;
        break;
    case 16:
        sequence = _fightSeqSoubiItemCheckTurnSubAbiCntUp__FP15FightOutPokemonUclUcUcUc(pokemon, mode, parameter, 2, 16, 16);
        if (sequence) category = 5;
        break;
    case 17:
        sequence = _fightSeqSoubiItemCheckTurnSubAbiCntUp__FP15FightOutPokemonUclUcUcUc(pokemon, mode, parameter, 3, 16, 17);
        if (sequence) category = 5;
        break;
    case 18:
        sequence = _fightSeqSoubiItemCheckTurnSubAbiCntUp__FP15FightOutPokemonUclUcUcUc(pokemon, mode, parameter, 4, 16, 18);
        if (sequence) category = 5;
        break;
    case 19:
        sequence = _fightSeqSoubiItemCheckTurnSubAbiCntUp__FP15FightOutPokemonUclUcUcUc(pokemon, mode, parameter, 5, 16, 19);
        if (sequence) category = 5;
        break;
    case 20:
        if ((mode == 0 || mode == 2) &&
            fightOutPokemonIsNokoriHpFollowing(pokemon, (u16)parameter) &&
            fightOutPokemonCheckWriteJoutaiDataId(pokemon, 15) == 2) {
            fightOutPokemonWriteJoutaiDataId(pokemon, 15, 0);
            sequence = WAZA_ItemCriticalUp;
            category = 2;
        }
        break;
    case 21:
        if ((mode == 0 || mode == 2) &&
            fightOutPokemonIsNokoriHpFollowing(pokemon, (u16)parameter)) {
            count = 0;
            u8 type;
            for (u16 index = 0; index < 5; ++index) candidates.values[index] = -1;
            for (u16 index = 0; index < 5; ++index) {
                type = types[index];
                if ((u8)((s32(*)(void*,u16,s32,u16))pokemonGetStatus)((Pokemon*)pokemon, 0,
                    ((s32(*)(u8))fightSeqCondChgActTypeToPokemonStatusId)(type), 0) < 12) {
                    candidates.values[count++] = type;
                }
            }
            if (count < 1) break;
            u16 selected = (u16)HSD_Rand() % count;
            const s32 *candidateList = candidates.values;
            if (candidateList[selected] == -1) break;
            type = candidateList[selected];
            sequence = _fightSeqSoubiItemCheckTurnSubAbiCntUp__FP15FightOutPokemonUclUcUcUc(pokemon, mode, parameter,
                type, 32, type + 38);
            if (sequence) category = 5;
        }
        break;
    case 2:
        sequence = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(pokemon, 5,
            WAZA_ItemNoMahi);
        if (sequence) category = 1;
        break;
    case 4:
        sequence = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(pokemon, 3,
            WAZA_ItemNoDoku);
        if (sequence) {
            category = 1;
            break;
        }
        sequence = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(pokemon, 4,
            WAZA_ItemNoDoku);
        if (sequence) category = 1;
        break;
    case 5:
        sequence = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(pokemon, 6,
            WAZA_ItemNoYakedo);
        if (sequence) category = 1;
        break;
    case 6:
        sequence = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(pokemon, 7,
            WAZA_ItemNoKoori);
        if (sequence) category = 1;
        break;
    case 3:
        sequence = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(pokemon, 8,
            WAZA_ItemNoNemuri);
        if (sequence) category = 1;
        break;
    case 8:
        sequence = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(pokemon, 9,
            WAZA_ItemNoKonran);
        if (sequence) category = 2;
        break;
    case 9:
        if (!fightOutPokemonIsJoutaiNormal(pokemon) ||
            fightOutPokemonIsJoutaiDataId(pokemon, 9) == 1) {
            ServerWork.flags[5] = count = 0;
            if (fightOutPokemonIsJoutaiDataId(pokemon, 3) == 1 ||
                fightOutPokemonIsJoutaiDataId(pokemon, 4) == 1) {
                fightMsgctrlSetValue(13, (unsigned long)GSmsgGetGSchar(joutaiDataBiosGetName(3)));
                count = 1;
            }
            if (fightOutPokemonIsJoutaiDataId(pokemon, 8) == 1) {
                fightOutPokemonInitJoutaiDataId(pokemon, 23);
                fightMsgctrlSetValue(13, (unsigned long)GSmsgGetGSchar(joutaiDataBiosGetName(8)));
                ++count;
            }
            if (fightOutPokemonIsJoutaiDataId(pokemon, 5) == 1) {
                fightMsgctrlSetValue(13, (unsigned long)GSmsgGetGSchar(joutaiDataBiosGetName(5)));
                ++count;
            }
            if (fightOutPokemonIsJoutaiDataId(pokemon, 6) == 1) {
                fightMsgctrlSetValue(13, (unsigned long)GSmsgGetGSchar(joutaiDataBiosGetName(6)));
                ++count;
            }
            if (fightOutPokemonIsJoutaiDataId(pokemon, 7) == 1) {
                fightMsgctrlSetValue(13, (unsigned long)GSmsgGetGSchar(joutaiDataBiosGetName(7)));
                ++count;
            }
            if (fightOutPokemonIsJoutaiDataId(pokemon, 9) == 1) {
                fightMsgctrlSetValue(13, (unsigned long)GSmsgGetGSchar(joutaiDataBiosGetName(9)));
                ++count;
            }
            if (count >= 2) ServerWork.flags[5] = 1;
            pokemonInitJoutai(record);
            fightOutPokemonInitJoutaiDataId(pokemon, 9);
            fightOutPokemonResetSeqStatus(pokemon, 0);
            sequence = WAZA_ItemNoJoutaiijou;
            category = 1;
        }
        break;
    case 28:
        sequence = _fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(pokemon, 10,
            WAZA_ItemNoJoutaiijou);
        if (sequence) {
            fightMsgctrlSetValue(13, (unsigned long)GSmsgGetGSchar(joutaiDataBiosGetName(10)));
            ServerWork.flags[5] = 0;
            category = 2;
        }
        break;
    }

    if (category) {
        fightFloor_SetAppointPokemonPtr(0, pokemon);
        fightFloor_SetAttackPokemonPtr(0, (u8*)pokemon);
        fightFloor_SetItemPokemonPtr(0, pokemon);
        switch (category) {
        case 3:
        case 4:
        case 5:
            break;
        case 1:
            fightSeqCheckSetHensinBuffToMotoPokemon(pokemon, 124);
            break;
        }
        if (sequence) fightSeq_CallWazaSeq(sequence);
    }
    return category;
}

u8 *_fightSeqSoubiItemCheckTurnSubJoutaiKaihuku__FP15FightOutPokemonUsPUc(FightOutPokemon *arg0, u16 arg1, u8 *arg2) {
    u8 *var_r31;

    var_r31 = NULL;
    if (fightOutPokemonIsJoutaiDataId(arg0, arg1) == 1) {
        fightOutPokemonInitJoutaiDataId(arg0, arg1);
        if (arg1 == 8) {
            fightOutPokemonInitJoutaiDataId(arg0, 0x17U);
        } else if (arg1 == 4) {
            fightOutPokemonInitJoutaiDataId(arg0, 3U);
        } else if (arg1 == 3) {
            fightOutPokemonInitJoutaiDataId(arg0, 4U);
        }
        var_r31 = arg2;
    }
    return var_r31;
}

u8 *_fightSeqSoubiItemCheckTurnSubAbiCntUp__FP15FightOutPokemonUclUcUcUc(FightOutPokemon *arg0, u8 arg1, s32 arg2, u8 arg3, u8 arg4, u8 arg5) {
    u8 *var_r31;
    u8 temp_r30;

    var_r31 = NULL;
    if ((arg1 == 0) || (arg1 == 2)) {
        u16 sid = fightSeqCondChgActTypeToPokemonStatusId(arg3);
        temp_r30 = pokemonGetStatus((Pokemon *) arg0, 0U, sid, 0U);
        if ((fightOutPokemonIsNokoriHpFollowing(arg0, (u16) arg2) != 0) && (temp_r30 < 0xCU)) {
            UserWork[0x1601E] = arg3 + arg4;
            UserWork[0x160A4] = arg5;
            UserWork[0x160A5] = 0;
            var_r31 = WAZA_ItemCondUp;
        }
    }
    return var_r31;
}

u8 *_fightSeqSoubiItemCheckTurnSubTasteHpkaihuku__FP15FightOutPokemonUsUcUsUslP10FIGHT_WAZA(FightOutPokemon *arg0, u16 arg1, u8 arg2, u16 arg3, u16 arg4, s32 arg5, FightWaza *arg6) {
    u8 *var_r31;
    s32 var_r5;

    var_r31 = NULL;
    if (((fightOutPokemonIsNokoriHpFollowing(arg0, 2U) != 0) && (arg2 == 0)) || ((fightOutPokemonIsHpMantan(arg0) == 0) && (arg2 == 2))) {
        fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(tasteDataGetNigateMsgDataId(tasteDataGetPtr(arg1)))));
        var_r5 = fightOutPokemonMaxHpWaruValue(arg0, (u16) arg5);
        if (arg3 + var_r5 > arg4) {
            var_r5 = arg4 - arg3;
        }
        fightWaza_SetDamage(arg6, (u32) -(s32) var_r5);
        if (fightOutPokemonGetTasteLike(arg0, arg1) == -1) {
            var_r31 = WAZA_ItemHPKaifukuKonran;
        } else {
            var_r31 = WAZA_ItemHPKaifuku;
        }
    }
    return var_r31;
}

u8 fightSeqPokemonSoubiItemCheckAppear(FightOutPokemon *arg0) {
    u16 temp_r31;
    u32 temp_r30;
    s32 temp_r30_2;
    u8 var_r29;
    u8 var_r28;
    FIGHT_TRAINER *temp_r28;

    var_r29 = 0;
    temp_r31 = fightOutPokemonGetSoubiItemDataId(arg0);
    temp_r30 = fightOutPokemonGetSoubiItemSoubiDataId(arg0);
    figthOutPokemonGetSoubiItemBuff(arg0);
    temp_r28 = fightFloorGetFightOutPokemonPtrToFightTrainerPtr(NULL, arg0);
    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 0U;
    }
    fightFloor_SetAppointItemDataId(NULL, temp_r31);
    switch ((s32) (u16) temp_r30) {                 /* irregular */
    case 32:
        fightTrainer_SetOkaneBai(temp_r28, 2);
        break;
    case 23:
        var_r28 = 0;
        while (var_r28 < 7U) {
            temp_r30_2 = (var_r28 * 2) & 0x1FE;
            if (pokemonGetStatus((Pokemon *) arg0, 0U, *(const u16 *)((const u8 *)fight_seq_status_id + temp_r30_2), 0U) < 6) {
                pokemonSetStatus((Pokemon *) arg0, 0U, *(const u16 *)((const u8 *)fight_seq_status_id + temp_r30_2), 0U, 6U);
                var_r29 = 5;
            }
            var_r28 += 1;
        }
        if (var_r29 != 0) {
            fightFloor_SetAppointPokemonPtr(NULL, arg0);
            fightFloor_SetAttackPokemonPtr(NULL, (u8 *) arg0);
            fightFloor_SetItemPokemonPtr(NULL, arg0);
            fightSeq_CallWazaSeq(WAZA_ItemAbiKaifuku);
        }
        break;
    }
    return var_r29;
}

void fightSeqFightOutPokemonTokuseiCheckSinkuroAtk(FightOutPokemon *arg0, FightOutPokemon *arg1) {
    u16 temp_r31;
    u8 temp_r0;

    temp_r31 = fightOutPokemonGetTokuseiDataId(arg0);
    if ((fightOutPokemonCheckFightOut(arg0) != 0) && (temp_r31 == 0x1C) && (ServerStatusFlag & 0x4000)) {
        ServerStatusFlag &= 0xFFFFBFFF;
        temp_r0 = fight_seq_tuika_param & 0x3F;
        fight_seq_tuika_param = temp_r0;
        if (temp_r0 == 6) {
            fight_seq_tuika_param = 2;
        }
        ServerWork.flags[3] = (u8) fight_seq_tuika_param;
        fightFloor_SetAppointPokemonPtr(NULL, arg0);
        ServerStatusFlag |= 0x2000;
        fightSeq_CallWazaSeq(WAZA_Sinkuro);
    }
}

void fightSeqFightOutPokemonTokuseiCheckSinkuroDef(FightOutPokemon *arg0, FightOutPokemon *arg1) {
    u16 temp_r31;
    u8 temp_r0;

    temp_r31 = fightOutPokemonGetTokuseiDataId(arg1);
    if ((fightOutPokemonCheckFightOut(arg1) != 0) && (temp_r31 == 0x1C) && (ServerStatusFlag & 0x4000)) {
        ServerStatusFlag &= 0xFFFFBFFF;
        temp_r0 = fight_seq_tuika_param & 0x3F;
        fight_seq_tuika_param = temp_r0;
        if (temp_r0 == 6) {
            fight_seq_tuika_param = 2;
        }
        ServerWork.flags[3] = (s8) (fight_seq_tuika_param + 0x40);
        fightFloor_SetAppointPokemonPtr(NULL, arg1);
        ServerStatusFlag |= 0x2000;
        fightSeq_CallWazaSeq(WAZA_Sinkuro);
    }
}

void fightSeqFightOutPokemonTokuseiCheckWazaHitAfterAll(void) {
    fightFloorLoopValidFightOutPokemon(NULL, _fightSeqFightOutPokemonTokuseiCheckWazaHitAfterAllSub__FPvUsPv, NULL, 0U);
}

s32 _fightSeqFightOutPokemonTokuseiCheckWazaHitAfterAllSub__FPvUsPv(void *rawPokemon, u16 arg1, void *arg2) {
    FightOutPokemon *arg0 = (FightOutPokemon *)rawPokemon;
    u16 temp_r30;
    Pokemon *temp_r30_2;
    u8 var_r28;

loop_1:
    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 1;
    }
    temp_r30 = fightOutPokemonGetTokuseiDataId(arg0);
    temp_r30_2 = fightOutPokemonGetPokemonPtr(arg0);
    var_r28 = 0;
    switch ((s32) temp_r30) {                       /* switch 1; irregular */
    case 0x11:                                      /* switch 1 */
        if ((fightOutPokemonIsJoutaiDataId(arg0, 3U) == 1) || (fightOutPokemonIsJoutaiDataId(arg0, 4U) == 1)) {
            fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(joutaiDataBiosGetName(3U))));
            var_r28 = 1;
        }
        break;
    case 0x14:                                      /* switch 1 */
        if (fightOutPokemonIsJoutaiDataId(arg0, 9U) == 1) {
            fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(joutaiDataBiosGetName(9U))));
            var_r28 = 2;
        }
        break;
    case 0x7:                                       /* switch 1 */
        if (fightOutPokemonIsJoutaiDataId(arg0, 5U) == 1) {
            fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(joutaiDataBiosGetName(5U))));
            var_r28 = 1;
        }
        break;
    case 0x48:                                      /* switch 1 */
    case 0xF:                                       /* switch 1 */
        if (fightOutPokemonIsJoutaiDataId(arg0, 8U) == 1) {
            fightOutPokemonInitJoutaiDataId(arg0, 0x17U);
            fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(joutaiDataBiosGetName(8U))));
            var_r28 = 1;
        }
        break;
    case 0x29:                                      /* switch 1 */
        if (fightOutPokemonIsJoutaiDataId(arg0, 6U) == 1) {
            fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(joutaiDataBiosGetName(6U))));
            var_r28 = 1;
        }
        break;
    case 0x28:                                      /* switch 1 */
        if (fightOutPokemonIsJoutaiDataId(arg0, 7U) == 1) {
            fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(joutaiDataBiosGetName(7U))));
            var_r28 = 1;
        }
        break;
    case 0xC:                                       /* switch 1 */
        if (fightOutPokemonIsJoutaiDataId(arg0, 0xAU) == 1) {
            fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(joutaiDataBiosGetName(0xAU))));
            var_r28 = 3;
        }
        break;
    }
    if (var_r28 != 0) {
        switch ((s32) var_r28) {                    /* switch 2; irregular */
        case 1:                                     /* switch 2 */
            pokemonInitJoutai((Pokemon *) temp_r30_2);
            fightOutPokemonResetSeqStatus(arg0, 0U);
            break;
        case 2:                                     /* switch 2 */
            fightOutPokemonInitJoutaiDataId(arg0, 9U);
            break;
        case 3:                                     /* switch 2 */
            fightOutPokemonInitJoutaiDataId(arg0, 0xAU);
            break;
        }
        fightSeqCheckSetHensinBuffToMotoPokemon(arg0, 0x7CU);
        fightFloor_SetAppointPokemonPtr(NULL, arg0);
        fightSeq_CallWazaSeq(WAZA_SpeabiNoJoutaiijou);
        goto loop_1;
    }
    return 1;
}

extern "C" u8 fightSeqFightOutPokemonTokuseiCheckWazaHitAfter(FightOutPokemon *attacker,
    FightOutPokemon *defender)
{
    s16 physicalDamage = ((s16(*)(FightOutPokemon*))fightOutPokemon_GetMyselfDamageAtkValue)(defender);
    s16 specialDamage = ((s16(*)(FightOutPokemon*))fightOutPokemon_GetMyselfDamageSpeValue)(defender);
    u16 attackerAbility = fightOutPokemonGetTokuseiDataId(attacker);
    u16 defenderAbility = fightOutPokemonGetTokuseiDataId(defender);
    u16 move = fightOutPokemon_GetUseWazaDataId(attacker);
    u16 power = wazaDB_GetIryoku(move);
    u16 type = fightOutPokemonGetWazaZokuseiDataId(attacker);
    u8 contact = wazaDB_GetDageki(move);
    FightWaza *waza = fightOutPokemon_GetFightWazaPtr(attacker);
    u8 hit = fightWazaIsHit(waza);
    u8 selfAttack = fightOutPokemon_GetKonranMyselfAttackFlag(attacker);
    u8 effectSporeStatuses[3] = {1, 2, 5};
    u8 result = 0;
    u8 attackerSex = fightOutPokemonGetSex(attacker);
    u8 defenderSex = fightOutPokemonGetSex(defender);
    u32 fightType = ((u8(*)(void*))fightFloor_GetFightType)(0);
    u16 defenderTarget = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(defender, fightType);

    switch (defenderAbility) {
    case 16:
        if (hit == 1 && move != 165 && power && !wazaCheckDarkWaza(move) &&
            (physicalDamage || specialDamage) && !fightOutPokemonIsZokuseiDataId(defender, type) &&
            fightOutPokemonCheckFightOut(defender) == 1) {
            for (u8 slot = 0; slot < 2; slot++)
                fightOutPokemonSetZokuseiDataId(defender, slot, type);
            fightMsgctrlSetValue(13, (unsigned long)GSmsgGetGSchar(zokuseiBiosGetName(type)));
            fightSeq_CallWazaSeq(WAZA_Hensyoku);
            result = 1;
        }
        break;
    case 24:
        if (hit == 1 && fightOutPokemonCheckFightOut(attacker) == 1 && !selfAttack &&
            (physicalDamage || specialDamage) && contact) {
            fightWaza_SetDamage(waza, fightOutPokemonMaxHpWaruValue(attacker, 16));
            fightSeq_CallWazaSeq(WAZA_Samehada);
            result = 1;
        }
        break;
    case 27:
        if (hit == 1 && fightOutPokemonCheckFightOut(attacker) == 1 && !selfAttack &&
            (physicalDamage || specialDamage) && contact && (u16)HSD_Rand() % 10 == 0) {
            u8 choice = (u16)HSD_Rand() % 3U;
            ServerStatusFlag |= 8192;
            ServerWork.flags[3] = effectSporeStatuses[choice];
            ServerWork.flags[3] += 64;
            fightSeq_CallWazaSeq(WAZA_Honoonokarada);
            result = 1;
        }
        break;
    case 38:
        if (hit == 1 && fightOutPokemonCheckFightOut(attacker) == 1 && !selfAttack &&
            (physicalDamage || specialDamage) && contact && (u16)HSD_Rand() % 3 == 0) {
            ServerWork.flags[3] = 2 + 64;
            ServerStatusFlag |= 8192;
            fightSeq_CallWazaSeq(WAZA_Honoonokarada);
            result = 1;
        }
        break;
    case 9:
        if (hit == 1 && fightOutPokemonCheckFightOut(attacker) == 1 && !selfAttack &&
            (physicalDamage || specialDamage) && contact && (u16)HSD_Rand() % 3 == 0) {
            ServerWork.flags[3] = 5 + 64;
            ServerStatusFlag |= 8192;
            fightSeq_CallWazaSeq(WAZA_Honoonokarada);
            result = 1;
        }
        break;
    case 49:
        if (hit == 1 && fightOutPokemonCheckFightOut(attacker) == 1 && !selfAttack &&
            contact && (physicalDamage || specialDamage) && (u16)HSD_Rand() % 3 == 0) {
            ServerWork.flags[3] = 3 + 64;
            ServerStatusFlag |= 8192;
            fightSeq_CallWazaSeq(WAZA_Honoonokarada);
            result = 1;
        }
        break;
    case 56:
        if (hit == 1 && fightOutPokemonCheckFightOut(attacker) == 1 && !selfAttack &&
            contact && (physicalDamage || specialDamage) &&
            fightOutPokemonCheckFightOut(defender) == 1 && (u16)HSD_Rand() % 3 == 0 &&
            attackerAbility != 12 && attackerSex != defenderSex &&
            fightOutPokemonCheckWriteJoutaiDataId(attacker, 10) == 2 &&
            attackerSex != 2 && defenderSex != 2) {
            fightOutPokemonWriteJoutaiDataId(attacker, 10, defenderTarget);
            fightSeq_CallWazaSeq(WAZA_MeromeroBody);
            result = 1;
        }
        break;
    }
    return result;
}

u8 fightSeqFightOutPokemonTokuseiCheckWazaHit(FightOutPokemon *arg0, FightOutPokemon *arg1, u16 arg2) {
    u8 temp_r31;
    u8 var_r30;
    FightWaza *temp_r29;
    u16 temp_r27;
    u16 temp_r26;
    u16 temp_r25;

    temp_r26 = fightOutPokemonGetTokuseiDataId(arg1);
    temp_r25 = wazaDB_GetIryoku(arg2);
    temp_r27 = fightOutPokemonGetWazaZokuseiDataId(arg0);
    temp_r31 = fightOutPokemon_GetPassPpdecFlag(arg0);
    var_r30 = 0;
    temp_r29 = fightOutPokemon_GetFightWazaPtr(arg0);
    if (fightOutPokemonCheckFightOut(arg1) == 0) {
        return 0U;
    }
    if ((arg2 != 0) && (arg2 != 0x176)) {
        switch ((s32) temp_r26) {                   /* irregular */
        case 10:
            if ((temp_r27 == 0xD) && (temp_r25 != 0)) {
                if (temp_r31 != 0) {
                    fightSeq_JumpWazaSeq(WAZA_Tyosui);
                } else {
                    fightSeq_JumpWazaSeq(WAZA_TyosuiPPDec);
                }
                var_r30 = 1;
            }
            break;
        case 11:
            if ((temp_r27 == 0xB) && (temp_r25 != 0)) {
                if (temp_r31 != 0) {
                    fightSeq_JumpWazaSeq(WAZA_Tyosui);
                } else {
                    fightSeq_JumpWazaSeq(WAZA_TyosuiPPDec);
                }
                var_r30 = 1;
            }
            break;
        case 18:
            if ((temp_r27 == 0xA) && (fightOutPokemonIsJoutaiDataId(arg1, 7U) == 0)) {
                if (fightOutPokemonCheckWriteJoutaiDataId(arg1, 0x3AU) == 2) {
                    fightOutPokemonWriteJoutaiDataId(arg1, 0x3AU, 0U);
                    ServerWork.flags[5] = 0;
                } else {
                    ServerWork.flags[5] = 1;
                }
                if (temp_r31 != 0) {
                    fightSeq_JumpWazaSeq(WAZA_Moraibi);
                } else {
                    fightSeq_JumpWazaSeq(WAZA_MoraibiPPDec);
                }
                var_r30 = 2;
            }
            break;
        }
        if (var_r30 == 1) {
            if (fightOutPokemonIsHpMantan(arg1) == 1) {
                if (temp_r31 != 0) {
                    fightSeq_JumpWazaSeq(WAZA_NOKaifuku);
                } else {
                    fightSeq_JumpWazaSeq(WAZA_NOKaifukuPPDec);
                }
            } else {
                fightWaza_SetDamage(temp_r29, (u32) -(s32) fightOutPokemonMaxHpWaruValue(arg1, 4U));
            }
        }
    }
    return var_r30;
}

u8 fightSeqFightOutPokemonTokuseiCheckWazaHitBefore(FightOutPokemon *arg0, FightOutPokemon *arg1) {
    u16 temp_r31;
    u8 var_r30;
    u16 ability;

    fightOutPokemonGetTokuseiDataId(arg0);
    temp_r31 = fightOutPokemon_GetUseWazaDataId(arg0);
    ability = fightOutPokemonGetTokuseiDataId(arg1);
    var_r30 = 0;
    switch (ability) {
    case 0x2B:
        if ((fightOutPokemonCheckFightOut(arg1) != 0) && (wazaDB_GetBouon(temp_r31) == 1)) {
            if (fightOutPokemonIsJoutaiDataId(arg0, 0x22U) == 1) {
                ServerStatusFlag |= 0x800;
            }
            fightSeq_JumpWazaSeq(WAZA_Bouon);
            var_r30 = 1;
        }
        break;
    }
    return var_r30;
}

void fightSeqFightOutPokemonTokuseiCheckTurn__FP15FightOutPokemon(FightOutPokemon *arg0) {
    Pokemon *temp_r29;
    u16 temp_r30;
    u8 tenkou;
    s8 temp_r28;
    u16 temp_r3;
    FightWaza *temp_r30_2;
    u8 namake;

    temp_r29 = fightOutPokemonGetPokemonPtr(arg0);
    tenkou = (u8)fightFloorGetNowTenkouDataId(NULL, 1U);
    if ((arg0 != NULL) && (fightOutPokemonCheckFightOut(arg0) != 0)) {
        temp_r30 = fightOutPokemonGetTokuseiDataId(arg0);
        fightFloor_SetAttackPokemonPtr(NULL, (u8 *) arg0);
        temp_r30_2 = fightOutPokemon_GetFightWazaPtr(arg0);
        switch ((s32) temp_r30) {                   /* irregular */
        case 0x2C:
            if ((tenkou == 2) && (fightOutPokemonIsHpMantan(arg0) == 0)) {
                fightWaza_SetDamage(temp_r30_2, (u32) -(s32) fightOutPokemonMaxHpWaruValue(arg0, 0x10U));
                fightSeq_CallWazaSeq(WAZA_Ameukezara);
                return;
            }
            break;
        case 0x3D:
            if ((fightOutPokemonIsJoutaiNormal(arg0) == 0) && ((HSD_Rand() % 3) == 0)) {
                fightFloor_SetAppointPokemonPtr(NULL, arg0);
                fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(pokemonGetJoutaiMsgId(temp_r29))));
                pokemonInitJoutai((Pokemon *) temp_r29);
                fightOutPokemonInitJoutaiDataId(arg0, 0x17U);
                fightOutPokemonResetSeqStatus(arg0, 0U);
                fightSeqCheckSetHensinBuffToMotoPokemon(arg0, 0x7CU);
                fightSeq_CallWazaSeq(WAZA_Dappi);
                return;
            }
            break;
        case 0x3:
            temp_r3 = fightSeqCondChgActTypeToPokemonStatusId(3U);
            temp_r28 = (s8)pokemonGetStatus((Pokemon *) arg0, 0U, temp_r3, 0U);
            if (((s32)temp_r28 < 0xC) && (fightOutPokemon_GetFightoutTurnCount(arg0) != 2)) {
                fightFloor_SetAppointPokemonPtr(NULL, arg0);
                pokemonSetStatus((Pokemon *) arg0, 0U, temp_r3, 0U, (u32) (s8) (temp_r28 + 1));
                UserWork[0x160A4] = 0x11;
                UserWork[0x160A5] = 0;
                fightSeq_CallWazaSeq(WAZA_Kasokusouti);
                return;
            }
            break;
        case 0x36:
            namake = fightOutPokemon_GetNamakeFlag(arg0);
            fightOutPokemon_SetNamakeFlag(arg0, namake == 0 ? 1 : 0);
            break;
        }
    }
}

void fightSeqFightOutPokemonTokuseiCheckTrace(void) {
    fightFloorLoopValidFightOutPokemon(NULL, _fightSeqFightOutPokemonTokuseiCheckTraceSub__FPvUsPv, NULL, 0U);
}

s32 _fightSeqFightOutPokemonTokuseiCheckTraceSub__FPvUsPv(void *rawPokemon, u16 arg1, void *arg2) {
    FightOutPokemon *arg0 = (FightOutPokemon *)rawPokemon;
    FightOutPokemon *temp_r3;
    u16 temp_r31;
    u16 temp_r3_2;

    temp_r31 = fightOutPokemonGetTokuseiDataId(arg0);
    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 1;
    }
    if ((temp_r31 == 0x24) && (fightOutPokemonIsJoutaiDataId(arg0, 0x3CU) == 1)) {
        temp_r3 = fightFloorGetFightOutPokemonPtrRandom(NULL, 1U, 2U, arg0);
        if (fightOutPokemonCheckFightOut(temp_r3) == 1) {
            fightOutPokemonInitJoutaiDataId(arg0, 0x3CU);
            temp_r3_2 = fightOutPokemonGetTokuseiDataId(temp_r3);
            fightOutPokemonSetTokuseiDataId(arg0, temp_r3_2);
            fightFloor_SetAppointPokemonPtr(NULL, arg0);
            fightMsgctrlSetValue(0xDU, (u32)(fightOutPokemonGetNicknamePtr(temp_r3)));
            fightMsgctrlSetValue(0xEU, (u32)(GSmsgGetGSchar(pokemonTokuseiDataBiosGetName(pokemonTokuseiDataBiosGetPtr(temp_r3_2)))));
            fightSeq_CallWazaSeq(WAZA_Trace);
        }
    }
    return 1;
}

void fightSeqFightOutPokemonTokuseiCheckIkaku(s8 arg0) {
    s8 sp8;

    sp8 = arg0;
    fightFloorLoopValidFightOutPokemon(NULL, _fightSeqFightOutPokemonTokuseiCheckIkakuSub__FPvUsPv, &sp8, 0U);
}

s32 _fightSeqFightOutPokemonTokuseiCheckIkakuSub__FPvUsPv(void *rawPokemon, u16 arg1, void *arg2) {
    FightOutPokemon *arg0 = (FightOutPokemon *)rawPokemon;
    u16 temp_r30;

    temp_r30 = fightOutPokemonGetTokuseiDataId(arg0);
    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 1;
    }
    if (*(u8 *)arg2 == 1) {
        arg2 = WAZA_Ikaku;
    } else {
        arg2 = WAZA_IkakuAct;
    }
    if ((temp_r30 == 0x16) && (fightOutPokemonIsJoutaiDataId(arg0, 0x3BU) == 1)) {
        fightOutPokemonInitJoutaiDataId(arg0, 0x3BU);
        fightFloor_SetAppointPokemonPtr(NULL, arg0);
        fightSeq_CallWazaSeq((u8 *)arg2);
    }
    return 1;
}

void fightSeqFightOutPokemonTokuseiCheckAppear(FightOutPokemon *arg0) {
    u16 temp_r3;
    u8 temp_r3_2;

    if ((arg0 != NULL) && (fightOutPokemonCheckFightOut(arg0) != 0)) {
        temp_r3 = fightOutPokemonGetTokuseiDataId(arg0);
        switch ((s32) temp_r3) {                    /* irregular */
        case 0x2:
            if (fightFloorCheckWriteJoutaiDataId(NULL, 0x50) == 2) {
                fightFloorWriteJoutaiDataId(NULL, 0x50, 0);
                fightFloor_SetAppointPokemonPtr(NULL, arg0);
                fightSeq_CallWazaSeq(WAZA_Amehurashi);
                return;
            }
            break;
        case 0x2D:
            if (fightFloorCheckWriteJoutaiDataId(NULL, 0x51) == 2) {
                fightFloorWriteJoutaiDataId(NULL, 0x51, 0);
                fightFloor_SetAppointPokemonPtr(NULL, arg0);
                fightSeq_CallWazaSeq(WAZA_Sunaokosi);
                return;
            }
            break;
        case 0x46:
            if (fightFloorCheckWriteJoutaiDataId(NULL, 0x4F) == 2) {
                fightFloorWriteJoutaiDataId(NULL, 0x4F, 0);
                fightFloor_SetAppointPokemonPtr(NULL, arg0);
                fightSeq_CallWazaSeq(WAZA_Hideri);
                return;
            }
            break;
        case 0x16:
            if (fightOutPokemon_GetDoIkakuFlag(arg0) == 0) {
                if (fightOutPokemonCheckWriteJoutaiDataId(arg0, 0x3BU) == 2) {
                    fightOutPokemonWriteJoutaiDataId(arg0, 0x3BU, 0U);
                }
                fightOutPokemon_SetDoIkakuFlag(arg0, 1U);
                return;
            }
            break;
        case 0x24:
            if (fightOutPokemon_GetDoTraceFlag(arg0) == 0) {
                if (fightOutPokemonCheckWriteJoutaiDataId(arg0, 0x3CU) == 2) {
                    fightOutPokemonWriteJoutaiDataId(arg0, 0x3CU, 0U);
                }
                fightOutPokemon_SetDoTraceFlag(arg0, 1U);
                return;
            }
            break;
        case 0x3B:
            temp_r3_2 = fightSeqTokuseiTenkiyaAct__FP15FightOutPokemon(arg0);
            if (temp_r3_2 != 0) {
                UserWork[0x1609B] = (s8) (temp_r3_2 - 1);
                fightFloor_SetAppointPokemonPtr(NULL, arg0);
                fightSeq_CallWazaSeq(WAZA_Tenkiya);
                return;
            }
            break;
        case 0x4D:
        case 0xD:
            fightSeqFightOutPokemonTokuseiCheckTenkiya();
            break;
        }
    }
}

void fightSeqEventKurein(u8 arg0) {
    f32 position[3];
    f32 rotation[3];
    WazaSequence *temp_r31;
    WazaSequence *temp_r31_2;
    WazaSequence *temp_r31_3;

    switch (arg0) {
    case 0:
        kureinSequencePtr = Sequence_LoadTrainer(0x40U);
        return;
    case 1:
        position[0] = 78.0f;
        position[1] = 0.0f;
        position[2] = 20.0f;
        rotation[0] = 0.0f;
        rotation[1] = -1.5707964f;
        rotation[2] = 0.0f;
        Sequence_SetPosition(kureinSequencePtr, position);
        Sequence_SetRotation(kureinSequencePtr, rotation);
        Sequence_SetVisibility((u32) kureinSequencePtr, 1);
        return;
    case 3:
        Sequence_LoadWaza(kureinSequencePtr, 0xF9U, 4U, 0U);
        WazaSequence_Start(Sequence_GetWaza(kureinSequencePtr, 0xF9U, 4U), 1U);
        return;
    case 4:
        temp_r31 = Sequence_GetWaza(kureinSequencePtr, 0xF9U, 4U);
        battleGridStoreModelVisibilityFlags();
        while (WazaSequence_IsActive(temp_r31) != 0) {
            GSthreadSwitch();
        }
        fightMainSetAllDispFlag(1);
        WazaSequence_Free(temp_r31);
        return;
    case 6:
        Sequence_LoadWaza(kureinSequencePtr, 0x13CU, 4U, 0U);
        WazaSequence_Start(Sequence_GetWaza(kureinSequencePtr, 0x13CU, 4U), 1U);
        return;
    case 7:
        temp_r31_2 = Sequence_GetWaza(kureinSequencePtr, 0x13CU, 4U);
        battleGridStoreModelVisibilityFlags();
        while (WazaSequence_IsActive(temp_r31_2) != 0) {
            GSthreadSwitch();
        }
        fightMainSetAllDispFlag(1);
        WazaSequence_Free(temp_r31_2);
        fightMainAllCamera(0U, 0U);
        return;
    case 5:
        Sequence_LoadWaza(kureinSequencePtr, 0x13CU, 4U, 0U);
        temp_r31_3 = Sequence_GetWaza(kureinSequencePtr, 0x13CU, 4U);
        battleGridStoreModelVisibilityFlags();
        WazaSequence_Start(temp_r31_3, 1U);
        fightMenuOpenMsg(0x5004);
        while (WazaSequence_IsActive(temp_r31_3) != 0) {
            GSthreadSwitch();
        }
        fightMenuCloseMsg();
        WazaSequence_Free(temp_r31_3);
        fightMainAllCamera(0U, 0U);
        /* fallthrough */
    default:
        return;
    }
}

void fightEvtSetSequence(void *arg0) {
    kureinSequencePtr = arg0;
}

void *fightEvtGetSequence(void) {
    return kureinSequencePtr;
}

void fightSeqFightOutPokemonDarkCheckAppear(FightOutPokemon *pokemon,u8 mode) {
    f32 position[3];
    f32 rotation[3];
    u8 fightType=fightFloor_GetFightType(0);
    if(pokemon && fightOutPokemonCheckFightOut(pokemon)!=0 && pokemonIsDarkPokemon(fightOutPokemonGetPokemonPtr(pokemon))!=0){
        FightPokemon *fightPokemon=fightOutPokemon_GetFightPokemonPtr(pokemon);
        if(fightOutPokemonIsGcHeroFightOutPokemon(pokemon)==1){
            if(fightPokemon_GetDarkOutFlag(fightPokemon)==0){
                if(pokemon_GetPokemonDataId(fightOutPokemonGetPokemonPtr(pokemon))!=0xF9)
                    pokemonAddDpFormPokemonDpFilterId(fightOutPokemonGetPokemonPtr(pokemon),0,0);
                fightSeqCheckSetHensinBuffToMotoPokemon(pokemon,0xC5);
                fightMenuFightOutPokemonRenewStatusMenu(pokemon,fightFloor_GetFightType(0),1);
                fightPokemon_SetDarkOutFlag(fightPokemon,1);
                fightSeqCheckSetHensinBuffToMotoFightPokemon(pokemon,0xD1);
            }
        }else if(mode==0){
            WazaSequence *effect;
            FIGHT_TRAINER *trainer=fightFloorGetGcHeroFightTrainerPtr(0);
            u32 trainerSequence=(u32)fightTrainer_GetSequencePtr(trainer);
            fightTrainer_GetFightTrainerDataId(trainer);
            Hero *hero=savedataGetStatus(0,2);
            // Retail only defines this register for styles 1 and 2. Use style 2's
            // model on the otherwise indeterminate missing/unsupported-style path.
            u32 model;
            if(hero){
                if(getHeroStyle__4HeroCFv(hero)==2)model=0x42;
                if(getHeroStyle__4HeroCFv(hero)==1)model=0x43;
            }
            if(fightPokemon_GetDarkOutFlag(fightPokemon)==0 && fightFloor_GetFightKindDoHizukiMiyaburiFlag(0)==1 && trainerSequence){
                miyaburiSequencePtr=Sequence_LoadTrainer(model);
                Sequence_GetPosition((void*)trainerSequence,position);
                Sequence_GetRotation((void*)trainerSequence,rotation);
                Sequence_SetPosition(miyaburiSequencePtr,position);
                Sequence_SetRotation(miyaburiSequencePtr,rotation);
                u16 encounter=fightFloor_GetEncountDataId(0);
                fightMenuFightOutPokemonCloseStatusMenuAnotherMine(0,pokemon,fightType,0,1);
                Sequence_LoadWaza(miyaburiSequencePtr,0xA0,4,0);
                fightOutPokemonDarkPokemonEffect(pokemon,0,0,0);
                effect=Sequence_GetWaza(miyaburiSequencePtr,0xA0,4);
                battleGridBackupModelVisibilityFlags();
                Sequence_SetVisibility(trainerSequence,0);
                battleGridStoreModelVisibilityFlags();
                Sequence_SetVisibility((u32)miyaburiSequencePtr,1);
                WazaSequence_Start(effect,1);
                while(WazaSequence_IsActive(effect)!=0)GSthreadSwitch();
                fightOutPokemonDarkPokemonEffect(pokemon,0,0,1);
                u32 message;
                if(encounter==0xE0)message=0x4FCF;
                else if(encounter==0x191)message=0x5010;
                else message=0x4FCE;
                fightMenuOpenMsg(message);
                fightOutPokemonDarkPokemonEffect(pokemon,0,0,2);
                fightMenuCloseMsg();
                fightPokemon_SetDarkOutFlag(fightPokemon,1);
                fightSeqCheckSetHensinBuffToMotoFightPokemon(pokemon,0xD1);
                fightOutPokemonDarkPokemonEffect(pokemon,0,0,3);
                WazaSequence_Free(effect);
                Sequence_SetVisibility((u32)miyaburiSequencePtr,0);
                battleGridResetModelVisibilityFlags();
                Sequence_SetVisibility(trainerSequence,1);
                Sequence_Free(miyaburiSequencePtr);
                battleGridRestoreModelVisibilityFlags();
            }
        }
    }
}

u8 fightSeqFightOutPokemonTokuseiCheckTenkiya(void) {
    u8 sp8;

    sp8 = 0;
    fightFloorLoopValidFightOutPokemon(NULL, _fightSeqFightOutPokemonTokuseiCheckTenkiyaSub__FPvUsPv, &sp8, 0U);
    return sp8;
}

s32 _fightSeqFightOutPokemonTokuseiCheckTenkiyaSub__FPvUsPv(void *rawPokemon, u16 arg1, void *arg2) {
    FightOutPokemon *arg0 = (FightOutPokemon *)rawPokemon;
    u8 temp_r3;

    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 1;
    }
    temp_r3 = fightSeqTokuseiTenkiyaAct__FP15FightOutPokemon(arg0);
    if (temp_r3 != 0) {
        UserWork[0x1609B] = (s8) (temp_r3 - 1);
        fightFloor_SetAppointPokemonPtr(NULL, arg0);
        fightSeq_CallWazaSeq(WAZA_Tenkiya);
        if (arg2 != NULL) {
            *(u8 *)arg2 = 1;
        }
    }
    return 1;
}

u8 fightSeqTokuseiTenkiyaAct__FP15FightOutPokemon(FightOutPokemon *arg0) {
    u16 temp_r3;
    u8 var_r30;
    u8 temp_r3_2;
    u16 temp_r30;

    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 0U;
    }
    temp_r30 = figthOutPokemonGetPokemonDataId(arg0);
    temp_r3 = fightOutPokemonGetTokuseiDataId(arg0);
    if ((temp_r30 != 0x181) || (temp_r3 != 0x3B)) {
        return 0U;
    }
    temp_r3_2 = (u8)fightFloorGetNowTenkouDataId(NULL, 1U);
    var_r30 = 0;
    if (((temp_r3_2 == 0) || (temp_r3_2 == 3) || (temp_r3_2 == 5)) && (fightOutPokemonIsZokuseiDataId(arg0, 0U) == 0)) {
        var_r30 = 0;
        while (var_r30 < 2U) {
            fightOutPokemonSetZokuseiDataId(arg0, var_r30, 0U);
            var_r30 += 1;
        }
        var_r30 = 1;
    }
    if ((temp_r3_2 == 1) && (fightOutPokemonIsZokuseiDataId(arg0, 0xAU) == 0)) {
        var_r30 = 0;
        while (var_r30 < 2U) {
            fightOutPokemonSetZokuseiDataId(arg0, var_r30, 0xAU);
            var_r30 += 1;
        }
        var_r30 = 2;
    }
    if ((temp_r3_2 == 2) && (fightOutPokemonIsZokuseiDataId(arg0, 0xBU) == 0)) {
        var_r30 = 0;
        while (var_r30 < 2U) {
            fightOutPokemonSetZokuseiDataId(arg0, var_r30, 0xBU);
            var_r30 += 1;
        }
        var_r30 = 3;
    }
    if ((temp_r3_2 == 4) && (fightOutPokemonIsZokuseiDataId(arg0, 0xFU) == 0)) {
        var_r30 = 0;
        while (var_r30 < 2U) {
            fightOutPokemonSetZokuseiDataId(arg0, var_r30, 0xFU);
            var_r30 += 1;
        }
        var_r30 = 4;
    }
    return var_r30;
}

s32 fightSeqCheckDarkPokemonJoutaiHyperAct(FightOutPokemon *arg0, u8 arg1) {
    u16 temp_r3;
    u8 temp_r31;
    u32 temp_r3_2;
    u32 hyperChance;
    FightOutPokemon *temp_r29_2;
    FightOutPokemon *temp_r29_3;
    FightOutPokemon *temp_r29_4;
    u32 temp_r0;

    temp_r31 = fightFloor_GetFightType(NULL);
    if (arg0 == NULL) {
        return 0;
    }
    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 0;
    }
    if (fightOutPokemonIsGcHeroFightOutPokemon(arg0) == 0) {
        return 0;
    }
    if (fightFloor_GetFightKindDarkpokemonHypermodeFlag(NULL) == 0) {
        return 0;
    }
    if (pokemonIsDarkPokemon(fightOutPokemonGetPokemonPtr(arg0)) == 0) {
        return 0;
    }
    fightOutPokemon_GetSequencePtr(arg0);
    if (arg1 == 0) {
        if (fightOutPokemonIsJoutaiDataId(arg0, 0x3EU) == 1) {
            return 0;
        }
        if (fightOutPokemonIsJoutaiDataId(arg0, 8U) == 1) {
            return 0;
        }
        hyperChance = pokemonGetDarkPokemonHyperJoutaiKakuritu(fightOutPokemonGetPokemonPtr(arg0));
        fightOutPokemon_GetUseWazaDataId(arg0);
        if (HSD_Rand() % 100 < (u8)hyperChance) {
            fightOutPokemonDarkPokemonEffect(arg0, 1U, 1U, 0U);
            temp_r29_2 = fightFloor_GetAttackPokemonPtr(NULL);
            fightFloor_SetAttackPokemonPtr(NULL, (u8 *) arg0);
            if (fightOutPokemonCheckWriteJoutaiDataId(arg0, 0x3EU) == 2) {
                fightOutPokemonWriteJoutaiDataId(arg0, 0x3EU, 0U);
            }
            fightSeqCheckSetHensinBuffToMotoPokemon(arg0, 0xC8U);
            fightOutPokemonDarkPokemonEffect(arg0, 1U, 1U, 1U);
            fightMenuFightOutPokemonRenewStatusMenu(arg0, temp_r31, 1U);
            fightMenuOpenMsg(0x4FE2);
            fightOutPokemonDarkPokemonEffect(arg0, 1U, 1U, 2U);
            fightMenuCloseMsg();
            fightMenuFightOutPokemonCloseStatusMenu(arg0, temp_r31, 0U);
            fightFloor_SetAttackPokemonPtr(NULL, (u8 *) temp_r29_2);
            fightOutPokemonDarkPokemonEffect(arg0, 1U, 1U, 3U);
        } else {
            return 0;
        }
    } else if (arg1 == 1) {
        if (fightOutPokemonIsJoutaiDataId(arg0, 0x3EU) == 0) {
            return 0;
        }
        fightOutPokemonDarkPokemonEffect(arg0, 0U, 2U, 0U);
        temp_r29_3 = fightFloor_GetAttackPokemonPtr(NULL);
        fightFloor_SetAttackPokemonPtr(NULL, (u8 *) arg0);
        fightOutPokemonDarkPokemonEffect(arg0, 0U, 2U, 1U);
        fightMenuFightOutPokemonOpenStatusMenu(arg0, temp_r31, 1U);
        fightMenuFightOutPokemonCloseStatusMenuAnotherMine(0, arg0, temp_r31, 0U, 1U);
        fightMenuOpenMsg(0x4FE3);
        fightOutPokemonDarkPokemonEffect(arg0, 0U, 2U, 2U);
        fightMenuCloseMsg();
        fightMenuFightOutPokemonCloseStatusMenu(arg0, temp_r31, 0U);
        fightFloor_SetAttackPokemonPtr(NULL, (u8 *) temp_r29_3);
        fightOutPokemonDarkPokemonEffect(arg0, 0U, 2U, 3U);
    } else if (arg1 == 2) {
        if (fightOutPokemonIsJoutaiDataId(arg0, 0x3EU) == 0) {
            return 0;
        }
        if (HSD_Rand() % 256 != 0) {
            return 0;
        }
        if (fightOutPokemonIsJoutaiDataId(arg0, 8U) == 1) temp_r31 = (u8)temp_r31;
        fightOutPokemonDarkPokemonKaijoEffect(arg0, 1U, 1U, 0U, 0, 0U);
        temp_r29_4 = fightFloor_GetAttackPokemonPtr(NULL);
        fightFloor_SetAttackPokemonPtr(NULL, (u8 *) arg0);
        fightOutPokemonInitJoutaiDataId(arg0, 0x3EU);
        fightOutPokemonInitJoutaiDataId(arg0, 8U);
        fightOutPokemonInitJoutaiDataId(arg0, 0x17U);
        fightSeqCheckSetHensinBuffToMotoPokemon(arg0, 0xC8U);
        fightSeqCheckSetHensinBuffToMotoPokemon(arg0, 0x7CU);
        fightOutPokemonDarkPokemonKaijoEffect(arg0, 1U, 1U, 0U, 0x4FD7, 1U);
        fightOutPokemonDarkPokemonKaijoEffect(arg0, 1U, 1U, 0U, 0, 2U);
        fightMenuCloseMsg();
        fightMenuFightOutPokemonCloseStatusMenu(arg0, temp_r31, 0U);
        fightFloor_SetAttackPokemonPtr(NULL, (u8 *) temp_r29_4);
        fightOutPokemonDarkPokemonKaijoEffect(arg0, 1U, 1U, 0U, 0, 3U);
    }
    return 1;
}

static inline s32 nemuriInc(u16 t) { return t == 0x30 ? 2 : 1; }
u8 fightSeqAttackPokemonJoutaiCheck(void) {
    u16 temp_r4;
    FightOutPokemon *temp_r3;
    u16 var_r30;
    u16 temp_r3_2;
    s8 temp_r3_5;
    FightOutPokemon *temp_r3_6;
    SeqServerWork *temp_r29;
    FightWaza *temp_r28;
    u8 temp_r27;
    u16 temp_r26;
    u16 temp_r25;
    u16 temp_r24;
    void *temp_r23;
    u8 var_r22;
    s8 temp_r22;
    s8 temp_r22_2;
    s32 temp_r22_3;
    FightOutPokemon *var_r21;
    s32 temp_r21;

    temp_r3 = (FightOutPokemon *)fightTargetGetPtrAsNowFightType(0x11U, NULL);
    temp_r28 = fightOutPokemon_GetFightWazaPtr(temp_r3);
    temp_r23 = fightTargetGetPtrAsNowFightType(2U, temp_r3);
    temp_r25 = fightOutPokemonGetTokuseiDataId(temp_r3);
    var_r30 = fightOutPokemon_GetUseWazaDataId(temp_r3);
    temp_r24 = wazaDB_GetIryoku(var_r30);
    temp_r26 = wazaDB_GetSeqId(var_r30);
    var_r22 = 0;
    temp_r27 = fightFloor_GetFightType(NULL);
    temp_r29 = &ServerWork;
loop_1:
    switch (fightseq_attack_pokemon_joutai_check_buff) {
    case 0:
        fightOutPokemonInitJoutaiDataId(temp_r3, 0x15U);
        fightOutPokemonInitJoutaiDataId(temp_r3, 0x28U);
        fightseq_attack_pokemon_joutai_check_buff += 1;
        break;
    case 1:
        if (fightOutPokemonIsJoutaiDataId(temp_r3, 8U) == 1) {
            if (fightSeqSawaguCheck((u8 *) temp_r3) != 0) {
                fightOutPokemonInitJoutaiDataId(temp_r3, 8U);
                fightOutPokemonInitJoutaiDataId(temp_r3, 0x17U);
                temp_r29->flags[5] = 1;
                fightSeq_CallWazaSeq(WAZA_Mezame);
                var_r22 = 2;
            } else {
                temp_r21 = ((s32 (*)(FightOutPokemon *, u16))fightOutPokemonGetNowKaisuuJoutaiDataId)(temp_r3, 8U) + nemuriInc(temp_r25);
                if ((s8)temp_r21 >= (s8)fightOutPokemonGetKaisuuJoutaiDataId(temp_r3, 8U)) {
                    fightOutPokemonInitJoutaiDataId(temp_r3, 8U);
                    fightOutPokemonInitJoutaiDataId(temp_r3, 0x17U);
                } else {
                    ((void (*)(FightOutPokemon *, u16, s32))fightOutPokemonSetNowKaisuuJoutaiDataId)(temp_r3, 8U, temp_r21);
                }
                if (fightOutPokemonIsJoutaiDataId(temp_r3, 8U) == 1) {
                    if ((var_r30 != 0xAD) && (var_r30 != 0xD6)) {
                        ServerStatusFlag |= 0x80000;
                        fightSeq_JumpWazaSeq(WAZA_Nemuru);
                        var_r22 = 2;
                    }
                } else {
                    temp_r29->flags[5] = 0;
                    fightSeq_CallWazaSeq(WAZA_Mezame);
                    var_r22 = 2;
                }
            }
        }
        fightseq_attack_pokemon_joutai_check_buff += 1;
        break;
    case 2:
        if (fightOutPokemonIsJoutaiDataId(temp_r3, 7U) == 1) {
            if ((HSD_Rand() % 5) != 0) {
                if (temp_r26 != 0x7D) {
                    ServerStatusFlag |= 0x80000;
                    fightSeq_JumpWazaSeq(WAZA_Koori);
                    goto block_22;
                }
                fightseq_attack_pokemon_joutai_check_buff += 1;
            } else {
                fightOutPokemonInitJoutaiDataId(temp_r3, 7U);
                temp_r29->flags[5] = 0;
                fightSeq_CallWazaSeq(WAZA_Melt);
block_22:
                var_r22 = 2;
                goto block_23;
            }
        } else {
block_23:
            fightseq_attack_pokemon_joutai_check_buff += 1;
        }
        break;
    case 3:
        if ((temp_r25 == 0x36) && (fightOutPokemon_GetNamakeFlag(temp_r3) != 0)) {
            if (fightWazaCheckWriteJoutaiDataId(temp_r28, 0x40U) == 2) {
                fightWazaWriteJoutaiDataId(temp_r28, 0x40U, 0U);
            }
            fightOutPokemonInitJoutaiKeep(temp_r3);
            ServerStatusFlag |= 0x80000;
            temp_r29->flags[5] = 0;
            fightSeq_JumpWazaSeq(WAZA_Namakeru);
            var_r22 = 1;
        }
        fightseq_attack_pokemon_joutai_check_buff += 1;
        break;
    case 4:
        if (fightOutPokemonIsJoutaiDataId(temp_r3, 0x12U) == 1) {
            fightOutPokemonInitJoutaiDataId(temp_r3, 0x12U);
            fightOutPokemonInitJoutaiKeep(temp_r3);
            ServerStatusFlag |= 0x80000;
            fightSeq_JumpWazaSeq(WAZA_Handou);
            var_r22 = 1;
        }
        fightseq_attack_pokemon_joutai_check_buff += 1;
        break;
    case 5:
        if (fightOutPokemonIsJoutaiDataId(temp_r3, 0x11U) == 1) {
            fightOutPokemonInitJoutaiDataId(temp_r3, 0x11U);
            fightOutPokemon_SetHirumuNoAttackFlag(temp_r3, 1U);
            fightOutPokemonInitJoutaiKeep(temp_r3);
            ServerStatusFlag |= 0x80000;
            fightSeq_JumpWazaSeq(WAZA_Hirumu);
            var_r22 = 1;
        }
        fightseq_attack_pokemon_joutai_check_buff += 1;
        break;
    case 6:
        if ((fightOutPokemonIsJoutaiDataId(temp_r3, 0x29U) == 1) && (temp_r4 = fightOutPokemonGetIdBuffJoutaiDataId(temp_r3, 0x29U), temp_r4 == var_r30) && (var_r30 != 0) && (var_r30 != 0x176)) {
            fightOutPokemonInitJoutaiKeep(temp_r3);
            fightOutPokemon_SetKanashibariNoAttackFlag(temp_r3, 1U);
            ServerStatusFlag |= 0x80000;
            fightMsgctrlSetValue(0x11U, (u32)((u32) temp_r3));
            fightSeq_JumpWazaSeq(WAZA_Kanashibari);
            var_r22 = 1;
        }
        fightseq_attack_pokemon_joutai_check_buff += 1;
        break;
    case 7:
        if ((fightOutPokemonIsJoutaiDataId(temp_r3, 0x30U) == 1) && (temp_r24 == 0)) {
            fightOutPokemonInitJoutaiKeep(temp_r3);
            fightOutPokemon_SetChouhatsuNoAttackFlag(temp_r3, 1U);
            ServerStatusFlag |= 0x80000;
            fightMsgctrlSetValue(0x11U, (u32)((u32) temp_r3));
            fightSeq_JumpWazaSeq(WAZA_Chouhatsu2);
            var_r22 = 1;
        }
        fightseq_attack_pokemon_joutai_check_buff += 1;
        break;
    case 8:
        if (((u8 (*)(void *, FightOutPokemon *, u16))fightFloorCheckHuuinWazaFightOutPokemon)(NULL, temp_r3, var_r30) == 1) {
            fightOutPokemonInitJoutaiKeep(temp_r3);
            fightOutPokemon_SetHuuinNoAttackFlag(temp_r3, 1U);
            ServerStatusFlag |= 0x80000;
            fightMsgctrlSetValue(0x11U, (u32)((u32) temp_r3));
            fightSeq_JumpWazaSeq(WAZA_Huuin);
            var_r22 = 1;
        }
        fightseq_attack_pokemon_joutai_check_buff += 1;
        break;
    case 9:
        if (fightOutPokemonIsJoutaiDataId(temp_r3, 9U) == 1) {
            temp_r22 = fightOutPokemonGetNowKaisuuJoutaiDataId(temp_r3, 9U);
            if (temp_r22 >= (s8)fightOutPokemonGetKaisuuJoutaiDataId(temp_r3, 9U)) {
                fightOutPokemonInitJoutaiDataId(temp_r3, 9U);
                fightSeq_CallWazaSeq(WAZA_KonranEnd);
            } else {
                fightOutPokemonSetNowKaisuuJoutaiDataId(temp_r3, 9U, (s8) (temp_r22 + 1));
                if (HSD_Rand() & 1) {
                    temp_r29->flags[5] = 0;
                    fightSeq_CallWazaSeq(WAZA_Konran);
                } else {
                    temp_r29->flags[5] = 1;
                    fightFloor_SetDefPokemonAndAtkFightWazaTargetId(NULL, temp_r3);
                    temp_r22_3 = fightSeqWazaDamageCalc(temp_r3, temp_r3, (FightSide*)temp_r23, 1, 40, -1);
                    fightWaza_SetDamage(temp_r28, temp_r22_3);
                    fightOutPokemon_SetKonranMyselfAttackFlag(temp_r3, 1U);
                    ServerStatusFlag |= 0x80000;
                    fightSeq_JumpWazaSeq(WAZA_Konran);
                }
            }
            var_r22 = 1;
        }
        fightseq_attack_pokemon_joutai_check_buff += 1;
        break;
    case 10:
        if (fightOutPokemonIsJoutaiDataId(temp_r3, 5U) == 1) {
            if (HSD_Rand() % 4 == 0) {
                fightOutPokemon_SetMahiNoAttackFlag(temp_r3, 1U);
                fightOutPokemonInitJoutaiKeep(temp_r3);
                ServerStatusFlag |= 0x80000;
                fightSeq_JumpWazaSeq(WAZA_Mahi);
                var_r22 = 1;
            }
        }
        fightseq_attack_pokemon_joutai_check_buff += 1;
        break;
    case 11:
        if (fightOutPokemonIsJoutaiDataId(temp_r3, 0xAU) == 1) {
            temp_r3_6 = fightTargetGetRelativeHostSideFightTargetIdToTragetPtr(fightOutPokemonGetUserFightTargetIdJoutaiDataId(temp_r3, 0xAU), (u16) temp_r27);
            fightFloor_SetAppointPokemonPtr(NULL, temp_r3_6);
            if (HSD_Rand() & 1) {
                fightSeq_CallWazaSeq(WAZA_Meromero);
            } else {
                fightOutPokemonInitJoutaiKeep(temp_r3);
                fightOutPokemon_SetMeroMeroNoAttackFlag(temp_r3, 1U);
                ServerStatusFlag |= 0x80000;
                fightSeq_CallWazaSeq(WAZA_Meromero);
                fightSeq_JumpWazaSeq(WAZA_MeromeroNext);
            }
            var_r22 = 1;
        }
        fightseq_attack_pokemon_joutai_check_buff += 1;
        break;
    case 12:
        if (fightOutPokemonIsJoutaiDataId(temp_r3, 0xCU) == 1) {
            temp_r22_2 = fightOutPokemonGetNowKaisuuJoutaiDataId(temp_r3, 0xCU);
            if ((s8) (temp_r22_2 + 1) >= (s8)fightOutPokemonGetKaisuuJoutaiDataId(temp_r3, 0xCU)) {
                fightOutPokemonInitJoutaiDataId(temp_r3, 0xCU);
                fightOutPokemonInitJoutaiDataId(temp_r3, 0x22U);
                ServerStatusFlag |= 0x02000000;
                temp_r22_3 = fightOutPokemon_GetGamanDamageValue(temp_r3);
                var_r21 = fightTargetGetRelativeHostSideFightTargetIdToTragetPtr(((u32 (*)(FightOutPokemon *))fightOutPokemon_GetGamanDamageTargetId)(temp_r3), (u16) temp_r27);
                if (((s16) temp_r22_3 != 0) && ((fightWazaSetUseWazaStatus(temp_r28, 0x75), var_r30 = fightOutPokemon_GetUseWazaDataId(temp_r3), fight_seq_gaman_damage = (s16) temp_r22_3 * 2, ((fightOutPokemonCheckFightOut((FightOutPokemon *) var_r21) == 0) == 0)) || (var_r21 = fightSeqSelectDefensePokemonPtr(temp_r3, var_r30, temp_r27, NULL, 1U, 1U, 0), ((fightOutPokemonCheckFightOut((FightOutPokemon *) var_r21) == 0) == 0)))) {
                    fightFloor_SetDefPokemonAndAtkFightWazaTargetId(NULL, (FightOutPokemon *) var_r21);
                    fightSeq_JumpWazaSeq(WAZA_GamanOff);
                } else {
                    fightSeq_JumpWazaSeq(WAZA_GamanFaild);
                }
            } else {
                fightOutPokemonSetNowKaisuuJoutaiDataId(temp_r3, 0xCU, (s8) (temp_r22_2 + 1));
                fightSeq_JumpWazaSeq(WAZA_Gaman);
            }
            var_r22 = 1;
        }
        fightseq_attack_pokemon_joutai_check_buff += 1;
        break;
    case 13:
        if (fightOutPokemonIsJoutaiDataId(temp_r3, 7U) == 1) {
            if (temp_r26 == 0x7D) {
                fightOutPokemonInitJoutaiDataId(temp_r3, 7U);
                temp_r29->flags[5] = 1;
                fightSeq_CallWazaSeq(WAZA_Melt);
            }
            var_r22 = 2;
        }
        fightseq_attack_pokemon_joutai_check_buff += 1;
        break;
    case 15:
        break;
    case 14:
        fightseq_attack_pokemon_joutai_check_buff += 1;
        break;
    }
    if (((u8) fightseq_attack_pokemon_joutai_check_buff != 0xF) && (var_r22 == 0)) {
        goto loop_1;
    }
    if (var_r22 == 2) {
        fightSeqCheckSetHensinBuffToMotoPokemon(temp_r3, 0x7CU);
    }
    return var_r22;
}

s32 fightSeqWazaOutBeforeCheckSub(FightOutPokemon *arg0) {
    if ((fightOutPokemonIsJoutaiDataId(arg0, 0x13U) == 1) && (fightOutPokemon_GetMotoWazaDataId(arg0) != 0x63)) {
        fightOutPokemonInitJoutaiDataId(arg0, 0x13U);
    }
    return 1;
}

void fightSeqGetExpCheck(void) {
    fightFloorLoopValidFightOutPokemon(NULL, _fightSeqGetExpCheckSub__FPvUsPv, NULL, 0U);
    fightSeqCheckZenmetu();
}

void fightSeqCheckZenmetu(void) {
    fightSeq_CallWazaSeq(WAZA_Zenmetsu);
    fightSeqFightOutPokemonTokuseiCheckIkaku(1);
    fightSeqFightOutPokemonTokuseiCheckTrace();
    fightFloorLoopValidFightOutPokemon(NULL, _fightSeqGetExpCheckSubSoubiItemCheckTurn__FPvUsPv, NULL, 0U);
    fightSeqFightOutPokemonTokuseiCheckTenkiya();
}

s32 _fightSeqGetExpCheckSubSoubiItemCheckTurn__FPvUsPv(void *rawPokemon, u16 arg1, void *arg2) {
    FightOutPokemon *arg0 = (FightOutPokemon *)rawPokemon;
    FightOutPokemon *temp_r30;

    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 1;
    }
    temp_r30 = fightFloor_GetAttackPokemonPtr(NULL);
    fightFloor_SetAttackPokemonPtr(NULL, (u8 *) arg0);
    fightSeqSoubiItemCheckTurn(arg0, 1U);
    fightFloor_SetAttackPokemonPtr(NULL, (u8 *) temp_r30);
    return 1;
}

s32 _fightSeqGetExpCheckSub__FPvUsPv(void *rawPokemon, u16 arg1, void *arg2) {
    FightOutPokemon *arg0 = (FightOutPokemon *)rawPokemon;
    if (fightOutPokemon_GetKizetuFlag(arg0) == 1) {
        fightFloor_SetKizetuPokemonPtr(NULL, arg0);
        fightFloor_SetDefensePokemonPtr(NULL, (u8 *) arg0);
        fightSeq_CallWazaSeq(WAZA_GetEXP);
    }
    return 1;
}

void fightSeqSideJoutaiCheck2(void) {
    fightFloorLoopValidFightOutPokemon(NULL, _SideConditionCheck2SubMiraiyoti__FPvUsPv, NULL, 0U);
    wazaSequenceSysFreeAllWaza();
    fightFloorLoopValidFightOutPokemon(NULL, _SideConditionCheck2SubHorobinouta__FPvUsPv, NULL, 1U);
    wazaSequenceSysFreeAllWaza();
}

s32 _SideConditionCheck2SubHorobinouta__FPvUsPv(void *rawPokemon, u16 arg1, void *arg2) {
    FightOutPokemon *arg0 = (FightOutPokemon *)rawPokemon;
    u8 *var_r3;
    s8 temp_r31;
    u32 temp_r30;
    FightWaza *temp_r27;

    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(arg0, 0x1EU) == 1) {
        temp_r30 = fightOutPokemonGetKaisuuJoutaiDataId(arg0, 0x1EU);
        temp_r31 = fightOutPokemonGetNowKaisuuJoutaiDataId(arg0, 0x1EU);
        fightFloor_SetAttackPokemonPtr(NULL, (u8 *) arg0);
        temp_r27 = fightOutPokemon_GetFightWazaPtr(arg0);
        fightMsgctrlSetValue(0x2FU, (u32)((s8) temp_r30 - temp_r31));
        if (temp_r31 >= (s8) temp_r30) {
            fightWaza_SetDamage(temp_r27, (u32) pokemon_GetHp(fightOutPokemonGetPokemonPtr(arg0)));
            fightOutPokemonInitJoutaiDataId(arg0, 0x1EU);
            var_r3 = WAZA_Horobinouta;
        } else {
            fightOutPokemonSetNowKaisuuJoutaiDataId(arg0, 0x1EU, (s8) (temp_r31 + 1));
            var_r3 = WAZA_Horobinoutaing;
        }
        fightSeq_CallWazaSeq(var_r3);
        fightSeqGetExpCheck();
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    return 1;
}

s32 _SideConditionCheck2SubMiraiyoti__FPvUsPv(void *rawPokemon, u16 arg1, void *arg2) {
    FightWaza *temp_r3_3;
    u32 temp_r28;
    u16 temp_r30;
    FightOutPokemon *arg0 = (FightOutPokemon *)rawPokemon;
    s8 temp_r3;
    FightOutPokemon *var_r29;
    u32 temp_r29;
    FightWaza savedWaza;
    u16 temp_r27;

    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(arg0, 0x34U) == 1) {
        temp_r29 = fightOutPokemonGetKaisuuJoutaiDataId(arg0, 0x34U);
        temp_r3 = fightOutPokemonGetNowKaisuuJoutaiDataId(arg0, 0x34U);
        if (temp_r3 >= (s8) temp_r29) {
            temp_r28 = fightOutPokemonGetBuffJoutaiDataId(arg0, 0x34U);
            temp_r27 = fightOutPokemonGetIdBuffJoutaiDataId(arg0, 0x34U);
            var_r29 = fightTargetGetRelativeHostSideFightTargetIdToTragetPtr(fightOutPokemonGetUserFightTargetIdJoutaiDataId(arg0, 0x34U), arg1);
            if (fightOutPokemonCheckFightOut(var_r29) == 0) {
                var_r29 = (FightOutPokemon *)fightTargetGetPtrAsNowFightType(0xEU, (FightOutPokemon *) var_r29);
            }
            if ((u16) temp_r27 == 0xF8) {
                ServerWork.flags[5] = 0;
            } else {
                ServerWork.flags[5] = 1;
            }
            fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(wazaDB_GetName(temp_r27))));
            fightFloor_SetDefensePokemonPtr(NULL, (u8 *) arg0);
            arg1 = fightTargetGetTragetPtrToRelativeHostSideFightTargetId((FightOutPokemon *) arg0, arg1);
            fightFloor_SetAttackPokemonPtr(NULL, (u8 *) var_r29);
            temp_r3_3 = fightOutPokemon_GetFightWazaPtr((FightOutPokemon *) var_r29);
            fightWazaBiosCopy(&savedWaza, temp_r3_3);
            fightWazaCreate(temp_r3_3, -1, temp_r27, arg1, 0);
            fightWaza_SetDamage(temp_r3_3, temp_r28);
            fightOutPokemon_SetKaigaraDamageValue(arg0, 0xFFFF);
            fightOutPokemonInitJoutaiDataId(arg0, 0x34U);
            fightSeq_CallWazaSeq(WAZA_Miraiyochi);
            fightWazaBiosCopy(temp_r3_3, &savedWaza);
            fightSeqGetExpCheck();
        } else {
            fightOutPokemonSetNowKaisuuJoutaiDataId(arg0, 0x34U, (s8) (temp_r3 + 1));
        }
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    return 1;
}

void fightSeqSideJoutaiCheck(void) {
    fightFloorLoopValidFightOutPokemon(NULL, _fightSeqSideJoutaiCheckSub__FPvUsPv, NULL, 1U);
}

s32 _fightSeqSideJoutaiCheckSub__FPvUsPv(void *rawPokemon, u16 fightType, void *context) {
    FightOutPokemon *active = (FightOutPokemon *)rawPokemon;
    u8 *sequence;
    s32 elapsed;
    struct {
        s8 turns;
        u16 moveId;
    } effect;
    u32 targetId;
    FightWaza *waza;
    Pokemon *pokemon;
    u16 ability;
    u32 damageCount;

    if (fightGetFightResultId() != 0) {
        return 0;
    }
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    fightFloor_SetAttackPokemonPtr(NULL, (u8 *) active);
    pokemon = fightOutPokemonGetPokemonPtr(active);
    waza = fightOutPokemon_GetFightWazaPtr(active);
    ability = fightOutPokemonGetTokuseiDataId(active);
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if ((fightOutPokemonIsJoutaiDataId(active, 0x25U) == 1) && (fightOutPokemonIsHpMantan(active) == 0)) {
        fightWaza_SetDamage(waza, (u32) -(s32) fightOutPokemonMaxHpWaruValue(active, 0x10U));
        fightSeq_CallWazaSeq(WAZA_Newoharu);
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    fightSeqFightOutPokemonTokuseiCheckTurn__FP15FightOutPokemon(active);
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    fightSeqSoubiItemCheckTurn(active, 0U);
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    fightSeqSoubiItemCheckTurn(active, 1U);
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 0x1CU) == 1) {
        targetId = fightOutPokemonGetUserFightTargetIdJoutaiDataId(active, 0x1CU);
        if ((u16) targetId != 0) {
            FightOutPokemon *target = fightTargetGetRelativeHostSideFightTargetIdToTragetPtr(targetId, fightType);
            if ((target != NULL) && (fightOutPokemonCheckFightOut(target) == 1)) {
                fightFloor_SetDefPokemonAndAtkFightWazaTargetId(NULL, target);
                fightWaza_SetDamage(waza, (u32) fightOutPokemonMaxHpWaruValue(active, 8U));
                UserWork[0x160A4] = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(target, fightType);
                UserWork[0x160A5] = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(active, fightType);
                fightSeq_CallWazaSeq(WAZA_Yadorigi);
            }
        }
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 3U) == 1) {
        fightWaza_SetDamage(waza, (u32) fightOutPokemonMaxHpWaruValue(active, 8U));
        fightSeq_CallWazaSeq(WAZA_Dokudoku);
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 4U) == 1) {
        damageCount = fightOutPokemonGetCountAsJoutaiDataId(active, 4U);
        u16 baseDamage = fightOutPokemonMaxHpWaruValue(active, 0x10U);
        fightWaza_SetDamage(waza, baseDamage * (s16) damageCount);
        fightOutPokemonWriteJoutaiDataId(active, 4U, 0U);
        fightSeqCheckSetHensinBuffToMotoPokemon(active, 0x7CU);
        fightSeq_CallWazaSeq(WAZA_Dokudoku);
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 6U) == 1) {
        fightWaza_SetDamage(waza, (u32) fightOutPokemonMaxHpWaruValue(active, 8U));
        fightSeq_CallWazaSeq(WAZA_Yakedo);
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 0x17U) == 1) {
        if (fightOutPokemonIsJoutaiDataId(active, 8U) == 1) {
            fightWaza_SetDamage(waza, (u32) fightOutPokemonMaxHpWaruValue(active, 4U));
            fightSeq_CallWazaSeq(WAZA_Akumu);
        } else {
            fightOutPokemonInitJoutaiDataId(active, 0x17U);
        }
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 0x18U) == 1) {
        fightWaza_SetDamage(waza, (u32) fightOutPokemonMaxHpWaruValue(active, 4U));
        fightSeq_CallWazaSeq(WAZA_Noroi);
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 0xEU) == 1) {
        effect.turns = fightOutPokemonGetNowKaisuuJoutaiDataId(active, 0xEU);
        effect.moveId = fightOutPokemonGetIdBuffJoutaiDataId(active, 0xEU);
        fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(wazaDB_GetName(effect.moveId))));
        if (effect.turns >= (s8)fightOutPokemonGetKaisuuJoutaiDataId(active, 0xEU)) {
            fightOutPokemonInitJoutaiDataId(active, 0xEU);
            sequence = WAZA_ShimeEnd;
        } else {
            UserWork[0x160A4] = (s8) effect.moveId;
            UserWork[0x160A5] = (u8) (effect.moveId >> 8U);
            fightWaza_SetDamage(waza, (u32) fightOutPokemonMaxHpWaruValue(active, 0x10U));
            fightOutPokemonSetNowKaisuuJoutaiDataId(active, 0xEU, (s8) (effect.turns + 1));
            sequence = WAZA_Shime;
        }
        fightSeq_CallWazaSeq(sequence);
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 0x3EU) == 1) {
        s32 damage = fightOutPokemonMaxHpWaruValue(active, 0x10U);
        damage += HSD_Rand() % 3 - 1;
        if (damage <= 0) {
            damage = 1;
        }
        fightWaza_SetDamage(waza, (u32) damage);
        fightSeq_CallWazaSeq(WAZA_Revers);
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 0xBU) == 1) {
        fightFloorLoopValidFightOutPokemon(NULL, _fightSeqSideJoutaiCheckSubSawagu__FPvUsPv, NULL, 0U);
        fightFloor_SetAttackPokemonPtr(NULL, (u8 *) active);
        s8 currentTurns = fightOutPokemonGetNowKaisuuJoutaiDataId(active, 0xBU);
        s8 duration = fightOutPokemonGetKaisuuJoutaiDataId(active, 0xBU);
        if ((s8) (currentTurns + 1) >= duration) {
            fightOutPokemonInitJoutaiDataId(active, 0xBU);
        } else {
            fightOutPokemonSetNowKaisuuJoutaiDataId(active, 0xBU, (s8) (currentTurns + 1));
        }
        if (fightOutPokemonCheckNoAttackFlag(active) == 1) {
block_64:
            fightOutPokemonInitJoutaiKeep(active);
            ServerWork.flags[5] = 1;
        } else {
            if (fightOutPokemonIsJoutaiDataId(active, 0xBU) != 1) {
                goto block_64;
            }
            fightOutPokemonWriteJoutaiDataId(active, 0x22U, 0U);
            ServerWork.flags[5] = 0;
        }
        fightSeq_CallWazaSeq(WAZA_Sawagu);
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 0xDU) == 1) {
        s8 currentTurns = fightOutPokemonGetNowKaisuuJoutaiDataId(active, 0xDU);
        s8 duration = fightOutPokemonGetKaisuuJoutaiDataId(active, 0xDU);
        if ((s8) (currentTurns + 1) >= duration) {
            fightOutPokemonInitJoutaiDataId(active, 0xDU);
        } else {
            fightOutPokemonSetNowKaisuuJoutaiDataId(active, 0xDU, (s8) (currentTurns + 1));
        }
        if (fightOutPokemonCheckNoAttackFlag(active) == 1) {
            fightOutPokemonInitJoutaiKeep(active);
        } else if ((fightOutPokemonIsJoutaiDataId(active, 0xDU) == 0) && (fightOutPokemonIsJoutaiDataId(active, 0x22U) == 1)) {
            fightOutPokemonInitJoutaiDataId(active, 0x22U);
            if (fightOutPokemonIsJoutaiDataId(active, 9U) == 0) {
                u8 *savedSequence = TSUIKASeqTbl[7];
                ServerWork.flags[3] = 0x47;
                TSUIKASeqTbl[7] = WAZA_Null;
                u8 *resumeSequence = fightSeq_GetWazaSeq();
                fightSeqTuikaAct(1U, 0U);
                fightSeq_JumpWazaSeq(resumeSequence);
                TSUIKASeqTbl[7] = savedSequence;
                if (fightOutPokemonIsJoutaiDataId(active, 9U) == 1) {
                    fightSeq_CallWazaSeq(WAZA_AbareruEnd);
                }
            }
        }
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 0x29U) == 1) {
        effect.turns = fightOutPokemonGetNowKaisuuJoutaiDataId(active, 0x29U);
        effect.moveId = fightOutPokemonGetIdBuffJoutaiDataId(active, 0x29U);
        elapsed = effect.turns;
        fightOutPokemonSetNowKaisuuJoutaiDataId(active, 0x29U, (s8) (elapsed + 1));
        if (pokemonSearchWazaDataId(pokemon, effect.moveId) < 0) {
            fightOutPokemonInitJoutaiDataId(active, 0x29U);
        } else if ((s8) (elapsed + 1) >= (s8)fightOutPokemonGetKaisuuJoutaiDataId(active, 0x29U)) {
            fightOutPokemonInitJoutaiDataId(active, 0x29U);
            fightSeq_CallWazaSeq(WAZA_KanashibariEnd);
        }
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 0x2AU) == 1) {
        effect.turns = fightOutPokemonGetNowKaisuuJoutaiDataId(active, 0x2AU);
        u16 encoreMove = fightOutPokemonGetIdBuffJoutaiDataId(active, 0x2AU);
        u32 encoreSlot = fightOutPokemonGetBuffJoutaiDataId(active, 0x2AU);
        u16 currentMove = pokemon_GetPokemonWazaDataId(pokemon, (u16) encoreSlot);
        elapsed = effect.turns;
        fightOutPokemonSetNowKaisuuJoutaiDataId(active, 0x2AU, (s8) (elapsed + 1));
        if (currentMove != encoreMove) {
            fightOutPokemonInitJoutaiDataId(active, 0x2AU);
        } else if (((s8) (elapsed + 1) >= (s8)fightOutPokemonGetKaisuuJoutaiDataId(active, 0x2AU)) || ((u8) pokemon_GetPokemonWazaPp(pokemon, (u16) encoreSlot) == 0)) {
            fightOutPokemonInitJoutaiDataId(active, 0x2AU);
            fightSeq_CallWazaSeq(WAZA_EncoreEnd);
        }
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 0x1DU) == 1) {
        s8 currentTurns = fightOutPokemonGetNowKaisuuJoutaiDataId(active, 0x1DU);
        s8 duration = fightOutPokemonGetKaisuuJoutaiDataId(active, 0x1DU);
        if ((s8) (currentTurns + 1) >= duration) {
            fightOutPokemonInitJoutaiDataId(active, 0x1DU);
        } else {
            fightOutPokemonSetNowKaisuuJoutaiDataId(active, 0x1DU, (s8) (currentTurns + 1));
        }
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 0x24U) == 1) {
        s8 currentTurns = fightOutPokemonGetNowKaisuuJoutaiDataId(active, 0x24U);
        s8 duration = fightOutPokemonGetKaisuuJoutaiDataId(active, 0x24U);
        if ((s8) (currentTurns + 1) >= duration) {
            fightOutPokemonInitJoutaiDataId(active, 0x24U);
        } else {
            fightOutPokemonSetNowKaisuuJoutaiDataId(active, 0x24U, (s8) (currentTurns + 1));
        }
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 0x30U) == 1) {
        s8 currentTurns = fightOutPokemonGetNowKaisuuJoutaiDataId(active, 0x30U);
        s8 duration = fightOutPokemonGetKaisuuJoutaiDataId(active, 0x30U);
        if ((s8) (currentTurns + 1) >= duration) {
            fightOutPokemonInitJoutaiDataId(active, 0x30U);
        } else {
            fightOutPokemonSetNowKaisuuJoutaiDataId(active, 0x30U, (s8) (currentTurns + 1));
        }
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    if (fightOutPokemonIsJoutaiDataId(active, 0x26U) == 1) {
        s8 currentTurns = fightOutPokemonGetNowKaisuuJoutaiDataId(active, 0x26U);
        s8 duration = fightOutPokemonGetKaisuuJoutaiDataId(active, 0x26U);
        if ((s8) (currentTurns + 1) >= duration) {
            fightOutPokemonInitJoutaiDataId(active, 0x26U);
            if ((fightOutPokemonIsJoutaiNormal(active) == 1) && (ability != 0x48) && (ability != 0xF) && (fightSeqSawaguCheck((u8 *) active) == 0) && (fightSeqRegulationOverTwoCheck(8U, active) != 1) && (fightOutPokemonCheckWriteJoutaiDataId(active, 8U) == 2)) {
                fightOutPokemonWriteJoutaiDataId(active, 8U, 0U);
                fightOutPokemonInitJoutaiKeep(active);
                fightSeqCheckSetHensinBuffToMotoPokemon(active, 0x7CU);
                fightFloor_SetTuikakoukaPokemonPtr(NULL, active);
                fightSeq_CallWazaSeq(WAZA_AddNemuri2);
            }
        } else {
            fightOutPokemonSetNowKaisuuJoutaiDataId(active, 0x26U, (s8) (currentTurns + 1));
        }
    }
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    if (fightOutPokemonCheckFightOut(active) == 0) {
        return 1;
    }
    ServerStatusFlag = ServerStatusFlag | 0x01000000 | 0x20;
    fightSeqCheckDarkPokemonJoutaiHyperAct(active, 1U);
    ServerStatusFlag &= 0xFEFFFFDF;
    wazaSequenceSysFreeAllWaza();
    return 1;
}

s32 _fightSeqSideJoutaiCheckSubSawagu__FPvUsPv(void *rawPokemon, u16 arg1, void *arg2) {
    FightOutPokemon *arg0 = (FightOutPokemon *)rawPokemon;
    u16 temp_r31;

    temp_r31 = fightOutPokemonGetTokuseiDataId(arg0);
    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 1;
    }
    if ((fightOutPokemonIsJoutaiDataId(arg0, 8U) == 1) && (temp_r31 != 0x2B)) {
        fightOutPokemonInitJoutaiDataId(arg0, 8U);
        fightOutPokemonInitJoutaiDataId(arg0, 0x17U);
        ServerWork.flags[5] = 1;
        fightFloor_SetAttackPokemonPtr(NULL, (u8 *) arg0);
        fightSeq_CallWazaSeq(WAZA_SawaguMezame);
        fightSeqCheckSetHensinBuffToMotoPokemon(arg0, 0x7CU);
    }
    return 1;
}

void fightSeqFloorJoutaiCheck(void) {
    u8 *sp8;
    u8 *var_r3;
    s32 kaisuu;
    u8 temp_r30;
    FightOutPokemon *poke;
    FightSide *side;
    s8 cnt;
    SeqServerWork *temp_r31;
    u32 i;


    if (fightGetFightResultId() == 0) {
        temp_r30 = fightFloorGetNowTenkouDataId(NULL, 0U);
        fightFloorCreateFightOutPokemonPtrAry(NULL);
        fightFloorSortFightOutPokemonPtrAry(NULL, 1);
        sp8 = NULL;
        fightFloorLoopValidFightOutPokemon(NULL, _fightSeqFloorJoutaiCheckSubGetSeqFightOutPokemonPtr__FPvUsPv, &sp8, 0U);
        i = 0;
        while ((u8)i < 2U) {
            side = fightFloorGetValidFightSidePtr(NULL, i);
            if (side != NULL) {
                poke = (FightOutPokemon *)fightTargetGetPtrAsNowFightType(0xCU, (FightOutPokemon *) side);
                if (fightOutPokemonCheckFightOut(poke) == 0) {
                    poke = (FightOutPokemon *)fightTargetGetPtrAsNowFightType(0xDU, (FightOutPokemon *) side);
                }
                fightFloor_SetAttackPokemonPtr(NULL, (u8 *) poke);
                if (fightSideIsJoutaiDataId(side, 0x48U) == 1) {
                    kaisuu = ((s32 (*)(void *, s32))fightSideGetKaisuuJoutaiDataId)((u8 *) side, 0x48);
                    cnt = (s8)((s32 (*)(void *, s32))fightSideGetNowKaisuuJoutaiDataId)((u8 *) side, 0x48) + 1;
                    if (cnt < (s8) kaisuu) {
                        fightSideSetNowKaisuuJoutaiDataId((u8 *) side, 0x48, cnt);
                    } else {
                        fightSideInitJoutaiDataId((u8 *) side, 0x48);
                        fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(wazaDB_GetName(0x73U))));
                        fightSeq_CallWazaSeq(WAZA_ReflecEnd);
                    }
                }
            }
            i += 1;
        }
        wazaSequenceSysFreeAllWaza();
        i = 0;
        temp_r31 = &ServerWork;
        while ((u8)i < 2U) {
            side = fightFloorGetValidFightSidePtr(NULL, i);
            if (side != NULL) {
                poke = (FightOutPokemon *)fightTargetGetPtrAsNowFightType(0xCU, (FightOutPokemon *) side);
                if (fightOutPokemonCheckFightOut(poke) == 0) {
                    poke = (FightOutPokemon *)fightTargetGetPtrAsNowFightType(0xDU, (FightOutPokemon *) side);
                }
                fightFloor_SetAttackPokemonPtr(NULL, (u8 *) poke);
                if (fightSideIsJoutaiDataId(side, 0x49U) == 1) {
                    kaisuu = ((s32 (*)(void *, s32))fightSideGetKaisuuJoutaiDataId)((u8 *) side, 0x49);
                    cnt = (s8)((s32 (*)(void *, s32))fightSideGetNowKaisuuJoutaiDataId)((u8 *) side, 0x49) + 1;
                    if (cnt < (s8) kaisuu) {
                        fightSideSetNowKaisuuJoutaiDataId((u8 *) side, 0x49, cnt);
                    } else {
                        fightSideInitJoutaiDataId((u8 *) side, 0x49);
                        fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(wazaDB_GetName(0x71U))));
                        temp_r31->flags[5] = i;
                        fightSeq_CallWazaSeq(WAZA_ReflecEnd);
                    }
                }
            }
            i += 1;
        }
        wazaSequenceSysFreeAllWaza();
        i = 0;
        while ((u8)i < 2U) {
            side = fightFloorGetValidFightSidePtr(NULL, i);
            if (side != NULL) {
                poke = (FightOutPokemon *)fightTargetGetPtrAsNowFightType(0xCU, (FightOutPokemon *) side);
                if (fightOutPokemonCheckFightOut(poke) == 0) {
                    poke = (FightOutPokemon *)fightTargetGetPtrAsNowFightType(0xDU, (FightOutPokemon *) side);
                }
                fightFloor_SetAttackPokemonPtr(NULL, (u8 *) poke);
                if (fightSideIsJoutaiDataId(side, 0x4CU) == 1) {
                    kaisuu = ((s32 (*)(void *, s32))fightSideGetKaisuuJoutaiDataId)((u8 *) side, 0x4C);
                    cnt = (s8)((s32 (*)(void *, s32))fightSideGetNowKaisuuJoutaiDataId)((u8 *) side, 0x4C) + 1;
                    if (cnt < (s8) kaisuu) {
                        fightSideSetNowKaisuuJoutaiDataId((u8 *) side, 0x4C, cnt);
                    } else {
                        fightSideInitJoutaiDataId((u8 *) side, 0x4C);
                        fightMsgctrlSetValue(0xDU, (u32)(GSmsgGetGSchar(wazaDB_GetName(0x36U))));
                        fightSeq_CallWazaSeq(WAZA_ReflecEnd);
                    }
                }
            }
            i += 1;
        }
        wazaSequenceSysFreeAllWaza();
        i = 0;
        while ((u8)i < 2U) {
            side = fightFloorGetValidFightSidePtr(NULL, i);
            if (side != NULL) {
                poke = (FightOutPokemon *)fightTargetGetPtrAsNowFightType(0xCU, (FightOutPokemon *) side);
                if (fightOutPokemonCheckFightOut(poke) == 0) {
                    poke = (FightOutPokemon *)fightTargetGetPtrAsNowFightType(0xDU, (FightOutPokemon *) side);
                }
                fightFloor_SetAttackPokemonPtr(NULL, (u8 *) poke);
                if (fightSideIsJoutaiDataId(side, 0x4BU) == 1) {
                    kaisuu = ((s32 (*)(void *, s32))fightSideGetKaisuuJoutaiDataId)((u8 *) side, 0x4B);
                    cnt = (s8)((s32 (*)(void *, s32))fightSideGetNowKaisuuJoutaiDataId)((u8 *) side, 0x4B) + 1;
                    if (cnt < (s8) kaisuu) {
                        fightSideSetNowKaisuuJoutaiDataId((u8 *) side, 0x4B, cnt);
                    } else {
                        fightSideInitJoutaiDataId((u8 *) side, 0x4B);
                        fightSeq_CallWazaSeq(WAZA_ShinpiEnd);
                    }
                }
            }
            i += 1;
        }
        wazaSequenceSysFreeAllWaza();
        fightFloorLoopValidFightOutPokemon(NULL, _fightSeqFloorJoutaiCheckSubNegaigoto__FPvUsPv, NULL, 1U);
        wazaSequenceSysFreeAllWaza();
        if (temp_r30 == 2) {
            fightFloor_SetAttackPokemonPtr(NULL, sp8);
            if (fightFloorIsJoutaiDataId(NULL, 0x50) == 0) {
                kaisuu = ((s32 (*)(void *, s32))fightFloorGetKaisuuJoutaiDataId)(NULL, 0x55);
                cnt = (s8)((s32 (*)(void *, s32))fightFloorGetNowKaisuuJoutaiDataId)(NULL, 0x55) + 1;
                if (cnt < (s8) kaisuu) {
                    fightFloorSetNowKaisuuJoutaiDataId(NULL, 0x55, cnt);
                    temp_r31->flags[5] = 0U;
                } else {
                    fightFloorInitJoutaiDataId(NULL, 0x55);
                    temp_r31->flags[5] = 2U;
                }
            } else {
                temp_r31->flags[5] = 0U;
            }
            fightSeq_CallWazaSeq(WAZA_Amefuri);
        }
        wazaSequenceSysFreeAllWaza();
        if (fightGetFightResultId() == 0) {
            if (temp_r30 == 3) {
                fightFloor_SetAttackPokemonPtr(NULL, sp8);
                if (fightFloorIsJoutaiDataId(NULL, 0x51) == 1) {
                    var_r3 = WAZA_WeatherDamage;
                } else {
                    kaisuu = ((s32 (*)(void *, s32))fightFloorGetKaisuuJoutaiDataId)(NULL, 0x56);
                    cnt = (s8)((s32 (*)(void *, s32))fightFloorGetNowKaisuuJoutaiDataId)(NULL, 0x56) + 1;
                    if (cnt < (s8) kaisuu) {
                        fightFloorSetNowKaisuuJoutaiDataId(NULL, 0x56, cnt);
                        var_r3 = WAZA_WeatherDamage;
                    } else {
                        fightFloorInitJoutaiDataId(NULL, 0x56);
                        var_r3 = WAZA_WeatherDamageEnd;
                    }
                }
                UserWork[0x160A4] = 0xC;
                temp_r31->flags[5] = 0U;
                fightSeq_CallWazaSeq(var_r3);
            }
            wazaSequenceSysFreeAllWaza();
            if (fightGetFightResultId() == 0) {
                if (temp_r30 == 1) {
                    fightFloor_SetAttackPokemonPtr(NULL, sp8);
                    if (fightFloorIsJoutaiDataId(NULL, 0x4F) == 1) {
                        var_r3 = WAZA_Hare;
                    } else {
                        kaisuu = ((s32 (*)(void *, s32))fightFloorGetKaisuuJoutaiDataId)(NULL, 0x54);
                        cnt = (s8)((s32 (*)(void *, s32))fightFloorGetNowKaisuuJoutaiDataId)(NULL, 0x54) + 1;
                        if (cnt < (s8) kaisuu) {
                            fightFloorSetNowKaisuuJoutaiDataId(NULL, 0x54, cnt);
                            var_r3 = WAZA_Hare;
                        } else {
                            fightFloorInitJoutaiDataId(NULL, 0x54);
                            var_r3 = WAZA_HareEnd;
                        }
                    }
                    fightSeq_CallWazaSeq(var_r3);
                }
                wazaSequenceSysFreeAllWaza();
                if (fightGetFightResultId() == 0) {
                    if (temp_r30 == 4) {
                        fightFloor_SetAttackPokemonPtr(NULL, sp8);
                        kaisuu = ((s32 (*)(void *, s32))fightFloorGetKaisuuJoutaiDataId)(NULL, 0x53);
                        cnt = (s8)((s32 (*)(void *, s32))fightFloorGetNowKaisuuJoutaiDataId)(NULL, 0x53) + 1;
                        if (cnt < (s8) kaisuu) {
                            fightFloorSetNowKaisuuJoutaiDataId(NULL, 0x53, cnt);
                            var_r3 = WAZA_WeatherDamage;
                        } else {
                            fightFloorInitJoutaiDataId(NULL, 0x53);
                            var_r3 = WAZA_WeatherDamageEnd;
                        }
                        UserWork[0x160A4] = 0xD;
                        temp_r31->flags[5] = 1U;
                        fightSeq_CallWazaSeq(var_r3);
                    }
                    wazaSequenceSysFreeAllWaza();
                    if (fightGetFightResultId() == 0) {
                        if (temp_r30 == 5) {
                            fightFloor_SetAttackPokemonPtr(NULL, sp8);
                            kaisuu = ((s32 (*)(void *, s32))fightFloorGetKaisuuJoutaiDataId)(NULL, 0x52);
                            cnt = (s8)((s32 (*)(void *, s32))fightFloorGetNowKaisuuJoutaiDataId)(NULL, 0x52) + 1;
                            if (cnt < (s8) kaisuu) {
                                fightFloorSetNowKaisuuJoutaiDataId(NULL, 0x52, cnt);
                                var_r3 = WAZA_WeatherDamage;
                            } else {
                                fightFloorInitJoutaiDataId(NULL, 0x52);
                                var_r3 = WAZA_WeatherDamageEnd;
                            }
                            UserWork[0x160A4] = 0x25;
                            temp_r31->flags[5] = 2U;
                            fightSeq_CallWazaSeq(var_r3);
                        }
                        wazaSequenceSysFreeAllWaza();
                        if (fightGetFightResultId() != 0) {
                            return;
                        }
                    }
                }
            }
        }
    }
}

s32 _fightSeqFloorJoutaiCheckSubGetSeqFightOutPokemonPtr__FPvUsPv(void *rawPokemon, u16 arg1, void *arg2) {
    FightOutPokemon *arg0 = (FightOutPokemon *)rawPokemon;
    if (fightOutPokemon_GetSequencePtr(arg0) != NULL) {
        if (arg2 != NULL) {
            *(FightOutPokemon **)arg2 = arg0;
        }
        return 0;
    }
    return 1;
}

s32 _fightSeqFloorJoutaiCheckSubNegaigoto__FPvUsPv(void *rawPokemon, u16 arg1, void *arg2) {
    FightOutPokemon *arg0 = (FightOutPokemon *)rawPokemon;
    s8 temp_r3;
    u32 temp_r31;

    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 1;
    }
    if (fightOutPokemonIsJoutaiDataId(arg0, 0x35U) == 1) {
        temp_r31 = fightOutPokemonGetKaisuuJoutaiDataId(arg0, 0x35U);
        temp_r3 = (s32)(s8)fightOutPokemonGetNowKaisuuJoutaiDataId(arg0, 0x35U) + 1;
        if (temp_r3 < (s8) temp_r31) {
            fightOutPokemonSetNowKaisuuJoutaiDataId(arg0, 0x35U, temp_r3);
        } else {
            fightFloor_SetAttackPokemonPtr(NULL, (u8 *) arg0);
            fightFloor_SetDefPokemonAndAtkFightWazaTargetId(NULL, arg0);
            fightSeq_CallWazaSeq(WAZA_Negaigoto);
            fightOutPokemonInitJoutaiDataId(arg0, 0x35U);
        }
    }
    return 1;
}

void fightSeqPressurePpdecCheckHorobinouta(FightOutPokemon *arg0) {
    Pokemon *temp_r3_2;
    u8 temp_r3;
    s8 temp_r3_3;
    u8 temp_r3_4;

    if (arg0 != NULL) {
        temp_r3 = fightFloorCheckFightOutPokemonPtrAryPokemonTokuseiDataId(NULL, 0x2EU, 0U, arg0);
        if (temp_r3 != 0) {
            temp_r3_2 = fightOutPokemonGetPokemonPtr(arg0);
            temp_r3_3 = pokemonSearchWazaDataId(temp_r3_2, 0xC3U);
            if (temp_r3_3 >= 0) {
                temp_r3_4 = ((u8 (*)(Pokemon *, u16))pokemon_GetPokemonWazaPp)(temp_r3_2, (u16) temp_r3_3);
                if (temp_r3 < temp_r3_4) {
                    temp_r3_4 -= temp_r3;
                } else {
                    temp_r3_4 = 0;
                }
                ((void (*)(Pokemon *, u16, u8))pokemon_SetPokemonWazaPp)(temp_r3_2, temp_r3_3, temp_r3_4);
                fightSeqPpdecMonomane(arg0, (u8) temp_r3_3, 0);
            }
        }
    }
}

void fightSeqPressurePpdecCheckHuuin(FightOutPokemon *arg0) {
    Pokemon *temp_r3_2;
    u8 temp_r3;
    s8 temp_r3_3;
    u8 temp_r3_4;

    if (arg0 != NULL) {
        temp_r3 = fightFloorCheckFightOutPokemonPtrAryPokemonTokuseiDataId(NULL, 0x2EU, 2U, arg0);
        if (temp_r3 != 0) {
            temp_r3_2 = fightOutPokemonGetPokemonPtr(arg0);
            temp_r3_3 = pokemonSearchWazaDataId(temp_r3_2, 0x11EU);
            if (temp_r3_3 >= 0) {
                temp_r3_4 = ((u8 (*)(Pokemon *, u16))pokemon_GetPokemonWazaPp)(temp_r3_2, (u16) temp_r3_3);
                if (temp_r3 < temp_r3_4) {
                    temp_r3_4 -= temp_r3;
                } else {
                    temp_r3_4 = 0;
                }
                ((void (*)(Pokemon *, u16, u8))pokemon_SetPokemonWazaPp)(temp_r3_2, temp_r3_3, temp_r3_4);
                fightSeqPpdecMonomane(arg0, (u8) temp_r3_3, 0);
            }
        }
    }
}

void fightSeqPressurePpdecCheck(FightOutPokemon *arg0, FightOutPokemon *arg1, u16 arg2) {
    u32 var_r5;
    Pokemon *temp_r3;
    s8 temp_r3_2;
    u32 temp_r3_3;
    u8 pp;

    if ((arg0 != NULL) && (arg1 != NULL) && (fightOutPokemonGetTokuseiDataId(arg0) == 0x2E)) {
        temp_r3 = fightOutPokemonGetPokemonPtr(arg1);
        temp_r3_2 = pokemonSearchWazaDataId(temp_r3, arg2);
        if (temp_r3_2 >= 0) {
            var_r5 = pokemon_GetPokemonWazaPp(temp_r3, (u16) temp_r3_2);
            pp = var_r5;
            if (pp != 0) {
                var_r5 = (pp - 1) & 0xFF;
            }
            pokemon_SetPokemonWazaPp(temp_r3, temp_r3_2, var_r5);
            fightSeqPpdecMonomane(arg1, (u8) temp_r3_2, 0);
        }
    }
}

s32 fightSeqWazaDamageCalcHikaePokemon(FightOutPokemon *attacker, FightPokemon *defender, FightSide *side, u16 moveId, u16 powerOverride, s32 typeOverride) {
    u8 level;
    u8 specialAttackStage;
    u8 physicalAttackStage;
    u32 itemBonus;
    u8 moveKind;
    s32 checkItemBoost;
    u16 defenderAbility;
    Hero *attackerHero;
    const SeqItemTypePower *boost;
    s32 i;
    u32 physicalDefense;
    Pokemon *attackerPokemon;
    u16 attackerSpecies;
    u32 attackerItem;
    u32 specialDefense;
    u16 attackerAbility;
    u8 critical;
    u32 moveType;
    u32 weather;
    Hero *defenderHero;
    u32 checkBadges;
    u16 power;
    u16 physicalAttack;
    u16 basePhysicalDefense;
    u16 specialAttack;
    u16 baseSpecialDefense;
    u16 defenderSpecies;
    s32 damage;
    u16 defenderItem;
    u32 physicalNumerator;
    u32 specialNumerator;
    s32 physicalQuotient;
    s32 specialQuotient;
    u16 basePower;

    weather = fightFloorGetNowTenkouDataId(NULL, 1U);
    checkBadges = fightFloor_GetFightKindDoBadgeCheckFlag(NULL);
    checkItemBoost = fightFloor_GetFightKindDoItemSoubiTokukoutokubouupFlag(NULL);
    basePower = powerOverride == 0 ? wazaDB_GetIryoku(moveId) : powerOverride;
    power = (u16)basePower;
    if (typeOverride < 0) {
        moveType = wazaDB_GetZokuseiDataId(moveId);
    } else {
        moveType = (u16) typeOverride;
    }
    if (wazaCheckDarkWaza(moveId) == 1) {
        moveKind = waza_GetZokuseiKindData(moveId);
    } else {
        moveKind = zokuseiBiosGetWazaKind((u32) moveType);
    }
    wazaDB_GetRangeId(moveId);
    critical = fightWaza_GetCritical(fightOutPokemon_GetFightWazaPtr(attacker));
    attackerAbility = fightOutPokemonGetTokuseiDataId(attacker);
    attackerItem = fightOutPokemonGetSoubiItemSoubiDataId(attacker);
    itemBonus = figthOutPokemonGetSoubiItemBuff(attacker);
    attackerSpecies = figthOutPokemonGetPokemonDataId(attacker);
    attackerPokemon = fightOutPokemonGetPokemonPtr(attacker);
    physicalAttack = pokemon_GetPhyAtk(attackerPokemon);
    specialAttack = pokemon_GetSpeAtk(attackerPokemon);
    attackerHero = (Hero *)fightFloorGetFightOutPokemonPtrToHeroPtr(NULL, attacker);
    physicalAttackStage = fightOutPokemon_GetAbicntPhyAtk(attacker);
    specialAttackStage = fightOutPokemon_GetAbicntSpeAtk(attacker);
    level = figthOutPokemonGetLevel(attacker);
    defenderSpecies = pokemon_GetPokemonDataId(fightPokemon_GetPokemonBuffPtr(defender));
    defenderAbility = (u16) pokemonDB_GetTokuseiDataId(defenderSpecies, (u8)pokemon_GetTokuseiFlag(fightPokemon_GetPokemonBuffPtr(defender)));
    defenderItem = pokemonGetSoubiItemSoubiDataId(fightPokemon_GetPokemonBuffPtr(defender));
    pokemonGetSoubiItemBuff(fightPokemon_GetPokemonBuffPtr(defender));
    basePhysicalDefense = pokemon_GetPhyDef(fightPokemon_GetPokemonBuffPtr(defender));
    baseSpecialDefense = pokemon_GetSpeDef(fightPokemon_GetPokemonBuffPtr(defender));
    defenderHero = fightTrainer_GetHeroPtr(fightFloorGetFightPokemonPtrToFightTrainerPtr(NULL, defender));
    if ((attackerAbility == 0x25) || (attackerAbility == 0x4A)) {
        physicalAttack = (physicalAttack * 2) & 0xFFFE;
    }
    if (((u8)checkBadges == 1) && ((u8) (heroGetStatus(attackerHero, 0xFU, 0U) != 0) == 1)) {
        physicalAttack = (u16) ((s32) ((u16) physicalAttack * 0x6E) / 100);
    }
    if (((u8)checkBadges == 1) && ((u8) (heroGetStatus(defenderHero, 0x13U, 0U) != 0) == 1)) {
        basePhysicalDefense = (u16) ((s32) ((u16) basePhysicalDefense * 0x6E) / 100);
    }
    if (((u8)checkBadges == 1) && ((u8) (heroGetStatus(attackerHero, 0x15U, 0U) != 0) == 1)) {
        specialAttack = (u16) ((s32) ((u16) specialAttack * 0x6E) / 100);
    }
    if (((u8)checkBadges == 1) && ((u8) (heroGetStatus(defenderHero, 0x15U, 0U) != 0) == 1)) {
        baseSpecialDefense = (u16) ((s32) ((u16) baseSpecialDefense * 0x6E) / 100);
    }
    for (i = 0; i < 17; i++) {
        boost = &SoubiItemWazaTypePowUpTbl[i];
        if (((s32) (u16) attackerItem == (s32) boost->item) && ((s32) (u16) moveType == (s32) boost->type)) {
            switch ((s32) (u8) moveKind) {
            case 1:
                physicalAttack = (u16) ((s32) ((u16) physicalAttack * (itemBonus + 100)) / 100);
                break;
            case 2:
                specialAttack = (u16) ((s32) ((u16) specialAttack * (itemBonus + 100)) / 100);
                break;
            }
        }
    }
    if ((u16) attackerItem == 0x1D) {
        physicalAttack = (u16) ((s32) ((u16) physicalAttack * 0x96) / 100);
    }
    if (((u8) checkItemBoost == 1) && ((u16) attackerItem == 0x22) && ((attackerSpecies == 0x198) || (attackerSpecies == 0x197))) {
        specialAttack = (u16) ((s32) ((u16) specialAttack * 0x96) / 100);
    }
    if (((u8) checkItemBoost == 1) && (defenderItem == 0x22) && ((defenderSpecies == 0x198) || (defenderSpecies == 0x197))) {
        baseSpecialDefense = (u16) ((s32) ((u16) baseSpecialDefense * 0x96) / 100);
    }
    if (((u16) attackerItem == 0x23) && (attackerSpecies == 0x175)) {
        specialAttack = (specialAttack * 2) & 0xFFFE;
    }
    if ((defenderItem == 0x24) && (defenderSpecies == 0x175)) {
        baseSpecialDefense = (baseSpecialDefense * 2) & 0xFFFE;
    }
    if (((u16) attackerItem == 0x2D) && (attackerSpecies == 0x19)) {
        specialAttack = (specialAttack * 2) & 0xFFFE;
    }
    if ((defenderItem == 0x40) && (defenderSpecies == 0x84)) {
        basePhysicalDefense = (basePhysicalDefense * 2) & 0xFFFE;
    }
    if (((u16) attackerItem == 0x41) && ((attackerSpecies == 0x68) || (attackerSpecies == 0x69))) {
        physicalAttack = (physicalAttack * 2) & 0xFFFE;
    }
    if ((defenderAbility == 0x2F) && (((u16) moveType == 0xA) || ((u16) moveType == 0xF))) {
        specialAttack = (u16) ((specialAttack & 0xffff) / 2);
    }
    if (attackerAbility == 0x37) {
        physicalAttack = (u16) ((s32) ((u16) physicalAttack * 0x96) / 100);
    }
    if ((attackerAbility == 0x39) && (fightFloorCheckFightOutPokemonPtrAryPokemonTokuseiDataId(NULL, 0x3AU, 0U, NULL) != 0)) {
        specialAttack = (u16) ((s32) ((u16) specialAttack * 0x96) / 100);
    }
    if ((attackerAbility == 0x3A) && (fightFloorCheckFightOutPokemonPtrAryPokemonTokuseiDataId(NULL, 0x39U, 0U, NULL) != 0)) {
        specialAttack = (u16) ((s32) ((u16) specialAttack * 0x96) / 100);
    }
    if ((attackerAbility == 0x3E) && (fightOutPokemonIsJoutaiNormal(attacker) == 0)) {
        physicalAttack = (u16) ((s32) ((u16) physicalAttack * 0x96) / 100);
    }
    if ((defenderAbility == 0x3F) && (pokemonIsJoutaiNormal(fightPokemon_GetPokemonBuffPtr(defender)) == 0)) {
        basePhysicalDefense = (u16) ((s32) ((u16) basePhysicalDefense * 0x96) / 100);
    }
    if (((u16) moveType == 0xD) && (fightFloorCheckFightOutPokemonPtrAryJoutaiDataId(NULL, 0x38) != 0)) {
        power = (u16) ((power & 0xffff) / 2);
    }
    if (((u16) moveType == 0xA) && (fightFloorCheckFightOutPokemonPtrAryJoutaiDataId(NULL, 0x39) != 0)) {
        power = (u16) ((power & 0xffff) / 2);
    }
    if (((u16) moveType == 0xC) && (attackerAbility == 0x41) && (fightOutPokemonIsNokoriHpFollowing(attacker, 3U) != 0)) {
        power = (u16) ((s32) (power * 0x96) / 100);
    }
    if (((u16) moveType == 0xA) && (attackerAbility == 0x42) && (fightOutPokemonIsNokoriHpFollowing(attacker, 3U) != 0)) {
        power = (u16) ((s32) (power * 0x96) / 100);
    }
    if (((u16) moveType == 0xB) && (attackerAbility == 0x43) && (fightOutPokemonIsNokoriHpFollowing(attacker, 3U) != 0)) {
        power = (u16) ((s32) (power * 0x96) / 100);
    }
    if (((u16) moveType == 6) && (attackerAbility == 0x44) && (fightOutPokemonIsNokoriHpFollowing(attacker, 3U) != 0)) {
        power = (u16) ((s32) (power * 0x96) / 100);
    }
    if (wazaDB_GetSeqId(moveId) == 7) {
        basePhysicalDefense = (basePhysicalDefense >> 1U) & 0x7FFF;
    }
    switch ((s32) (u8) moveKind) {
    case 1:
        if (critical == 2) {
            if ((u8) physicalAttackStage > 6U) {
                physicalNumerator = fightAbicntDoKakeWaru((u8) physicalAttackStage, (u32) (u16) physicalAttack);
            } else {
                physicalNumerator = physicalAttack;
            }
        } else {
            physicalNumerator = fightAbicntDoKakeWaru((u8) physicalAttackStage, (u32) (u16) physicalAttack);
        }
        physicalNumerator *= (u16)power;
        physicalNumerator *= ((s32)((level * 2) & 0x1FE) / 5) + 2;
        if (critical == 2) {
            physicalDefense = (u16) basePhysicalDefense;
        } else {
            physicalDefense = fightAbicntDoKakeWaru(6U, (u32) (u16) basePhysicalDefense);
        }
        physicalQuotient = (s32)physicalNumerator / (s32)physicalDefense;
        damage = physicalQuotient / 50;
        if ((fightOutPokemonIsJoutaiDataId(attacker, 6U) == 1) && (attackerAbility != 0x3E)) {
            damage = (physicalQuotient / 50) / 2;
        }
        if ((fightSideIsJoutaiDataId(side, 0x48U) == 1) && (critical == 1)) {
            fightFloor_GetFightSideFightOutPokemonSideMax(NULL);
            damage = damage / 2;
        }
        fightFloor_GetFightSideFightOutPokemonSideMax(NULL);
        if (damage == 0) {
            damage = 1;
        }
        break;
    case 2:
        if (critical == 2) {
            if ((u8) specialAttackStage > 6U) {
                specialNumerator = fightAbicntDoKakeWaru((u8) specialAttackStage, (u32) (u16) specialAttack);
            } else {
                specialNumerator = specialAttack;
            }
        } else {
            specialNumerator = fightAbicntDoKakeWaru((u8) specialAttackStage, (u32) (u16) specialAttack);
        }
        specialNumerator *= (u16)power;
        specialNumerator *= ((s32)((level * 2) & 0x1FE) / 5) + 2;
        if (critical == 2) {
            specialDefense = (u16) baseSpecialDefense;
        } else {
            specialDefense = fightAbicntDoKakeWaru(6U, (u32) (u16) baseSpecialDefense);
        }
        specialQuotient = (s32)specialNumerator / (s32)specialDefense;
        damage = specialQuotient / 50;
        if ((fightSideIsJoutaiDataId(side, 0x49U) == 1) && (critical == 1)) {
            fightFloor_GetFightSideFightOutPokemonSideMax(NULL);
            damage = (specialQuotient / 50) / 2;
        }
        fightFloor_GetFightSideFightOutPokemonSideMax(NULL);
        if ((u8)weather == 2) {
            switch ((s32) (u16) moveType) {
            case 10:
                damage = damage / 2;
                break;
            case 11:
                damage = (s32) (damage * 0xF) / 10;
                break;
            }
        }
        if ((tenkouDataBiosGetSolarFlag((u8)weather) == 0) && (moveId == 0x4C)) {
            damage = damage / 2;
        }
        if ((u8)weather == 1) {
            switch ((s32) (u16) moveType) {
            case 10:
                damage = (s32) (damage * 0xF) / 10;
                break;
            case 11:
                damage = damage / 2;
                break;
            }
        }
        if ((fightOutPokemonIsJoutaiDataId(attacker, 0x3AU) == 1) && ((u16) moveType == 0xA)) {
            damage = (s32) (damage * 0xF) / 10;
        }
        break;
    default:
        damage = 0;
        break;
    }
    return damage + 2;
}

s32 fightSeqWazaDamageCalc(FightOutPokemon *attacker, FightOutPokemon *defender, FightSide *side, u16 moveId, u16 powerOverride, s32 typeOverride) {
    u8 specialDefenseStage;
    u8 physicalDefenseStage;
    s32 defenderAbility;
    u8 level;
    u8 specialAttackStage;
    u8 physicalAttackStage;
    u32 itemBonus;
    u8 range;
    u8 moveKind;
    s32 checkItemBoost;
    s32 weather;
    Hero *attackerHero;
    const SeqItemTypePower *boost;
    s32 i;
    u32 physicalDefense;
    Pokemon *attackerPokemon;
    u16 validCount;
    u32 defenderItem;
    u32 specialDefense;
    Pokemon *defenderPokemon;
    u16 attackerSpecies;
    u32 attackerItem;
    u16 attackerAbility;
    u8 critical;
    u32 moveType;
    Hero *defenderHero;
    u32 checkBadges;
    u16 power;
    u16 physicalAttack;
    u16 basePhysicalDefense;
    u16 specialAttack;
    u16 baseSpecialDefense;
    s32 damage;
    u16 defenderSpecies;
    u32 physicalNumerator;
    u32 specialNumerator;
    s32 physicalQuotient;
    s32 specialQuotient;
    u16 basePower;

    weather = fightFloorGetNowTenkouDataId(NULL, 1U);
    checkBadges = fightFloor_GetFightKindDoBadgeCheckFlag(NULL);
    checkItemBoost = fightFloor_GetFightKindDoItemSoubiTokukoutokubouupFlag(NULL);
    basePower = powerOverride == 0 ? wazaDB_GetIryoku(moveId) : powerOverride;
    power = (u16)basePower;
    if ((s32) typeOverride < 0) {
        moveType = wazaDB_GetZokuseiDataId(moveId);
    } else {
        moveType = (u16) typeOverride;
    }
    if (wazaCheckDarkWaza(moveId) == 1) {
        moveKind = waza_GetZokuseiKindData(moveId);
    } else {
        moveKind = zokuseiBiosGetWazaKind((u32) moveType);
    }
    range = wazaDB_GetRangeId(moveId);
    critical = fightWaza_GetCritical(fightOutPokemon_GetFightWazaPtr(attacker));
    attackerAbility = fightOutPokemonGetTokuseiDataId(attacker);
    attackerItem = fightOutPokemonGetSoubiItemSoubiDataId(attacker);
    itemBonus = figthOutPokemonGetSoubiItemBuff(attacker);
    attackerSpecies = figthOutPokemonGetPokemonDataId(attacker);
    attackerPokemon = fightOutPokemonGetPokemonPtr(attacker);
    physicalAttack = pokemon_GetPhyAtk(attackerPokemon);
    specialAttack = pokemon_GetSpeAtk(attackerPokemon);
    attackerHero = (Hero *)fightFloorGetFightOutPokemonPtrToHeroPtr(NULL, attacker);
    physicalAttackStage = fightOutPokemon_GetAbicntPhyAtk(attacker);
    specialAttackStage = fightOutPokemon_GetAbicntSpeAtk(attacker);
    level = figthOutPokemonGetLevel(attacker);
    defenderAbility = ((u32 (*)(FightOutPokemon *))fightOutPokemonGetTokuseiDataId)(defender);
    defenderItem = fightOutPokemonGetSoubiItemSoubiDataId(defender);
    figthOutPokemonGetSoubiItemBuff(defender);
    defenderSpecies = figthOutPokemonGetPokemonDataId(defender);
    defenderPokemon = fightOutPokemonGetPokemonPtr(defender);
    basePhysicalDefense = pokemon_GetPhyDef(defenderPokemon);
    baseSpecialDefense = pokemon_GetSpeDef(defenderPokemon);
    defenderHero = (Hero *)fightFloorGetFightOutPokemonPtrToHeroPtr(NULL, defender);
    physicalDefenseStage = fightOutPokemon_GetAbicntPhyDef(defender);
    specialDefenseStage = fightOutPokemon_GetAbicntSpeDef(defender);
    validCount = fightFloorGetValidFightOutPokemonCount(NULL, 1U, defender, 0U);
    if ((attackerAbility == 0x25) || (attackerAbility == 0x4A)) {
        physicalAttack = (physicalAttack * 2) & 0xFFFE;
    }
    if (((u8)checkBadges == 1) && ((u8) (heroGetStatus(attackerHero, 0xFU, 0U) != 0) == 1)) {
        physicalAttack = (u16) ((s32) ((u16) physicalAttack * 0x6E) / 100);
    }
    if (((u8)checkBadges == 1) && ((u8) (heroGetStatus(defenderHero, 0x13U, 0U) != 0) == 1)) {
        basePhysicalDefense = (u16) ((s32) ((u16) basePhysicalDefense * 0x6E) / 100);
    }
    if (((u8)checkBadges == 1) && ((u8) (heroGetStatus(attackerHero, 0x15U, 0U) != 0) == 1)) {
        specialAttack = (u16) ((s32) ((u16) specialAttack * 0x6E) / 100);
    }
    if (((u8)checkBadges == 1) && ((u8) (heroGetStatus(defenderHero, 0x15U, 0U) != 0) == 1)) {
        baseSpecialDefense = (u16) ((s32) ((u16) baseSpecialDefense * 0x6E) / 100);
    }
    for (i = 0; i < 17; i++) {
        boost = &SoubiItemWazaTypePowUpTbl[i];
        if (((s32) (u16) attackerItem == (s32) boost->item) && ((s32) (u16) moveType == (s32) boost->type)) {
            switch ((s32) (u8) moveKind) {
            case 1:
                physicalAttack = (u16) ((s32) ((u16) physicalAttack * (itemBonus + 100)) / 100);
                break;
            case 2:
                specialAttack = (u16) ((s32) ((u16) specialAttack * (itemBonus + 100)) / 100);
                break;
            }
        }
    }
    if ((u16) attackerItem == 0x1D) {
        physicalAttack = (u16) ((s32) ((u16) physicalAttack * 0x96) / 100);
    }
    if (((u8) checkItemBoost == 1) && ((u16) attackerItem == 0x22) && ((attackerSpecies == 0x198) || (attackerSpecies == 0x197))) {
        specialAttack = (u16) ((s32) ((u16) specialAttack * 0x96) / 100);
    }
    if (((u8) checkItemBoost == 1) && ((u16) defenderItem == 0x22) && ((defenderSpecies == 0x198) || (defenderSpecies == 0x197))) {
        baseSpecialDefense = (u16) ((s32) ((u16) baseSpecialDefense * 0x96) / 100);
    }
    if (((u16) attackerItem == 0x23) && (attackerSpecies == 0x175)) {
        specialAttack = (specialAttack * 2) & 0xFFFE;
    }
    if (((u16) defenderItem == 0x24) && (defenderSpecies == 0x175)) {
        baseSpecialDefense = (baseSpecialDefense * 2) & 0xFFFE;
    }
    if (((u16) attackerItem == 0x2D) && (attackerSpecies == 0x19)) {
        specialAttack = (specialAttack * 2) & 0xFFFE;
    }
    if (((u16) defenderItem == 0x40) && (defenderSpecies == 0x84)) {
        basePhysicalDefense = (basePhysicalDefense * 2) & 0xFFFE;
    }
    if (((u16) attackerItem == 0x41) && ((attackerSpecies == 0x68) || (attackerSpecies == 0x69))) {
        physicalAttack = (physicalAttack * 2) & 0xFFFE;
    }
    if (((u16) defenderAbility == 0x2F) && (((u16) moveType == 0xA) || ((u16) moveType == 0xF))) {
        specialAttack = (u16) ((specialAttack & 0xffff) / 2);
    }
    if (attackerAbility == 0x37) {
        physicalAttack = (u16) ((s32) ((u16) physicalAttack * 0x96) / 100);
    }
    if ((attackerAbility == 0x39) && (fightFloorCheckFightOutPokemonPtrAryPokemonTokuseiDataId(NULL, 0x3AU, 0U, NULL) != 0)) {
        specialAttack = (u16) ((s32) ((u16) specialAttack * 0x96) / 100);
    }
    if ((attackerAbility == 0x3A) && (fightFloorCheckFightOutPokemonPtrAryPokemonTokuseiDataId(NULL, 0x39U, 0U, NULL) != 0)) {
        specialAttack = (u16) ((s32) ((u16) specialAttack * 0x96) / 100);
    }
    if ((attackerAbility == 0x3E) && (fightOutPokemonIsJoutaiNormal(attacker) == 0)) {
        physicalAttack = (u16) ((s32) ((u16) physicalAttack * 0x96) / 100);
    }
    if (((u16) defenderAbility == 0x3F) && (fightOutPokemonIsJoutaiNormal(defender) == 0)) {
        basePhysicalDefense = (u16) ((s32) ((u16) basePhysicalDefense * 0x96) / 100);
    }
    if (((u16) moveType == 0xD) && (fightFloorCheckFightOutPokemonPtrAryJoutaiDataId(NULL, 0x38) != 0)) {
        power = (u16) ((power & 0xffff) / 2);
    }
    if (((u16) moveType == 0xA) && (fightFloorCheckFightOutPokemonPtrAryJoutaiDataId(NULL, 0x39) != 0)) {
        power = (u16) ((power & 0xffff) / 2);
    }
    if (((u16) moveType == 0xC) && (attackerAbility == 0x41) && (fightOutPokemonIsNokoriHpFollowing(attacker, 3U) != 0)) {
        power = (u16) ((s32) (power * 0x96) / 100);
    }
    if (((u16) moveType == 0xA) && (attackerAbility == 0x42) && (fightOutPokemonIsNokoriHpFollowing(attacker, 3U) != 0)) {
        power = (u16) ((s32) (power * 0x96) / 100);
    }
    if (((u16) moveType == 0xB) && (attackerAbility == 0x43) && (fightOutPokemonIsNokoriHpFollowing(attacker, 3U) != 0)) {
        power = (u16) ((s32) (power * 0x96) / 100);
    }
    if (((u16) moveType == 6) && (attackerAbility == 0x44) && (fightOutPokemonIsNokoriHpFollowing(attacker, 3U) != 0)) {
        power = (u16) ((s32) (power * 0x96) / 100);
    }
    if (wazaDB_GetSeqId(moveId) == 7) {
        basePhysicalDefense = (basePhysicalDefense >> 1U) & 0x7FFF;
    }
    switch ((s32) (u8) moveKind) {
    case 1:
        if (critical == 2) {
            if ((u8) physicalAttackStage > 6U) {
                physicalNumerator = fightAbicntDoKakeWaru((u8) physicalAttackStage, (u32) (u16) physicalAttack);
            } else {
                physicalNumerator = physicalAttack;
            }
        } else {
            physicalNumerator = fightAbicntDoKakeWaru((u8) physicalAttackStage, (u32) (u16) physicalAttack);
        }
        physicalNumerator *= (u16)power;
        physicalNumerator *= ((s32)((level * 2) & 0x1FE) / 5) + 2;
        if (critical == 2) {
            if ((u8) physicalDefenseStage < 6U) {
                physicalDefense = fightAbicntDoKakeWaru((u8) physicalDefenseStage, (u32) (u16) basePhysicalDefense);
            } else {
                physicalDefense = (u16) basePhysicalDefense;
            }
        } else {
            physicalDefense = fightAbicntDoKakeWaru((u8) physicalDefenseStage, (u32) (u16) basePhysicalDefense);
        }
        physicalQuotient = (s32)physicalNumerator / (s32)physicalDefense;
        damage = physicalQuotient / 50;
        if ((fightOutPokemonIsJoutaiDataId(attacker, 6U) == 1) && (attackerAbility != 0x3E)) {
            damage = (physicalQuotient / 50) / 2;
        }
        if ((fightSideIsJoutaiDataId(side, 0x48U) == 1) && (critical == 1)) {
            if ((fightFloor_GetFightSideFightOutPokemonSideMax(NULL) >= 2U) && (validCount >= 2U)) {
                damage = (damage / 3) * 2;
            } else {
                damage = damage / 2;
            }
        }
        if ((fightFloor_GetFightSideFightOutPokemonSideMax(NULL) >= 2U) && ((u8) range == 4) && (validCount >= 2U)) {
            damage = damage / 2;
        }
        if (damage == 0) {
            damage = 1;
        }
        break;
    case 2:
        if (critical == 2) {
            if ((u8) specialAttackStage > 6U) {
                specialNumerator = fightAbicntDoKakeWaru((u8) specialAttackStage, (u32) (u16) specialAttack);
            } else {
                specialNumerator = specialAttack;
            }
        } else {
            specialNumerator = fightAbicntDoKakeWaru((u8) specialAttackStage, (u32) (u16) specialAttack);
        }
        specialNumerator *= (u16)power;
        specialNumerator *= ((s32)((level * 2) & 0x1FE) / 5) + 2;
        if (critical == 2) {
            if ((u8) specialDefenseStage < 6U) {
                specialDefense = fightAbicntDoKakeWaru((u8) specialDefenseStage, (u32) (u16) baseSpecialDefense);
            } else {
                specialDefense = (u16) baseSpecialDefense;
            }
        } else {
            specialDefense = fightAbicntDoKakeWaru((u8) specialDefenseStage, (u32) (u16) baseSpecialDefense);
        }
        specialQuotient = (s32)specialNumerator / (s32)specialDefense;
        damage = specialQuotient / 50;
        if ((fightSideIsJoutaiDataId(side, 0x49U) == 1) && (critical == 1)) {
            if ((fightFloor_GetFightSideFightOutPokemonSideMax(NULL) >= 2U) && (validCount >= 2U)) {
                damage = (damage / 3) * 2;
            } else {
                damage = (specialQuotient / 50) / 2;
            }
        }
        if ((fightFloor_GetFightSideFightOutPokemonSideMax(NULL) >= 2U) && ((u8) range == 4) && (validCount >= 2U)) {
            damage = damage / 2;
        }
        if ((u8) weather == 2) {
            switch ((s32) (u16) moveType) {
            case 10:
                damage = damage / 2;
                break;
            case 11:
                damage = (s32) (damage * 0xF) / 10;
                break;
            }
        }
        if ((tenkouDataBiosGetSolarFlag((u8) weather) == 0) && (moveId == 0x4C)) {
            damage = damage / 2;
        }
        if ((u8) weather == 1) {
            switch ((s32) (u16) moveType) {
            case 10:
                damage = (s32) (damage * 0xF) / 10;
                break;
            case 11:
                damage = damage / 2;
                break;
            }
        }
        if ((fightOutPokemonIsJoutaiDataId(attacker, 0x3AU) == 1) && ((u16) moveType == 0xA)) {
            damage = (s32) (damage * 0xF) / 10;
        }
        break;
    default:
        damage = 0;
        break;
    }
    if (((u8) weather == 5) && (wazaCheckDarkWaza(moveId) == 1)) {
        damage = (s32) (damage * 0xF) / 10;
    }
    return damage + 2;
}

void fightSeqIrekaeInit(FightOutPokemon *arg0, FightOutPokemon *arg1, u8 arg2) {
    ReplacementConditions conditions = replacementConditions;
    SeqReplacementWork work;
    void *temp_r7;
    void *temp_r4;
    void *temp_r4_2;
    u16 temp_r28;
    u8 var_r27;
    u16 var_r26;

    var_r26 = 0;
    if (arg2 == 1) {
        var_r26 = 0x7F;
    }
    if (var_r26 == 0x7F) {
        fightOutPokemonCopyAllAbiCnt(arg0, arg1);
        for (var_r27 = 0; var_r27 < 0xBU; var_r27 += 1) {
            temp_r28 = conditions.values[var_r27];
            if (fightOutPokemonIsJoutaiDataId(arg1, temp_r28) == 1) {
                fightOutPokemonCopyJoutaiDataId(arg0, arg1, temp_r28);
            }
        }
    }
    work.pokemon = arg0;
    work.keepConditions = var_r26;
    fightFloorLoopValidFightOutPokemon(NULL, _fightSeqIrekaeInitSub__FPvUsPv, &work, 0U);
    if (fightOutPokemonIsJoutaiDataId(arg1, 0x34U) == 1) {
        fightOutPokemonCopyJoutaiDataId(arg0, arg1, 0x34U);
    }
    if (fightOutPokemonIsJoutaiDataId(arg1, 0x35U) == 1) {
        fightOutPokemonCopyJoutaiDataId(arg0, arg1, 0x35U);
    }
}

s32 _fightSeqIrekaeInitSub__FPvUsPv(void *rawPokemon, u16 arg1, void *arg2) {
    FightOutPokemon *arg0 = (FightOutPokemon *)rawPokemon;
    FightOutPokemon *temp_r3;
    FightOutPokemon *temp_r30;
    u16 temp_r29;

    temp_r30 = ((SeqReplacementWork *)arg2)->pokemon;
    temp_r29 = (u16) ((SeqReplacementWork *)arg2)->keepConditions;
    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 1;
    }
    if (arg0 == temp_r30) {
        return 1;
    }
    if (temp_r29 == 0x7F) {
        if ((fightOutPokemonIsAlly(temp_r30, arg0) == 0) && (_fightSeqCheckFightOutPokemonJoutaiUserFightTargetId__FP15FightOutPokemonP15FightOutPokemonUsUs(arg0, temp_r30, 0x1DU, arg1) == 1)) {
            fightOutPokemonSetNowKaisuuJoutaiDataId(arg0, 0x1DU, 0U);
        }
    } else {
        _fightSeqInitFightOutPokemonJoutaiUserFightTargetId__FP15FightOutPokemonP15FightOutPokemonUsUs(arg0, temp_r30, 0x16U, arg1);
        _fightSeqInitFightOutPokemonJoutaiUserFightTargetId__FP15FightOutPokemonP15FightOutPokemonUsUs(arg0, temp_r30, 0x1DU, arg1);
    }
    _fightSeqInitFightOutPokemonJoutaiUserFightTargetId__FP15FightOutPokemonP15FightOutPokemonUsUs(arg0, temp_r30, 0xAU, arg1);
    _fightSeqInitFightOutPokemonJoutaiUserFightTargetId__FP15FightOutPokemonP15FightOutPokemonUsUs(arg0, temp_r30, 0xEU, arg1);
    if (fightOutPokemonIsAlly(arg0, temp_r30) == 0) {
        fightOutPokemonSetOumuWazaDataId(arg0, temp_r30, 0U);
        fightOutPokemonInitFightPokemonEnemyAry(arg0, (u8 *) temp_r30);
    }
    temp_r3 = fightTargetGetPtr(0xEU, temp_r30,arg1);
    if (temp_r3 != NULL) {
        fightOutPokemon_SetOumuWazaAllyDataId(temp_r3, 0U);
    }
    fightOutPokemon_SetComboFuncId(temp_r30, 0U);
    fightAi_FixedActIrekaeInit((u8 *) temp_r30);
    return 1;
}

void fightSeqKizetuInit(FightOutPokemon *arg0) {
    fightFloorLoopValidFightOutPokemon(NULL, _fightSeqKizetuInitSub__FPvUsPv, arg0, 0U);
    pokemonInitJoutai(fightOutPokemonGetPokemonPtr(arg0));
    fightOutPokemonResetSeqStatus(arg0, 0U);
    fightOutPokemonInitJoutaiDataId(arg0, 0x17U);
    fightSeqCheckSetHensinBuffToMotoPokemon(arg0, 0x7CU);
    if (fightOutPokemonIsJoutaiDataId(arg0, 0x3EU) == 1) {
        fightOutPokemonInitJoutaiDataId(arg0, 0x3EU);
        fightSeqCheckSetHensinBuffToMotoPokemon(arg0, 0xC8U);
    }
    fightOutPokemon_SetComboFuncId(arg0, 0U);
    fightAi_FixedActIrekaeInit((u8 *) arg0);
}

s32 _fightSeqKizetuInitSub__FPvUsPv(void *rawPokemon, u16 arg1, void *arg2) {
    FightOutPokemon *arg0 = (FightOutPokemon *)rawPokemon;
    FightOutPokemon *other = (FightOutPokemon *)arg2;
    FightOutPokemon *temp_r3;

    if (fightOutPokemonCheckFightOut(arg0) == 0) {
        return 1;
    }
    if (arg0 == other) {
        return 1;
    }
    _fightSeqInitFightOutPokemonJoutaiUserFightTargetId__FP15FightOutPokemonP15FightOutPokemonUsUs(arg0, other, 0x16U, arg1);
    _fightSeqInitFightOutPokemonJoutaiUserFightTargetId__FP15FightOutPokemonP15FightOutPokemonUsUs(arg0, other, 0xAU, arg1);
    _fightSeqInitFightOutPokemonJoutaiUserFightTargetId__FP15FightOutPokemonP15FightOutPokemonUsUs(arg0, other, 0xEU, arg1);
    if (fightOutPokemonIsAlly(arg0, other) == 0) {
        fightOutPokemonSetOumuWazaDataId(arg0, other, 0U);
        fightOutPokemonInitFightPokemonEnemyAry(arg0, (u8 *) other);
    }
    temp_r3 = fightTargetGetPtr(0xEU, other,arg1);
    if (temp_r3 != NULL) {
        fightOutPokemon_SetOumuWazaAllyDataId(temp_r3, 0U);
    }
    return 1;
}

u8 _fightSeqInitFightOutPokemonJoutaiUserFightTargetId__FP15FightOutPokemonP15FightOutPokemonUsUs(FightOutPokemon *arg0, FightOutPokemon *arg1, u16 arg2, u16 arg3) {
    u8 temp_r3;

    temp_r3 = _fightSeqCheckFightOutPokemonJoutaiUserFightTargetId__FP15FightOutPokemonP15FightOutPokemonUsUs(arg0, arg1, arg2, arg3);
    if (temp_r3 == 1) {
        fightOutPokemonInitJoutaiDataId(arg0, arg2);
    }
    return temp_r3;
}

u8 _fightSeqCheckFightOutPokemonJoutaiUserFightTargetId__FP15FightOutPokemonP15FightOutPokemonUsUs(FightOutPokemon *arg0, FightOutPokemon *arg1, u16 arg2, u16 arg3) {
    u32 temp_r3;
    FightOutPokemon *temp_r3_2;

    if (fightOutPokemonIsJoutaiDataId(arg0, arg2) == 1) {
        temp_r3 = fightOutPokemonGetUserFightTargetIdJoutaiDataId(arg0, arg2);
        if ((u16)temp_r3 != 0) {
            temp_r3_2 = fightTargetGetRelativeHostSideFightTargetIdToTragetPtr((u32) temp_r3, arg3);
            if ((temp_r3_2 != NULL) && (temp_r3_2 == arg1)) {
                return 1U;
            }
        }
    }
    return 0U;
}

void fightSeqCheckSetHensinBuffToMotoFightPokemon(FightOutPokemon *arg0, u16 arg1) {
    if (fightOutPokemonIsUseHensinBuff(arg0) == 1) {
        fightOutPokemonSetHensinFightPokemonStatusId(arg0, arg1, 0U);
    }
}

void fightSeqCheckSetHensinBuffToMotoPokemon2(FightOutPokemon *arg0, u16 arg1, s8 arg2, s32 arg3) {
    if (fightOutPokemonIsUseHensinBuff(arg0) == 1) {
        fightOutPokemonSetHensinPokemonStatusId(arg0, arg1, arg2, arg3);
    }
}

void fightSeqCheckSetMotoPokemonToHensinBuff(FightOutPokemon *arg0, u16 arg1) {
    if (fightOutPokemonIsUseHensinBuff(arg0) == 1) {
        fightOutPokemonSetHensinPokemonStatusId(arg0, arg1, 0, 1);
    }
}

void fightSeqCheckSetHensinBuffToMotoPokemon(FightOutPokemon *arg0, u16 arg1) {
    if (fightOutPokemonIsUseHensinBuff(arg0) == 1) {
        fightOutPokemonSetHensinPokemonStatusId(arg0, arg1, 0, 0);
    }
}


}
