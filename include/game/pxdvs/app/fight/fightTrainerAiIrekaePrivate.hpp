#ifndef FIGHT_TRAINER_AI_IREKAE_PRIVATE_HPP
#define FIGHT_TRAINER_AI_IREKAE_PRIVATE_HPP
#include <global.h>
#include <game/pxdvs/app/fight/fightTrainerAiWaza.h>
#include <game/pxdvs/app/fight/fightTrainerAiCombo.h>
struct FIGHT_FLOOR;
struct FightOutSnapshot {u32 data[0x894/4];};
typedef char FightOutSnapshotSize[sizeof(FightOutSnapshot)==0x894?1:-1];
extern "C" {
extern u8 fight_action_data_turn[];
extern u32 *zokusei_data_number;
u8 dbgMenuFightGetFightTrainerAiLastValueReviseFlag(void);
void *fightFloorGetFightOutPokemonPtrToFightTrainerPtr(void*,void*);
void *fightFloorGetFightPokemonPtrToFightTrainerPtr(void *floor, void *pokemon);
u16 fightFloorGetFightTrainerFightOutPokemonPtrAry(FIGHT_FLOOR *floor, void *trainer, FightOutPokemon **pokemonArray, u8 allies, u8 deployedOnly);
u16 fightFloorGetFightTrainerFightPokemonPtrAry(FIGHT_FLOOR *floor, void *trainer, FightPokemon **pokemonArray, u8 allies, u8 deployedOnly);
void fightOutPokemonBiosCopy(void *dst, const void *src);
u8 fightOutPokemonCheckFightOut(void *pokemon);
void fightOutPokemonCreate(void *fightOutPokemon, void *pokemon, void *sequence);
void fightOutPokemonCreateFightAction(void*,u32,u32,u32,void*,s32);
s8 fightOutPokemonGetKaisuuJoutaiDataId(void*,u16);
s8 fightOutPokemonGetNowKaisuuJoutaiDataId(void*,u16);
void *fightOutPokemonGetPokemonPtr(void*);
u8 fightOutPokemonIsFightActionAttackWazaOut(void *pokemon, u16 wazaDataId, void *target);
u16 fightOutPokemonNowHpWaruValue(void*,u16);
u16 fightOutPokemon_GetMotoWazaDataId(void *pokemon);
void *fightPokemonGetPokemonPtr(void *pokemon);
s16 fightPokemon_GetEntryId(void *pokemon);
void *fightPokemon_GetPokemonBuffPtr(void *pokemon);
s32 fightTrainerAiAddValue(s32 value, s32 addValue);
s32 fightTrainerAiAddValueByAddsubDataId(s32 value, void *trainer, u16 addsubDataId);
u8 fightTrainerAiDB_GetLastValueRevise(u16 aiDataId);
bool fightTrainerAiDB_GetPokemonDataOrderOutFlag(u16 aiDataId);
bool fightTrainerAiDB_GetPokemonSelectRandomFlag(u16 aiDataId);
bool fightTrainerAiDB_GetPokemonSelectWeakPointFlag(u16 aiDataId);
u8 fightTrainerAiDB_GetZokuseiReviseValue(u16 aiDataId, u8 slot);
u8 fightTrainerAiDB_GetZokuseiReviseZokuseiDataId(u16 aiDataId, u8 slot);
u8 fightTrainerAiGetFightFloorNowTenkouDataId(void *trainer, void *floor, u8 checkAbilities);
u16 fightTrainerAiGetFightOutPokemonBasisPhyAtk(void*,void*);
u16 fightTrainerAiGetFightOutPokemonBasisSpeAtk(void*,void*);
u16 fightTrainerAiGetFightOutPokemonBasisSubayasa(void*,void*);
u8 fightTrainerAiGetFightOutPokemonKeyPlayerFlag(void*,void*);
u16 fightTrainerAiGetFightOutPokemonNowHp(void*,void*);
u16 fightTrainerAiGetFightOutPokemonWazaDataIdAry(void *trainer, void *pokemon, u16 *wazaDataIdAry, s16 *wazaBanmeAry, u8 checkCanUse);
u16 fightTrainerAiGetFightOutPokemonZokuseiDataIdWazaJoutaiDataId(void *trainer, void *pokemon, u16 typeId, u16 power);
u8 fightTrainerAiGetFightPokemonKeyPlayerFlag(void *trainer, void *pokemon);
u16 fightTrainerAiGetFightPokemonSubayasa(void *trainer, void *pokemon);
u16 fightTrainerAiGetFightPokemonWazaDataIdAry(void *trainer, void *pokemon, u16 *wazaDataIdAry, s16 *wazaBanmeAry, u8 checkCanUse);
s32 fightTrainerAiGetFightPokemonZokuseiAisyouValue(void *trainer, void *pokemon, u8 mode);
u16 fightTrainerAiGetFightPokemonZokuseiDataIdWazaJoutaiDataId(void *trainer, void *pokemon, u16 zokuseiDataId, u16 iryoku);
s32 fightTrainerAiGetValueAryMaxBanme(s32 *valueAry, u16 count, u8 randomizeTies);
u16 fightTrainerAiGetWazaIryoku(void *trainer, u16 wazaDataId);
u16 fightTrainerAiGetWazaZokuseiDataId(void *trainer, u16 wazaDataId, void *attacker);
u8 fightTrainerAiIsFightOutPokemonAllAbiCntHikui(void*,void*);
u8 fightTrainerAiIsFightOutPokemonAllAbiCntTakai(void*,void*);
u8 fightTrainerAiIsFightOutPokemonJoutaiDataId(void *trainer, void *pokemon, u16 joutaiDataId);
u8 fightTrainerAiIsFightOutPokemonJoutaiKie(void*,void*);
u8 fightTrainerAiIsFightOutPokemonNokoriHpHikui(void*,void*);
u8 fightTrainerAiIsFightOutPokemonTokuseiDataId(void*,void*,u16);
u8 fightTrainerAiIsFightPokemonNokoriHpHikui(void *trainer, void *pokemon);
u8 fightTrainerAiIsFightPokemonTokuseiDataId(void *trainer, void *pokemon, u16 tokuseiDataId);
u8 fightTrainerAiIsFightPokemonZokuseiDataId(void *trainer, void *pokemon, u16 zokuseiDataId);
u8 fightTrainerAiIsWazaTypeId(void *trainer, u16 wazaDataId, u8 typeId);
s32 fightTrainerAiReviseValueByAddsubDataId(s32 value, u8 reviseValue, void *trainer, u16 addsubDataId);
u8 fightTrainerCheckCanIrekaeFightPokemon(void *trainer, void *pokemon);
u16 fightTrainerDB_GetAiDataId(u16 trainerDataId);
u16 fightTrainerGetIrekaeFightPokemonAry(FIGHT_TRAINER *trainer, FightPokemon **pokemonAry);
u16 fightTrainer_GetFightTrainerDataId(void *trainer);
u8 pokemon_GetComboPartner(void*,u8,u8);
u16 pokemon_GetFightTrainerPokemonDataId(void *pokemon);
u16 pokemon_GetHp(void *pokemon);
u8 fightTrainerAiIrekae_SelComboPartner(FIGHT_TRAINER *trainer, FightPokemon *candidate, FightOutPokemon *partner);
s32 fightTrainerAiSelectFightActionIrekae(FIGHT_TRAINER*, FightOutPokemon*, u16);
s16 fightTrainerAiSelectIrekaeDasuFightPokemon(FIGHT_TRAINER *trainer, u16 fightType, s32 selectType, FightOutPokemon *pokemon);
s32 fightTrainerAiGetFightPokemonIrekaeModosuValue(FIGHT_TRAINER*, FightOutPokemon*, u16);
u16 fightTrainerAiGetFightPokemonIrekaeDasuTokuseiAddsubDataId(void *trainer, void *pokemon);
u16 fightTrainerAiGetFightOutPokemonIrekaeJoutaiBadJoutaiAddsbuDataId(void*,void*);
}
#endif
