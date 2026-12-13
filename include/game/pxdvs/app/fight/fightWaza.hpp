#ifndef GAME_FIGHT_WAZA_HPP
#define GAME_FIGHT_WAZA_HPP

#include <game/pxdvs/app/joutai/joutai.hpp>
#include <libc/stddef.h>

struct FightWaza {
    s8 wazaBanme;
    u16 motoWazaDataId;
    u16 useWazaDataId;
    u16 targetDataId;
    FightJoutai statuses[9];
    u8 critical;
    u8 damageValue;
    u32 damage;
    u32 hitDamage;
    u16 iryoku;
    u16 zokusei;
    u8 kaisuu;
    u8 autoMakeFlag;
};
typedef char FightWazaRecordSize[sizeof(FightWaza) == 0xac ? 1 : -1];
typedef char FightWazaRecord_wazaBanmeOffset[offsetof(FightWaza, wazaBanme) == 0x0 ? 1 : -1];
typedef char FightWazaRecord_motoWazaDataIdOffset[offsetof(FightWaza, motoWazaDataId) == 0x2 ? 1 : -1];
typedef char FightWazaRecord_useWazaDataIdOffset[offsetof(FightWaza, useWazaDataId) == 0x4 ? 1 : -1];
typedef char FightWazaRecord_targetDataIdOffset[offsetof(FightWaza, targetDataId) == 0x6 ? 1 : -1];
typedef char FightWazaRecord_statusesOffset[offsetof(FightWaza, statuses) == 0x8 ? 1 : -1];
typedef char FightWazaRecord_criticalOffset[offsetof(FightWaza, critical) == 0x98 ? 1 : -1];
typedef char FightWazaRecord_damageValueOffset[offsetof(FightWaza, damageValue) == 0x99 ? 1 : -1];
typedef char FightWazaRecord_damageOffset[offsetof(FightWaza, damage) == 0x9c ? 1 : -1];
typedef char FightWazaRecord_hitDamageOffset[offsetof(FightWaza, hitDamage) == 0xa0 ? 1 : -1];
typedef char FightWazaRecord_iryokuOffset[offsetof(FightWaza, iryoku) == 0xa4 ? 1 : -1];
typedef char FightWazaRecord_zokuseiOffset[offsetof(FightWaza, zokusei) == 0xa6 ? 1 : -1];
typedef char FightWazaRecord_kaisuuOffset[offsetof(FightWaza, kaisuu) == 0xa8 ? 1 : -1];
typedef char FightWazaRecord_autoMakeFlagOffset[offsetof(FightWaza, autoMakeFlag) == 0xa9 ? 1 : -1];

extern "C" void fightWazaBiosCopy(FightWaza* dst, const FightWaza* src);
extern "C" s8 fightWaza_GetWazaBanme(FightWaza* data);
extern "C" u16 fightWaza_GetZokusei(FightWaza* data);

extern "C" void fightWazaDoEffect(void* sequence, u16 move, u32 slot, bool wait);
extern "C" void fightOutPokemonLoadWazaEffect(FightOutPokemon* poke, u16 move, u32 slot, u8 variation);
extern "C" void fightOutPokemonWazaEffect(FightOutPokemon* poke, u16 move, u32 slot, bool wait, s32 menuId);

#endif
