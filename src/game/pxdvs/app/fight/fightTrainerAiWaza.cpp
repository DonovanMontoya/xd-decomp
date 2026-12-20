#include <game/maximum/GSAPI/baselib/random.h>
#include <game/pxdvs/app/fight/fightTrainerIrekae.hpp>
#include <game/pxdvs/app/fight/fightType.hpp>
#include <game/pxdvs/app/fight/fightTarget.hpp>
#include <game/pxdvs/app/fight/fightTrainerAiWazaPrivate.hpp>

static s32 _fightTrainerAiWazaSubWaza(
    FIGHT_TRAINER *trainer, FightOutPokemon *pokemon, u16 count, u16 *moves, s16 *slots,
    FightOutPokemon *defender, u16 fightType);
static s32 _fightTrainerAiWazaSubDefensePokemon(
    FIGHT_TRAINER *trainer, FightOutPokemon *pokemon, u16 moveCount, u16 *moves, u16 enemyCount,
    FightOutPokemon **enemies, FightOutPokemon **selectedDefense, s16 *selectedSlot);
static u8 _fightTrainerAiWazaDoWazaHitFuncPre(
    FIGHT_TRAINER *trainer, FightOutPokemon *attacker, u16 move, FightOutPokemon *defender);

extern "C" s32 fightTrainerAiSelectFightActionWaza(FIGHT_TRAINER *trainer, FightOutPokemon *pokemon, u16 fightType) {
    FightOutPokemon *selectedDefense;
    u16 moves[8];
    s16 allySlot;
    s16 slots[8];
    u16 aiDataId;
    u16 move;
    FightOutPokemon *defender;
    s32 slot;
    FightOutPokemon *ally;
    u8 fixedTarget;
    s32 moveIndex;
    u16 enemyCount;
    u16 moveCount;
    u16 targetId;
    u8 fixedSlot;
    u16 fixedMove;
    FightOutPokemon *fixedDefense;
    FightOutPokemon *enemies[8];
    u16 allyTargetId;
    FightOutPokemon *alternateDefense;
    s32 enemyIndex;
    u16 allyMove;

    aiDataId = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(trainer));
    fixedSlot = fightOutPokemon_GetFixAiWaza(pokemon);
    fixedTarget = fightOutPokemon_GetFixAiDef(pokemon);
    fixedMove = fightAi_GetWazaDataIDFromFixActWaza(trainer, pokemon, fixedSlot);
    fixedDefense = fightAi_GetWazaDataIDFromFixActDef(trainer, pokemon, fixedTarget);
    moveCount = fightTrainerAiGetFightOutPokemonWazaDataIdAry(trainer, pokemon, moves, slots, 1);
    if (moveCount == 0) {
        return 0;
    }
    enemyCount = fightFloorGetFightTrainerFightOutPokemonPtrAry(0, trainer, enemies, 0, 1);
    if (enemyCount == 0) {
        return 0;
    }
    if ((fixedSlot != 6) && (fixedMove != 0) && (fixedMove != 0x176) && (fixedDefense != 0U)) {
        if (fightAi_FixedActCheck(trainer, pokemon, fixedMove, fixedDefense) == 1) {
            move = fixedMove;
            defender = fixedDefense;
            slot = fixedSlot - 1;
            goto useMove;
        }
        fightOutPokemon_SetFixAiWaza(pokemon, 6);
        fixedSlot = 6;
    }
    if (fightTrainerAiDB_GetDefensePokemonRndSelectFlag(aiDataId) == 1) {
        enemyIndex = HSD_Rand() % enemyCount;
    } else {
        ally = 0U;
        allySlot = -1;
        enemyIndex = _fightTrainerAiWazaSubDefensePokemon(trainer, pokemon, moveCount, moves, enemyCount, enemies, &ally, &allySlot);
    }
    if (enemyIndex < 0) {
        if ((ally != 0U) && (allySlot >= 0)) {
            allyTargetId = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(ally, fightType);
            allyMove = fightTrainerAiGetFightOutPokemonWazaDataId(trainer, pokemon, (u8)allySlot);
            if (allyMove != 0) {
                fightOutPokemonCreateFightActionAttackWaza(pokemon, 0, 0x13, 0, &fight_action_data_waza, allyMove, allyTargetId, (s8)allySlot, 0);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    defender = enemies[enemyIndex];
    if (defender == 0U) {
        return 0;
    }
    if (fixedSlot != 6) {
        if ((fixedMove != 0) && (fixedMove != 0x176) && (fixedDefense == 0U)) {
            fixedDefense = defender;
            if (wazaDB_GetRangeId(fixedMove) == 5) {
                fixedDefense = pokemon;
            }
            if (fightAi_FixedActCheck(trainer, pokemon, fixedMove, fixedDefense) == 1) {
                move = fixedMove;
                defender = fixedDefense;
                slot = fixedSlot - 1;
                goto useMove;
            }
            if (fixedDefense == fightTargetGetPtr(8, pokemon, fightType)) {
                fightOutPokemon_SetFixAiWaza(pokemon, 6);
                goto checkFixedDefense;
            }
            alternateDefense = static_cast<FightOutPokemon*>(fightTargetGetPtr(0xE, fixedDefense, fightType));
            if ((alternateDefense != 0U) && (fightAi_FixedActCheck(trainer, pokemon, fixedMove, alternateDefense) == 1)) {
                move = fixedMove;
                defender = alternateDefense;
                slot = fixedSlot - 1;
                goto useMove;
            }
            fightOutPokemon_SetFixAiWaza(pokemon, 6);
        }
checkFixedDefense:
        if (((fixedMove == 0) || (fixedMove == 0x176)) && (fixedDefense != 0U)) {
            defender = fixedDefense;
        }
    }
    if (fightTrainerAiDB_GetWazaRndSelectFlag(aiDataId) == 1) {
        moveIndex = HSD_Rand() % moveCount;
    } else {
        moveIndex = _fightTrainerAiWazaSubWaza(trainer, pokemon, moveCount, moves, slots, defender, fightType);
    }
    if (moveIndex < 0) {
        return 0;
    }
    move = moves[moveIndex];
    if (move == 0) {
        return 0;
    }
    slot = slots[moveIndex];
    if (slot < 0) {
        return 0;
    }
useMove:
    selectedDefense = fightSeqSelectDefensePokemonPtr(pokemon, move, fightType, fightTrainerAiWazaSelectDefensePokemon, 1, 0, -1);
    if (selectedDefense != 0U) {
        defender = selectedDefense;
    }
    if (defender == 0U) {
        return 0;
    }
    targetId = fightTargetGetTragetPtrToRelativeHostSideFightTargetId(defender, fightType);
    fightOutPokemonCreateFightActionAttackWaza(pokemon, 0, 0x13, 0, &fight_action_data_waza, move, targetId, (s8)slot, 0);
    return 1;
}

// Register allocation here depends on the order MWCC numbers values: named locals (reverse
// declaration order) below optimizer temporaries, below struct fields (reverse first-reference
// order). The parameters are copied into fields, loop offsets and array bases are named locals,
// and the dead stores/unused intrinsics only shape the pre-colouring code.
#pragma push
#pragma opt_propagation off
#pragma opt_lifetimes off
#define AT(base, offset) (*(s32 *)((u8 *)(base) + (offset)))
static s32 _fightTrainerAiWazaSubWaza(
    FIGHT_TRAINER *inTrainer, FightOutPokemon *inPokemon, u16 inCount, u16 *inMoves, s16 *slots,
    FightOutPokemon *inDefender, u16 fightType) {
    s32 scores[8], damageByMove[8], remainingByMove[8], averages[8];
    u32 limit;
    s32 bestRemaining;
    u16 firstMove;
    u16 moveIndex;
    s32 damage;
    u32 firstOffset;
    u16 preferredTypeIndex;
    s32 slot;
    s32 *damagePtr;
    u32 hp;
    u8 revise;
    u16 moveTypeIndex;
    u16 move;
    u16 i;
    u32 offset;
    u16 aiDataId;
    s32 *scorePtr;
    s32 bestDamage;
    s32 divisor;
    u32 firstIndex;
    u32 index;
    s32 value;
    u16 partId;
    struct {
        s32 bestAverage;
        s32 average;
        FightOutPokemon *defender;
        u16 *moves;
        u16 count;
        FightOutPokemon *pokemon;
        FIGHT_TRAINER *trainer;
        s32 rev;
    } c;

    c.bestAverage = 0;
    c.defender = 0;
    c.moves = 0;
    c.count = 0;
    c.pokemon = 0;
    c.trainer = 0;
    c.trainer = inTrainer;
    c.pokemon = inPokemon;
    c.count = inCount;
    c.moves = inMoves;
    c.defender = inDefender;
    FightSide* side = static_cast<FightSide*>(fightTargetGetPtrAsNowFightType(3, c.trainer));
    u16 trainers = fightFloor_GetFightTypeTrainerNum(0);
    u16 entryCount = fightFloor_GetFightTypeEntryPokemonNum(0);
    u16 outCount = fightFloor_GetFightTypeFightoutPokemonNum(0);
    aiDataId = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(c.trainer));
    revise = 0;
    revise += fightTrainerAiDB_GetLastValueRevise(aiDataId);
    fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0, c.pokemon);
    u8 part = fightTrainerAiGetFightOutPokemonPartDataId(c.trainer, c.pokemon);
    fightSideGetHikaeFightPokemonNum(side, trainers, entryCount, outCount);

    inMoves = (u16 *)scores;
    for (u16 j = 0; j < 8; j++) {
        AT(inMoves, j * 4) = 0;
        damageByMove[j] = 0;
        remainingByMove[j] = 0;
        averages[j] = 0;
    }

    hp = fightTrainerAiGetFightOutPokemonNowHp(c.trainer, c.defender);
    bestDamage = -65535;
    bestRemaining = -65535;
    c.bestAverage = 0;
    limit = c.count;

    for (moveIndex = 0; moveIndex < limit; moveIndex++) {
        firstIndex = moveIndex;
        firstMove = c.moves[moveIndex];
        if (firstMove && firstMove != 0x176) {
            value = fightTrainerAiWazaDoWazaDamageFunc(c.trainer, c.pokemon, firstMove, c.defender, 0);
            firstOffset = firstIndex * 4;
            damagePtr = damageByMove;
            AT(damagePtr, firstOffset) = value;
            damage = AT(damagePtr, firstOffset);
            AT(remainingByMove, firstOffset) = hp - damage;
            if (fightTrainerAiIsWazaTypeId(c.trainer, firstMove, 1) == 1) {
                if (bestDamage < damage && AT(damagePtr, firstOffset) != 0)
                    bestDamage = damage;
                s32 remaining = AT(remainingByMove, firstOffset);
                if (remaining <= 0) {
                    if (bestRemaining < remaining)
                        bestRemaining = remaining;
                    AT(averages, firstOffset) = fightTrainerAiGetWazaAvg(c.trainer, firstMove);
                    c.average = AT(averages, firstOffset);
                    if (c.bestAverage < c.average)
                        c.bestAverage = c.average;
                }
            }
        }
    }

    partId = part;
    __cntlzw(__cntlzw(__cntlzw(partId)));
    c.rev = revise;
    revise = (u8)c.count;
    divisor = c.rev * 2 + 1;
    for (i = 0; i < c.count; i++) {
        __cntlzw(revise);
        index = i;
        move = c.moves[i];
        if (move) {
            slot = slots[i];
            if (slot >= 0) {
                u16 element = fightTrainerAiGetWazaZokuseiDataId(c.trainer, move, c.pokemon);
                u8 range = fightTrainerAiGetWazaRangeId(c.trainer, move);
                AiWazaFunc function = wazaDB_GetFightTrainerAiWazaValueFuncPtr(move);
                value = fightTrainerAiWazaDoWazaValueFunc(c.trainer, c.pokemon, move, c.defender);
                offset = index * 4;
                scorePtr = scores;
                AT(scorePtr, offset) = value;
                if ((u8)fightTrainerAiWazaDoWazaHitFunc(c.trainer, c.pokemon, move, c.defender) == 1) {
                    if (function == fightTrainerAiWazaValueToriaezutukae)
                        AT(scorePtr, offset) = fightTrainerAiAddValueByAddsubDataId(AT(scorePtr, offset), c.trainer, 58);
                    else
                        AT(scorePtr, offset) = fightTrainerAiAddValueByAddsubDataId(AT(scorePtr, offset), c.trainer, 56);
                } else
                    AT(scorePtr, offset) = fightTrainerAiAddValueByAddsubDataId(AT(scorePtr, offset), c.trainer, 57);
                if (element != 9 && fightTrainerAiIsWazaTypeId(c.trainer, move, 1) == 1) {
                    if (fightTrainerAiGetFightOutPokemonZokuseiDataIdWazaJoutaiDataId(
                            c.trainer, c.defender, element, fightTrainerAiGetWazaIryoku(c.trainer, move)) == 0x42)
                        AT(scorePtr, offset) = fightTrainerAiAddValueByAddsubDataId(AT(scorePtr, offset), c.trainer, 59);
                    if (fightTrainerAiGetFightOutPokemonZokuseiDataIdWazaJoutaiDataId(
                            c.trainer, c.defender, element, fightTrainerAiGetWazaIryoku(c.trainer, move)) == 0x43)
                        AT(scorePtr, offset) = fightTrainerAiAddValueByAddsubDataId(AT(scorePtr, offset), c.trainer, 60);
                }
                for (u16 typeIndex = 0; typeIndex < 3; typeIndex++) {
                    u8 type = fightTrainerAiGetWazaTypeId(c.trainer, move, (u8)typeIndex);
                    if (type)
                        AT(scorePtr, offset) = fightTrainerAiReviseValueByAddsubDataId(
                            AT(scorePtr, offset), fightTrainerPokemonPartDB_GetWazaTypeRevise(partId, type), c.trainer,
                            61);
                }
                if (element != 9) {
                    for (u16 preferenceIndex = 0; preferenceIndex < 2; preferenceIndex++) {
                        u32 preferred = fightTrainerAiDB_GetZokuseiReviseZokuseiDataId(aiDataId, (u8)preferenceIndex);
                        if (preferred != 9 && element == preferred)
                            AT(scorePtr, offset) = fightTrainerAiReviseValueByAddsubDataId(
                                AT(scorePtr, offset), fightTrainerAiDB_GetZokuseiReviseValue(aiDataId, (u8)preferenceIndex), c.trainer,
                                62);
                    }
                }
                for (moveTypeIndex = 0; moveTypeIndex < 3; moveTypeIndex++) {
                    u8 type = fightTrainerAiGetWazaTypeId(c.trainer, move, (u8)moveTypeIndex);
                    if (type) {
                        for (preferredTypeIndex = 0; preferredTypeIndex < 2; preferredTypeIndex++) {
                            u8 preferred = fightTrainerAiDB_GetWazaTypeReviseTypeDataId(aiDataId, (u8)preferredTypeIndex);
                            if (preferred && type == preferred)
                                AT(scorePtr, offset) = fightTrainerAiReviseValueByAddsubDataId(
                                    AT(scorePtr, offset), fightTrainerAiDB_GetWazaTypeReviseValue(aiDataId, (u8)preferredTypeIndex),
                                    c.trainer, 63);
                        }
                    }
                }
                if (fightTrainerAiIsWazaTypeId(c.trainer, move, 1) == 1) {
                    if (bestDamage <= AT(damageByMove, offset))
                        AT(scorePtr, offset) = fightTrainerAiAddValueByAddsubDataId(AT(scorePtr, offset), c.trainer, 64);
                    s32 remaining = AT(remainingByMove, offset);
                    if (remaining < 0)
                        AT(scorePtr, offset) = fightTrainerAiAddValueByAddsubDataId(AT(scorePtr, offset), c.trainer, 65);
                    if (remaining <= 0)
                        AT(scorePtr, offset) = fightTrainerAiAddValueByAddsubDataId(AT(scorePtr, offset), c.trainer, 66);
                    if (remaining <= 0 && c.bestAverage <= AT(averages, offset))
                        AT(scorePtr, offset) = fightTrainerAiAddValueByAddsubDataId(AT(scorePtr, offset), c.trainer, 67);
                }
                if (fightTrainerAiIsWazaTypeId(c.trainer, move, 2) == 1 &&
                    (u8)fightTrainerAiIsFightOutPokemonNokoriHpHikui(c.trainer, c.pokemon) == 1)
                    AT(scorePtr, offset) = fightTrainerAiAddValueByAddsubDataId(AT(scorePtr, offset), c.trainer, 68);
                if (fightTrainerAiIsWazaAvgTakai(c.trainer, move) == 1)
                    AT(scorePtr, offset) = fightTrainerAiAddValueByAddsubDataId(AT(scorePtr, offset), c.trainer, 69);
                if (range == 4 && fightFloorGetValidFightOutPokemonCount(0, 1, c.defender, 1) >= 2)
                    AT(scorePtr, offset) = fightTrainerAiAddValueByAddsubDataId(AT(scorePtr, offset), c.trainer, 70);
                if ((u8)fightTrainerAiIsFightOutPokemonNokoriWazaPpHikui(c.trainer, c.pokemon, (u8)slot) == 1)
                    AT(scorePtr, offset) = fightTrainerAiAddValueByAddsubDataId(AT(scorePtr, offset), c.trainer, 71);
                if (fightTrainerAiGetWazaRiskFlag(c.trainer, move) == 1)
                    AT(scorePtr, offset) = fightTrainerAiAddValueByAddsubDataId(AT(scorePtr, offset), c.trainer, 72);
                if (dbgMenuFightGetFightTrainerAiLastValueReviseFlag() == 1) {
                    AT(scorePtr, offset) =
                        fightTrainerAiAddValue(AT(scorePtr, offset), (HSD_Rand() % divisor) - c.rev);
                }
            }
        }
    }

    s32 selected = fightTrainerAiGetValueAryMaxBanme(scores, c.count, 1);
    s32 result = -1;
    if (selected >= 0)
        result = selected;
    return result;
}
#undef AT
#pragma pop

