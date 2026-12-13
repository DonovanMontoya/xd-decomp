#ifndef FIGHT_TARGET_HPP
#define FIGHT_TARGET_HPP

#include <dolphin/types.h>

typedef struct FightTargetData {
    u8 statusKind;
    u8 relativeFlag;
    u32 buff;
} FightTargetData;

#ifdef __cplusplus
extern "C" {
#endif

extern FightTargetData fight_target_data[];
extern u32 fight_target_data_number;

FightTargetData* fightTargetDataBiosGetPtr(u16 id);
u8 fightTargetDataBiosGetStatusKid(const FightTargetData* data);
u8 fightTargetDataBiosGetRelativeFlag(const FightTargetData* data);
u32 fightTargetDataBiosGetBuff(const FightTargetData* data);

// A target ID can select the floor, a side, a trainer or a battle record.
void* fightTargetGetPtr(u16 id, void* base, u16 type);
void* fightTargetGetPtrAsNowFightType(u16 id, void* base);
#ifdef __cplusplus
bool fightTargetIsHostSide(void* target, u16 type);
#endif
void* fightTargetGetRelativeHostSideFightTargetIdToTragetPtr(u16 id, u16 type);
u16 fightTargetGetTragetPtrToRelativeFightTargetId(void* base, void* target, u16 type);
u16 fightTargetGetTragetPtrToRelativeHostSideFightTargetId(void* target, u16 type);

#ifdef __cplusplus
}
#endif

#endif
