#include <game/pxdvs/app/hero/heroPokemonGet.hpp>
#include <game/pxdvs/GSAPI/GSmsg/GSchar.hpp>
#include <game/pxdvs/app/hero/heroParty.hpp>
#include <game/pxdvs/app/memo/memo.hpp>
#include <game/pxdvs/app/pokemon/pokemon.hpp>

extern "C" {
void gamedataAttestCreate(void*, u8, u8, u8, u8);
u32 gamedataGetStatus(void*, u16);
s16 heroGetPokemon(Hero*, Pokemon*, bool);
s16 heroCatchPokemon(Hero*, Pokemon*, u32, u16, u8);
void memoDataSet(Memo*, void*);
void pokemonCreate(Pokemon*, u16, u8, void*);
u32 pokemonCreateRndFit(Pokemon*, s8, s8, s8, u32);
u16 pokemonDoItemSoubi(Pokemon*, u16, u8);
void pokemonWazaCreate(Pokemon*, u32, u16);

s16 heroPokemonGetCelebi(Hero* hero, s32) {
    Pokemon pokemon;
    Attest attest;
    u8 language;

    language = gamedataGetStatus(0, 5);
    gamedataAttestCreate(&attest, 9, 3, gamedataGetStatus(0, 4), language);
    pokemonCreate(&pokemon, 0xFB, 0xA, &attest);
    pokemonSetStatus(&pokemon, 0, 0x99, 0, 0x46);
    pokemonSetCatchStatus(&pokemon, 0xFF, 0xA, 4, 1, 0x7991, GSmsgGetGSchar(1));
    u32 random = pokemonCreateRndFit(&pokemon, -1, -1, 0, 0x7991);
    pokemonSetStatus(&pokemon, 0, 0x6F, 0, random);
    pokemonResetBasisStatus(&pokemon);
    memoDataSet(0, &pokemon);
    return heroGetPokemon(hero, &pokemon, true);
}

s16 heroPokemonGetPikachu(Hero* hero, s32) {
    Pokemon pokemon;
    Attest attest;
    u8 language;

    language = gamedataGetStatus(0, 5);
    gamedataAttestCreate(&attest, 9, 3, gamedataGetStatus(0, 4), language);
    pokemonCreate(&pokemon, 0x19, 0xA, &attest);
    pokemonSetStatus(&pokemon, 0, 0x99, 0, 0x46);
    pokemonSetCatchStatus(&pokemon, 0xFF, 0xA, 4, 0, 0x7991, GSmsgGetGSchar(1));
    u32 random = pokemonCreateRndFit(&pokemon, -1, -1, 0, 0x7991);
    pokemonSetStatus(&pokemon, 0, 0x6F, 0, random);
    pokemonDoItemSoubi(&pokemon, 0xCA, 1);
    pokemonResetBasisStatus(&pokemon);
    memoDataSet(0, &pokemon);
    return heroGetPokemon(hero, &pokemon, true);
}

s16 heroPokemonGetHouou(Hero* hero, s32) {
    Pokemon pokemon;
    Attest attest;
    u8 language;

    language = gamedataGetStatus(0, 5);
    gamedataAttestCreate(&attest, 8, 3, gamedataGetStatus(0, 4), language);
    pokemonCreate(&pokemon, 0xFA, 0x46, &attest);
    pokemonSetStatus(&pokemon, 0, 0x99, 0, 0x46);
    pokemonSetCatchStatus(&pokemon, 0xFF, 0x46, 4, 0, 0x2740, GSmsgGetGSchar(1));
    u32 random = pokemonCreateRndFit(&pokemon, -1, -1, 0, 0x2740);
    pokemonSetStatus(&pokemon, 0, 0x6F, 0, random);
    pokemonResetBasisStatus(&pokemon);
    memoDataSet(0, &pokemon);
    return heroGetPokemon(hero, &pokemon, true);
}

s16 heroPokemonGetPrasle(Hero* hero, s32) {
    Pokemon pokemon;

    pokemonCreate(&pokemon, 0x161, 0xD, (void*)gamedataGetStatus(0, 1));
    pokemonSetStatus(&pokemon, 0, 0x99, 0, 0x46);
    pokemonSetCatchStatus(&pokemon, 0x259, 0xD, 4, 0, 0x911D, GSmsgGetGSchar(1));
    u32 random = pokemonCreateRndFit(&pokemon, -1, -1, 0, 0x911D);
    pokemonSetStatus(&pokemon, 0, 0x6F, 0, random);
    pokemonResetBasisStatus(&pokemon);
    memoDataSet(0, &pokemon);
    return heroGetPokemon(hero, &pokemon, true);
}

s16 heroPokemonGetEifie(Hero* hero, s32) {
    Pokemon pokemon;
    u32 trainerRnd = heroGetStatus(hero, 2, 0);

    pokemonCreate(&pokemon, 0x86, 0x1E, (void*)gamedataGetStatus(0, 1));
    pokemonWazaCreate(&pokemon, 0, 0x10E);
    pokemonWazaCreate(&pokemon, 1, 0x37);
    pokemonWazaCreate(&pokemon, 2, 0x62);
    pokemonWazaCreate(&pokemon, 3, 0x2C);
    u32 random = pokemonCreateRndFit(&pokemon, 0, -1, 0, trainerRnd);
    pokemonSetStatus(&pokemon, 0, 0x6F, 0, random);
    pokemonSetStatus(&pokemon, 0, 0x79, 0, 0x7148);
    pokemonSetStatus(&pokemon, 0, 0x99, 0, 0xDC);
    pokemonResetBasisStatus(&pokemon);
    return heroCatchPokemon(hero, &pokemon, 0x259, 4, 0);
}

s16 heroPokemonGetBlacky(Hero* hero, s32) {
    Pokemon pokemon;
    u32 trainerRnd = heroGetStatus(hero, 2, 0);

    pokemonCreate(&pokemon, 0x87, 0x1A, (void*)gamedataGetStatus(0, 1));
    pokemonWazaCreate(&pokemon, 0, 0x62);
    pokemonWazaCreate(&pokemon, 1, 0x1C);
    pokemonWazaCreate(&pokemon, 2, 0x10E);
    pokemonWazaCreate(&pokemon, 3, 0x54);
    u32 random = pokemonCreateRndFit(&pokemon, 0, -1, 0, trainerRnd);
    pokemonSetStatus(&pokemon, 0, 0x6F, 0, random);
    pokemonSetStatus(&pokemon, 0, 0x79, 0, 0x4A6F);
    pokemonSetStatus(&pokemon, 0, 0x99, 0, 0xDC);
    pokemonResetBasisStatus(&pokemon);
    return heroCatchPokemon(hero, &pokemon, 0x259, 4, 0);
}

}
