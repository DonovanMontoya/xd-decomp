#ifndef FIGHT_WAZA_ACCESS_HPP
#define FIGHT_WAZA_ACCESS_HPP

#include <dolphin/types.h>

struct FIGHT_FLOOR;
struct FightJoutai;
struct FightWaza;

extern "C" {
void fightWaza_SetAutoMakeFlag(FightWaza* move, u8 value);
void fightWaza_SetKaisuu(FightWaza* move, u8 value);
void fightWaza_SetZokusei(FightWaza* move, u16 value);
void fightWaza_SetIryoku(FightWaza* move, u16 value);
void fightWaza_SetHitDamage(FightWaza* move, u32 value);
void fightWaza_SetDamage(FightWaza* move, u32 value);
void fightWaza_SetDamageValue(FightWaza* move, u8 value);
void fightWaza_SetCritical(FightWaza* move, u8 value);
void fightWaza_SetTargetDataId(FightWaza* move, u16 value);
void fightWaza_SetUseWazaDataId(FightWaza* move, u16 value);
void fightWaza_SetMotoWazaDataId(FightWaza* move, u16 value);
void fightWaza_SetWazaBanme(FightWaza* move, s8 value);

u8 fightWaza_GetAutoMakeFlag(FightWaza* move);
u8 fightWaza_GetKaisuu(FightWaza* move);
u16 fightWaza_GetIryoku(FightWaza* move);
u32 fightWaza_GetHitDamage(FightWaza* move);
u32 fightWaza_GetDamage(FightWaza* move);
u8 fightWaza_GetDamageValue(FightWaza* move);
u8 fightWaza_GetCritical(FightWaza* move);
FightJoutai* fightWaza_GetJoutaiPtr(FightWaza* move, u16 index);
u16 fightWaza_GetTargetDataId(FightWaza* move);
u16 fightWaza_GetUseWazaDataId(FightWaza* move);
u16 fightWaza_GetMotoWazaDataId(FightWaza* move);
s8 fightWaza_GetWazaBanme(FightWaza* move);
u16 fightWaza_GetZokusei(FightWaza* move);

void fightWazaInit(FightWaza* move);
void fightWazaInitLoop(FightWaza* move);
void fightWazaInitJoutai(FightWaza* move);
void fightWazaCreate(FightWaza* move, s8 slot, u16 id, u16 target, u8 automatic);
void fightWazaSetUseWazaStatus(FightWaza* move, u16 id);
bool fightWazaCheckValid(FightWaza* move);
u8 fightWazaIsMix(FightWaza* move);
bool fightWazaIsHit(FightWaza* move);

u8 fightWazaIsJoutaiDataId(FightWaza* move, u16 condition);
u8 fightWazaIsJoutaiSousai(FightWaza* move);
u8 fightWazaCheckWriteJoutaiDataId(FightWaza* move, u16 condition);
void fightWazaWriteJoutaiDataId(FightWaza* move, u16 condition, u16 user);
void fightWazaInitJoutaiDataId(FightWaza* move, u16 condition);
void fightFloor_SetAttackPokemonFightWazaJoutaiDataId(FIGHT_FLOOR* floor, u16 condition);
}

#endif
