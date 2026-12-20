#ifndef GAME_JOUTAI_HPP
#define GAME_JOUTAI_HPP

#include <dolphin/types.h>

struct FightJoutai {
    u16 dataId;
    u16 userFightTargetId;
    u8 kaisuu;
    u8 nowKaisuu;
    u8 count;
    u8 reserved07;
    u32 buff;
    u16 idBuff;
};
typedef char FightJoutaiSize[sizeof(FightJoutai) == 0x10 ? 1 : -1];

struct FightPokemon;
struct FightOutPokemon;
struct FightSide;

extern "C" {
u8 joutaiDataBiosGetMaxCount(u16 condition);
u8 joutaiBiosGetCount(FightJoutai* data);
u16 joutaiBiosGetJoutaiDataId(FightJoutai* data);
void joutaiBiosSetNowKaisuu(FightJoutai* data, u8 value);
void joutaiBiosSetBuff(FightJoutai* data, u32 value);
u32 joutaiBiosGetBuff(FightJoutai* data);
void joutaiBiosSetIdBuff(FightJoutai* data, u16 value);
u16 joutaiBiosGetIdBuff(FightJoutai* data);
void joutaiSetIdBuff(void* target, u16 condition, u16 value);
u16 joutaiGetIdBuff(void* target, u16 condition);
u16 fightPokemonGetIdBuffJoutaiDataId(FightPokemon* pokemon, u16 condition);
u16 fightOutPokemonGetIdBuffJoutaiDataId(FightOutPokemon* pokemon, u16 condition);

u16 joutaiBiosGetUserFightTargetId(FightJoutai* data);
u16 joutaiGetUserFightTargetId(void* target, u16 condition);
u16 fightSideGetJoutaiUserFightTargetId(FightSide* side, u16 condition);
u16 fightPokemonGetUserFightTargetIdJoutaiDataId(FightPokemon* pokemon, u16 condition);
u16 fightOutPokemonGetUserFightTargetIdJoutaiDataId(FightOutPokemon* pokemon, u16 condition);
}

#endif
