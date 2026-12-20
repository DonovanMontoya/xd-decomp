#include <game/pxdvs/app/fight/fightType.hpp>
#include <libc/stddef.h>

typedef char FightTypeDataSize[sizeof(FightTypeData) == 8 ? 1 : -1];
typedef char FightTypeEntryOffset[offsetof(FightTypeData, entryPokemonNum) == 1 ? 1 : -1];
typedef char FightTypeActiveOffset[offsetof(FightTypeData, fightoutPokemonNum) == 2 ? 1 : -1];
typedef char FightTypeNameOffset[offsetof(FightTypeData, name) == 4 ? 1 : -1];

extern "C" {
extern void* fight_type_data;

u16 fightTypeGetFightSideFightOutPokemonMax(u16 id) {
    u8 trainers = fightTypeDataBiosGetTrainerNum(fightTypeDataBiosGetPtr(id));
    u8 active = fightTypeDataBiosGetFightoutPokemonNum(fightTypeDataBiosGetPtr(id));
    return trainers * active;
}

u8 fightTypeDataBiosGetFightoutPokemonNum(const FightTypeData* data) {
    if (data == 0) return 0;
    return data->fightoutPokemonNum;
}

u8 fightTypeDataBiosGetEntryPokemonNum(const FightTypeData* data) {
    if (data == 0) return 0;
    return data->entryPokemonNum;
}

u8 fightTypeDataBiosGetTrainerNum(const FightTypeData* data) {
    if (data == 0) return 0;
    switch (data->trainerMode) {
    case 0: return 1;
    case 1: return 1;
    case 2: return 2;
    default: return 0;
    }
}

u32 fightTypeDataBiosGetName(const FightTypeData* data) {
    if (data == 0) return 0;
    return data->name;
}

FightTypeData* fightTypeDataBiosGetPtr(u16 id) {
    if (id > *fight_type_data_number) return 0;
    return static_cast<FightTypeData*>(fight_type_data) + id;
}
}
