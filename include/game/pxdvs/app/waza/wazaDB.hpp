#ifndef GAME_WAZA_DB_HPP
#define GAME_WAZA_DB_HPP

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

u8 wazaDB_GetCompatible(u16 identifier);
u32 wazaDB_GetWazawzxdataId(u16 identifier);
u8 wazaDB_GetRiskFlag(u16 identifier);
u8 wazaDB_GetTypeId(u16 identifier, u16 index);
u8 wazaDB_GetHidenFlag(u16 identifier);
u8 wazaDB_GetBouon(u16 identifier);
u8 wazaDB_GetOujanosirusi(u16 identifier);
u8 wazaDB_GetOumugaesi(u16 identifier);
u8 wazaDB_GetYokodori(u16 identifier);
u8 wazaDB_GetMajikku(u16 identifier);
u8 wazaDB_GetMamoru(u16 identifier);
u8 wazaDB_GetDageki(u16 identifier);
u8 wazaDB_GetAddFightKoukaAvg(u16 identifier);
u16 wazaDB_GetSeqId(u16 identifier);
s16 wazaDB_GetIryoku(u16 identifier);
u8 wazaDB_GetAvg(u16 identifier);
u8 wazaDB_GetRangeId(u16 identifier);
s8 wazaDB_GetPri(u16 identifier);
u8 wazaDB_GetZokuseiDataId(u16 identifier);
u8 wazaDB_GetPp(u16 identifier);
u32 wazaDB_GetName(u16 identifier);

#ifdef __cplusplus
}
#endif

#endif
