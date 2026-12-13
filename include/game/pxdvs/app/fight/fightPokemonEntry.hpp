#ifndef FIGHT_POKEMON_ENTRY_HPP
#define FIGHT_POKEMON_ENTRY_HPP

#include <dolphin/types.h>

struct FIGHT_TRAINER;
struct FightPokemon;
struct FightOutPokemon;

extern "C" {
// Entry IDs are signed. A missing party member has no entry (-1).
s16 fightPokemon_GetEntryId(FightPokemon* pokemon);
void fightPokemon_SetEntryId(FightPokemon* pokemon, s16 entryId);
s16 fightOutPokemonGetFightEntryId(FightOutPokemon* pokemon);
s16 fightOutPokemon_GetIrekaeTargetEntryId(FightOutPokemon* pokemon);
void fightOutPokemon_SetIrekaeTargetEntryId(FightOutPokemon* pokemon, s16 entryId);
s16 fightOutPokemon_GetMeetEnemyFightPokemonEntryId(FightOutPokemon* pokemon, u8 index);
void fightOutPokemon_SetMeetEnemyFightPokemonEntryId(FightOutPokemon* pokemon, u8 index, s16 entryId);
FightPokemon* fightTrainerGetEntryIdToFightPokemonPtr(FIGHT_TRAINER* trainer, s16 entryId);
}

#endif
