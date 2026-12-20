#ifndef GAME_FIGHT_TRAINER_AI_WAZA_H
#define GAME_FIGHT_TRAINER_AI_WAZA_H

#include <dolphin/types.h>

typedef struct FIGHT_TRAINER FIGHT_TRAINER;
typedef struct FightOutPokemon FightOutPokemon;
typedef struct FightPokemon FightPokemon;

#ifdef __cplusplus
extern "C" {
#endif

typedef s32 (*AiWazaFunc)(FIGHT_TRAINER*, FightOutPokemon*, u16, FightOutPokemon*);
typedef s32 (*AiReserveWazaFunc)(FIGHT_TRAINER*, FightOutPokemon*, u16, FightPokemon*);

AiWazaFunc wazaDB_GetFightTrainerAiWazaValueFuncPtr(u16 move);
AiWazaFunc wazaDB_GetFightTrainerAiWazaHitFuncPtr(u16 move);
AiWazaFunc wazaDB_GetFightTrainerAiWazaDamageFuncPtr(u16 move);
AiReserveWazaFunc wazaDB_GetFightTrainerAiWazaDamageFightPokemonFuncPtr(u16 move);

s16 fightTrainerAiGetWazaIryoku(FIGHT_TRAINER* trainer, u16 move);
u8 fightTrainerAiGetWazaTypeId(FIGHT_TRAINER* trainer, u16 move, u8 index);

u16 fightTrainerAiGetFightPokemonZokuseiDataIdWazaJoutaiDataId(
    FIGHT_TRAINER* trainer, FightPokemon* defender, u16 attackType, s16 power);
u16 fightTrainerAiGetFightOutPokemonZokuseiDataIdWazaJoutaiDataId(
    FIGHT_TRAINER* trainer, FightOutPokemon* defender, u16 attackType, s16 power);

s32 fightTrainerAiWazaDoWazaValueFunc(FIGHT_TRAINER* trainer, FightOutPokemon* attacker,
                                      u16 move, FightOutPokemon* defender);
s32 fightTrainerAiWazaDoWazaHitFunc(FIGHT_TRAINER* trainer, FightOutPokemon* attacker,
                                    u16 move, FightOutPokemon* defender);
s32 fightTrainerAiWazaDoWazaDamageFunc(FIGHT_TRAINER* trainer, FightOutPokemon* attacker,
                                       u16 move, FightOutPokemon* defender, u8 sum);
s32 fightTrainerAiWazaDoWazaDamageFightPokemonFunc(FIGHT_TRAINER* trainer, FightOutPokemon* attacker,
                                                   u16 move, FightPokemon* defender, u8 sum);

#ifdef __cplusplus
}
#endif

#endif
