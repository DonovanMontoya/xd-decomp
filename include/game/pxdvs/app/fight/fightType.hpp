#ifndef FIGHT_TYPE_HPP
#define FIGHT_TYPE_HPP

#include <dolphin/types.h>

struct FightTypeData {
    u8 trainerMode;
    u8 entryPokemonNum;
    u8 fightoutPokemonNum;
    u32 name;
};

struct FIGHT_FLOOR;

extern "C" {
extern u32* fight_type_data_number;

FightTypeData* fightTypeDataBiosGetPtr(u16 id);
u32 fightTypeDataBiosGetName(const FightTypeData* data);
u8 fightTypeDataBiosGetTrainerNum(const FightTypeData* data);
u8 fightTypeDataBiosGetEntryPokemonNum(const FightTypeData* data);
u8 fightTypeDataBiosGetFightoutPokemonNum(const FightTypeData* data);
u16 fightTypeGetFightSideFightOutPokemonMax(u16 id);

u8 fightFloor_GetFightType(FIGHT_FLOOR* floor);
u8 fightFloor_GetFightTypeTrainerNum(FIGHT_FLOOR* floor);
u8 fightFloor_GetFightTypeEntryPokemonNum(FIGHT_FLOOR* floor);
u8 fightFloor_GetFightTypeFightoutPokemonNum(FIGHT_FLOOR* floor);
u16 fightFloor_GetFightSideFightOutPokemonSideMax(FIGHT_FLOOR* floor);
}

#endif