static s32 _fightTrainerAiWazaSubDefensePokemon(
    FIGHT_TRAINER *trainer, FightOutPokemon *pokemon, u16 moveCount, u16 *moves, u16 enemyCount,
    FightOutPokemon **enemies, FightOutPokemon **selectedDefense, s16 *selectedSlot) {
    s32 scores[8],damage[8];
    u16 j;s16 count;u16 i;s32 maximum;s32 bestDamage;
    FightOutPokemon *allies[8];
    u16 aiDataId = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(trainer));
    u8 revise = fightTrainerAiDB_GetLastValueRevise(aiDataId);
    u16 electricMoves[11]={52,83,172,53,126,299,7,315,307,221,237};
    s16 choiceSlots[8];
    u8 canKnockout[8],canHit[8];
    u16 statusMoves[4]={92,261,77,139};
    s16 slot;
    u16 hiddenPower,hiddenElement;
    u8 fixed=fightOutPokemon_GetFixAiWaza(pokemon);
    u16 allyCount=fightFloorGetFightTrainerFightOutPokemonPtrAry(0,trainer,allies,1,1);
    fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0,pokemon);
    if(fixed==6){for(u16 i=0;i<allyCount;i++){
        FightOutPokemon *ally=allies[i];
        if(!ally||!fightOutPokemonCheckFightOut(ally)||pokemon==ally)continue;
        if(fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer,ally,18)==1&&fightTrainerAiIsFightOutPokemonJoutaiDataId(trainer,ally,58)==0){
            count=0;
            for(j=0;j<11;j++){
                if(electricMoves[j]==237){pokemonGetMezamerupower(fightOutPokemonGetPokemonPtr(pokemon),&hiddenPower,&hiddenElement);if(hiddenElement!=10)continue;}
                if(fightTrainerAiCheckHaveFightOutPokemonWazaDataId(trainer,pokemon,electricMoves[j],&slot,1)!=0&&slot>=0)choiceSlots[count++]=slot;
            }
            if(count>0){slot=choiceSlots[HSD_Rand()%count];if(selectedDefense)*selectedDefense=ally;if(selectedSlot)*selectedSlot=slot;return -1;}
        }
        if((fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer,ally,62)==1||fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer,ally,63)==1)&&fightTrainerAiIsFightOutPokemonJoutaiNormal(trainer,ally)==1){
            count=0;
            for(j=0;j<4;j++)if(fightTrainerAiCheckHaveFightOutPokemonWazaDataId(trainer,pokemon,statusMoves[j],&slot,1)!=0&&slot>=0)choiceSlots[count++]=slot;
            if(count>0){slot=choiceSlots[HSD_Rand()%count];if(selectedDefense)*selectedDefense=ally;if(selectedSlot)*selectedSlot=slot;return -1;}
        }
        u8 swap=0;
        if(fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer,ally,54)==1)swap=1;
        if(fightTrainerAiGetFightOutPokemonKeyPlayerFlag(trainer,ally)==2&&(fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer,ally,37)==1||fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer,ally,74)==1))swap=1;
        if(fightTrainerAiGetFightOutPokemonKeyPlayerFlag(trainer,ally)==3&&(fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer,pokemon,37)==1||fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer,pokemon,74)==1))swap=1;
        if(swap==1&&fightTrainerAiCheckHaveFightOutPokemonWazaDataId(trainer,pokemon,285,&slot,1)!=0&&slot>=0){if(selectedDefense)*selectedDefense=ally;if(selectedSlot)*selectedSlot=slot;return -1;}
        u8 boost=0;
        if((u8)fightTrainerAiIsFightOutPokemonAllAbiCntTakai(trainer,ally)==0){
            if(fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer,ally,20)==1)boost=1;
            u16 item=fightTrainerAiGetFightOutPokemonSoubiItemSoubiDataId(trainer,ally);
            if(item==8||item==9)boost=1;
        }
        if(boost==1&&fightTrainerAiCheckHaveFightOutPokemonWazaDataId(trainer,pokemon,207,&slot,1)!=0&&slot>=0){if(selectedDefense)*selectedDefense=ally;if(selectedSlot)*selectedSlot=slot;return -1;}
        if((u8)fightTrainerAiIsFightOutPokemonAllAbiCntTakai(trainer,ally)==1&&(u8)fightTrainerAiIsFightOutPokemonAllAbiCntTakai(trainer,pokemon)==0&&fightTrainerAiCheckHaveFightOutPokemonWazaDataId(trainer,pokemon,244,&slot,1)!=0&&slot>=0){if(selectedDefense)*selectedDefense=ally;if(selectedSlot)*selectedSlot=slot;return -1;}
    }}
    for(u16 i=0;i<8;i++){scores[i]=0;damage[i]=0;canKnockout[i]=0;canHit[i]=0;}
    bestDamage=0;
    for(i=0;i<enemyCount;i++){
        FightOutPokemon *enemy=enemies[i];
        if(enemy&&fightOutPokemonGetFightEntryId(enemy)>=0){
            u16 hp=fightTrainerAiGetFightOutPokemonNowHp(trainer,enemy);
            maximum=0;
            for(j=0;j<moveCount;j++){
                u16 move=moves[j];
                if(move&&move!=0x176){
                    s32 hit = fightTrainerAiWazaDoWazaHitFunc(trainer, pokemon, move, enemy);
                    if ((u8)hit == 1) canHit[i] = 1;
                    if(fightTrainerAiIsWazaTypeId(trainer,move,1)!=0){
                        s32 amount=fightTrainerAiWazaDoWazaDamageFunc(trainer,pokemon,move,enemy,1);
                        if(maximum<amount)maximum=amount;
                        if((s32)hp<fightTrainerAiWazaDoWazaDamageFunc(trainer,pokemon,move,enemy,0)&&(u8)hit==1)canKnockout[i]=1;
                    }
                }
            }
            damage[i]=maximum;
            if(bestDamage<damage[i])bestDamage=damage[i];
        }
    }
    for(i=0;i<enemyCount;i++){
        FightOutPokemon *enemy=enemies[i];
        if(enemy&&fightOutPokemonGetFightEntryId(enemy)>=0){
            fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0,enemy);
            scores[i] = fightAi_ThreatEnemyValue(trainer, pokemon, enemy, -1, 1, canHit[i], canKnockout[i]);
            if(dbgMenuFightGetFightTrainerAiLastValueReviseFlag()==1)scores[i]=fightTrainerAiAddValue(scores[i],(HSD_Rand()%(revise*2+1))-revise);
        }
    }
    s32 selected=fightTrainerAiGetValueAryMaxBanme(scores,enemyCount,1);
    if(selected<0)return -1;
    fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0,enemies[selected]);
    return selected;
}

