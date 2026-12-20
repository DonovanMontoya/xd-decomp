#ifndef POKEMON_CREATE_HPP
#define POKEMON_CREATE_HPP

#include <dolphin/types.h>

struct Pokemon;

#ifdef __cplusplus
extern "C" {
#endif

void pokemonCreate(struct Pokemon* pokemon, u16 id, u8 level, void* attest);
u32 pokemonCreateRnd(void);
// A negative filter leaves that attribute unrestricted.
u32 pokemonCreateRndFit(struct Pokemon* pokemon, s8 sex, s8 seikaku, s8 rare, u32 trainerRnd);

#ifdef __cplusplus
}
#endif

#endif
