#ifndef HERO_PARTY_HPP
#define HERO_PARTY_HPP

#include <dolphin/types.h>

#ifdef __cplusplus
class Hero;
struct Pokemon;

extern "C" {
bool heroIsMinePokemon(Hero* hero, Pokemon* pokemon);
bool heroCheckValid(Hero* hero);
#else
typedef struct Hero Hero;
typedef struct Pokemon Pokemon;
#endif

s16 heroCatchPokemon(Hero* hero, Pokemon* src, u32 floorId, u16 ballId, u8 useBox);
void heroCreate(Hero* hero, const u16* name, u8 sex);
u32 heroGetStatus(Hero* hero, u16 id, u16 index);
u32 heroGetPokeomCount(Hero* hero);
s32 heroGetEmptySlot(Hero* hero);
s32 heroGetLivingPokemonCount(Hero* hero);
#ifdef __cplusplus
}
#endif

#endif
