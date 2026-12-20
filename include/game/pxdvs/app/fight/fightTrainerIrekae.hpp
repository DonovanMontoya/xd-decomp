#ifndef FIGHT_TRAINER_IREKAE_HPP
#define FIGHT_TRAINER_IREKAE_HPP

#include <dolphin/types.h>

typedef struct FIGHT_FLOOR FIGHT_FLOOR;
typedef struct FIGHT_TRAINER FIGHT_TRAINER;
typedef struct FightSide FightSide;
typedef struct FightOutPokemon FightOutPokemon;
typedef struct FightPokemon FightPokemon;

#ifdef __cplusplus
extern "C" {
#endif
u8 fightFloorCheckFightActionFightOutPokemonIrekaeSelect(FIGHT_FLOOR* floor, FightOutPokemon* pokemon,
                                                        FightOutPokemon** blocker);
u8 fightTrainerCheckCanIrekaeFightPokemon(FIGHT_TRAINER* trainer, FightPokemon* pokemon);
FightPokemon* fightTrainerSearchIrekaeFightPokemon(FIGHT_TRAINER* trainer, u16* index);
u32 fightTrainerGetHikaeFightPokemonNum(FIGHT_TRAINER* trainer, u16 entryCount, u16 activeCount);
u32 fightSideGetHikaeFightPokemonNum(FightSide* side, u16 trainerCount, u16 entryCount, u16 activeCount);
u16 fightTrainerGetIrekaeFightPokemonAry(FIGHT_TRAINER* trainer, FightPokemon** candidates);

s16 fightTrainerSelectIrekaeFightPokemon(FIGHT_TRAINER* trainer, u16 fightType, u8 selectType,
                                         FightOutPokemon* pokemon);
s16 fightTrainerTimeOutSelectIrekaeFightPokemon(FIGHT_TRAINER* trainer, FightOutPokemon* pokemon, u16 fightType);
s16 fightTrainerAiSelectIrekaeDasuFightPokemon(FIGHT_TRAINER* trainer, u16 fightType, u8 selectType,
                                               FightOutPokemon* pokemon);
s16 fightMenuFightTrainerAgbHeroSelectIrekaeFightPokemon(FIGHT_TRAINER* trainer, u16 fightType, u8 selectType,
                                                         FightOutPokemon* pokemon);
s16 fightMenuFightTrainerGcHeroSelectIrekaeFightPokemon(FIGHT_TRAINER* trainer, FightOutPokemon* pokemon,
                                                        u16 fightType, u8 selectType, u8 fromMenu);
#ifdef __cplusplus
}
#endif

#endif