extern "C" s32 fightTrainerAiWazaSelectDefensePokemon(void) {
    return 0;
}

s32 fightTrainerAiWazaDoWazaDamageFightPokemonFunc(
    FIGHT_TRAINER *trainer, FightOutPokemon *attacker, u16 move, FightPokemon *defender, u8 sum) {
    FightOutPokemon *enemies[8];
    u16 aiDataId = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(trainer));
    AiReserveWazaFunc function;
    if (fightTrainerAiDB_GetWazaDamageFlag(aiDataId) == 1) {
        function = wazaDB_GetFightTrainerAiWazaDamageFightPokemonFuncPtr(move);
        if (!function) function = fightTrainerAiWazaDamageFightPokemonNull;
    } else {
        return 0;
    }
    u16 count = fightFloorGetFightTrainerFightOutPokemonPtrAry(0, trainer, enemies, 0, 1);
    u8 range = wazaDB_GetRangeId(move);
    u16 i;
    s32 result = 0;
    if (sum == 1) {
        switch (range) {
        case 0: case 3:
            result = function(trainer, attacker, move, defender);
            break;
        case 2: case 4: case 6:
            for (i = 0; i < count; i++) {
                result += function(trainer, attacker, move, defender);
            }
            break;
        case 1: case 5: case 7:
            result = function(trainer, attacker, move, defender);
            break;
        }
    } else {
        result = function(trainer, attacker, move, defender);
    }
    return result;
}

