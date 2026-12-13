#ifndef GAME_WAZA_FUNC_DATA_H
#define GAME_WAZA_FUNC_DATA_H

#include <game/pxdvs/app/fight/fightTrainerAiWaza.h>
#include <game/pxdvs/app/fight/fightWazaWzx.h>

typedef struct WazaFunctionRecord {
    AiWazaFunc fightTrainerAiWazaValue;
    AiWazaFunc fightTrainerAiWazaHit;
    AiWazaFunc fightTrainerAiWazaDamage;
    AiReserveWazaFunc fightTrainerAiWazaDamageFightPokemon;
    WazaWzxTypeFunction* fightWazaWzxType;
    WazaWzxVariationFunction* fightWazaWzxVariation;
} WazaFunctionRecord;
typedef char WazaFunctionRecordSize[sizeof(WazaFunctionRecord) == 0x18 ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif

extern WazaFunctionRecord waza_func_data[];
extern u32 waza_func_data_number;

#ifdef __cplusplus
}
#endif

#endif
