#include <game/pxdvs/app/pokemon/pokemon.hpp>
#include <game/pxdvs/app/pokemon/pokemonStatusDispatch.hpp>
#include <game/pxdvs/app/wazaSequence/modelSequence.hpp>

extern "C" {
void GSthreadSwitch();
ModelSequence* Sequence_LoadPokemon(u16, u32, bool);
WazaSequence* Sequence_LoadWaza(NullSequence*, u16, u8, u8);
f32 pokecoloGetFrameTime();
}

extern "C" void waitTime(f32 seconds) {
    f32 elapsed = 0.0f;
    while (elapsed < seconds) {
        GSthreadSwitch();
        elapsed += pokecoloGetFrameTime();
    }
}

struct WazaSequenceDisplayEntry {
    u16 wazaId;
    u16 kind;
};

extern "C" s32 loadSequence(ModelSequence** sequence, Pokemon* pokemon, WazaSequenceDisplayEntry* entries, s32 entryCount) {
    u32 randomId;
    bool rare;
    u16 speciesId = pokemonGetStatus(pokemon, 0, STATUS_POKEMON_POKEMON_DATA_ID, 0);
    if (speciesId == 0) return 0;
    u16 pkxId = pokemonGetStatus(0, speciesId, STATUS_SPECIES_PKX_DATA_ID, 0);
    if (pkxId == 0) return 0;
    randomId = pokemonBiosGetRnd(pokemon);
    rare = pokemonGetStatus(pokemon, 0, STATUS_POKEMON_POKEMON_CHECK_RARE, 0) != 0;
    ModelSequence* loaded = Sequence_LoadPokemon(pkxId, randomId, rare);
    *sequence = loaded;
    if (loaded == 0) return 0;
    for (s32 i = 0; i < entryCount; ++i) {
        if (Sequence_LoadWaza(*sequence, entries[i].wazaId, entries[i].kind, 0) == 0) return 0;
    }
    return 1;
}