s32 fightTrainerAiWazaDoWazaDamageFunc(
    FIGHT_TRAINER *trainer, FightOutPokemon *attacker, u16 move, FightOutPokemon *defender, u8 sum) {
    FightOutPokemon *enemies[8];
    u16 aiDataId = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(trainer));
    AiWazaFunc function;
    if (fightTrainerAiDB_GetWazaDamageFlag(aiDataId) == 1) {
        function = wazaDB_GetFightTrainerAiWazaDamageFuncPtr(move);
        if (!function) function = fightTrainerAiWazaDamageNull;
    } else {
        return 0;
    }
    u16 count = fightFloorGetFightTrainerFightOutPokemonPtrAry(0, trainer, enemies, 0, 1);
    u8 range = wazaDB_GetRangeId(move);
    u16 i;
    s32 result = 0;
    if (sum == 1) {
        switch (range) {
        case 0: case 3:
            result = function(trainer, attacker, move, defender);
            break;
        case 2: case 4: case 6:
            for (i = 0; i < count; i++) {
                result += function(trainer, attacker, move, defender);
            }
            break;
        case 1: case 5: case 7:
            result = function(trainer, attacker, move, defender);
            break;
        }
    } else {
        result = function(trainer, attacker, move, defender);
    }
    return result;
}

