#ifndef GAME_MENU_POKEMON_HPP
#define GAME_MENU_POKEMON_HPP

#include <dolphin/types.h>

struct FIGHT_TRAINER;
struct FightOutPokemon;

extern "C" {
s32 menuPokemonOpen(u8 mode, u16 param, FIGHT_TRAINER* trainer);
s32 menuPokemonOpenFight(u8 count, u8 chooseTarget, FIGHT_TRAINER* trainer, FightOutPokemon* pokemon);
s32 menuPokemonOpenItemUse(u8 mode, bool use, u16 item, FIGHT_TRAINER* trainer);
s32 menuPokemonOpenItemGive(u8 kind, u8 index, u16 item, FIGHT_TRAINER* trainer);
u8 menuPokemonCheckPokemonChange(FightOutPokemon* pokemon, FIGHT_TRAINER* trainer, u32 index);
s32 menuPocket2OpenPokemonMenu(u32 item, s32 use);
}

#endif