s32 fightTrainerAiWazaDoWazaHitFunc(FIGHT_TRAINER *trainer, FightOutPokemon *attacker, u16 move, FightOutPokemon *defender) {
    FightOutPokemon *enemies[8];
    u16 aiDataId = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(trainer));
    AiWazaFunc function;
    if (fightTrainerAiDB_GetWazaHitFlag(aiDataId) == 1) {
        function = wazaDB_GetFightTrainerAiWazaHitFuncPtr(move);
        if (!function) function = fightTrainerAiWazaHitNull;
    } else {
        return 1;
    }
    u16 count = fightFloorGetFightTrainerFightOutPokemonPtrAry(0, trainer, enemies, 0, 1);
    u8 range = wazaDB_GetRangeId(move);
    s32 result = 0;
    switch (range) {
    case 0: case 3:
        if (_fightTrainerAiWazaDoWazaHitFuncPre(trainer, attacker, move, defender) == 0) return 0;
        return function(trainer, attacker, move, defender);
    case 2: case 4: case 6:
        for (u16 i = 0; i < count; i++) {
            if (_fightTrainerAiWazaDoWazaHitFuncPre(trainer, attacker, move, defender) == 0)
                result = 0;
            else
                result = function(trainer, attacker, move, enemies[i]);
            if ((u8)result == 1) return result;
        }
        return result;
    case 1: case 5: case 7:
        if (_fightTrainerAiWazaDoWazaHitFuncPre(trainer, attacker, move, defender) == 0) return 0;
        result = function(trainer, attacker, move, defender);
    default:
        return result;
    }
}

static u8 _fightTrainerAiWazaDoWazaHitFuncPre(
    FIGHT_TRAINER *trainer, FightOutPokemon *attacker, u16 move, FightOutPokemon *defender) {
    s16 movePower;
    u8 range;
    u16 element;
    u8 canHit;

    movePower = fightTrainerAiGetWazaIryoku(trainer,move);
    element = fightTrainerAiGetWazaZokuseiDataId(trainer, move, attacker);
    range = fightTrainerAiGetWazaRangeId(trainer, move);
    canHit = 1;
    if (fightOutPokemonCheckFightOut(defender) == 0) {
        return 0U;
    }
    if ((move != 0) && (move != 0x176) && (range != 7) && (range != 5)) {
        if ((fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer, defender, 0xA) == 1) && (element == 0xD) && (movePower != 0)) {
            canHit = 0;
        }
        if ((fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer, defender, 0xB) == 1) && (element == 0xB) && (movePower != 0)) {
            canHit = 0;
        }
        if ((fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer, defender, 0x12) == 1) && (element == 0xA) && (fightTrainerAiIsFightOutPokemonJoutaiDataId(trainer, defender, 7) == 0)) {
            canHit = 0;
        }
        if ((fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer, defender, 0x2B) == 1) && (wazaDB_GetBouon(move) == 1)) {
            canHit = 0;
        }
    }
    return canHit;
}

s32 fightTrainerAiWazaDoWazaValueFunc(FIGHT_TRAINER *trainer, FightOutPokemon *attacker, u16 move, FightOutPokemon *defender) {
    AiWazaFunc function;
    u16 aiDataId = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(trainer));
    if (fightTrainerAiDB_GetWazaInitValueFlag(aiDataId) == 1) {
        function = wazaDB_GetFightTrainerAiWazaValueFuncPtr(move);
        if (function == NULL) {
            function = fightTrainerAiWazaValueNull;
        }
    } else {
        return 0;
    }
    return function(trainer, attacker, move, defender);
}
