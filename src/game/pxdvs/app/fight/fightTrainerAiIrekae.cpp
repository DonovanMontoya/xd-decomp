#include <game/pxdvs/app/deck/deck_layout.hpp>
#include <game/maximum/GSAPI/baselib/random.h>
#include <game/pxdvs/app/fight/fightTrainerAiIrekaePrivate.hpp>
extern "C" {
u8 fightTrainerAiIrekae_SelComboPartner(FIGHT_TRAINER *trainer, FightPokemon *candidate, FightOutPokemon *partner) {
    void *pokemon=fightPokemonGetPokemonPtr(candidate);
    const DeckTrainer *deck=DeckTrainer::getDeckTrainerObj(fightTrainer_GetFightTrainerDataId(trainer));
    for(u8 index=0;index<4;index++){
        u16 combo=deck->getComboID(index);
        if(!combo)continue;
        FightComboId *entry=comboid+combo;
        u8 mode=entry->inverted;
        if(entry->count==2){
            if(!partner)continue;
            void *other=fightOutPokemonGetPokemonPtr(partner);
            u8 otherFirst=pokemon_GetComboPartner(other,index,1);
            u8 otherSecond=pokemon_GetComboPartner(other,index,0);
            u8 first=pokemon_GetComboPartner(pokemon,index,1);
            u8 second=pokemon_GetComboPartner(pokemon,index,0);
            if(mode==0&&((otherFirst==1&&second==1)||(otherSecond==1&&first==1)))return 1;
            if(mode==1&&otherFirst==1&&second==1)return 2;
        }
        if(entry->count==1){
            u8 first=pokemon_GetComboPartner(pokemon,index,1);
            u8 second=pokemon_GetComboPartner(pokemon,index,0);
            if(first==1||second==1){if(mode==0)return 1;if(mode==1)return 0;}
        }
    }
    return 0;
}

s32 fightTrainerAiSelectFightActionIrekae(FIGHT_TRAINER *arg0, FightOutPokemon *arg1, u16 arg2) {
    s16 temp_r3;

    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(arg0));
    fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0, arg1);
    if (fightTrainerAiGetFightPokemonIrekaeModosuValue(arg0, arg1, arg2) <= 0) {
        return 0;
    }
    temp_r3 = fightTrainerAiSelectIrekaeDasuFightPokemon(arg0, arg2, 1, arg1);
    if (temp_r3 < 0) {
        return 0;
    }
    fightOutPokemonCreateFightAction(arg1, 0, 9, 0, &fight_action_data_turn, temp_r3);
    return 1;
}

enum {
    AI_ADDSUB_ACE = 30,
    AI_ADDSUB_BOSS = 31,
    AI_ADDSUB_COMBO_PARTNER = 27,
    AI_ADDSUB_COMBO_PARTNER_KATAOMOTE = 28,
    AI_ADDSUB_IREKAE_KEY_PLAYER = 29,
    AI_ADDSUB_IREKAE_TEKI_CONTINUING_MOVE_DAMAGE = 49,
    AI_ADDSUB_KOUKANOMI_WAZA_AISYOU_YOI = 37,
    AI_ADDSUB_MIKATA_TO_ONAZI_YOWAI_ZOKUSEI = 39,
    AI_ADDSUB_NOKORI_HP_HIKUI = 33,
    AI_ADDSUB_NONE = 0,
    AI_ADDSUB_SUBAYASA_ITIBAN_TAKAI = 36,
    AI_ADDSUB_TEKI_WAZA_AISYOU_WARUI = 38,
    AI_ADDSUB_TENKOU_AME = 44,
    AI_ADDSUB_TENKOU_ARARE = 47,
    AI_ADDSUB_TENKOU_HARE = 45,
    AI_ADDSUB_TENKOU_SUNAARASI = 46,
    AI_ADDSUB_WAZA_ATARANAI = 34,
    AI_ADDSUB_ZOKUSEI_AISYOU_YOI = 35,
    AI_ADDSUB_ZOKUSEI_REVISE = 32,
    FIGHT_AI_COMBO_PARTNER_MATCH = 1,
    FIGHT_AI_COMBO_PARTNER_RESTRICTED = 2,
    FIGHT_AI_FIGHT_POKEMON_ROSTER_COUNT = 24,
    FIGHT_AI_IREKAE_CANDIDATE_COUNT = 6,
    FIGHT_AI_KEY_PLAYER_ACE = 2,
    FIGHT_AI_KEY_PLAYER_BOSS = 3,
    FIGHT_AI_KEY_PLAYER_STANDARD = 1,
    FIGHT_AI_WAZA_LIST_CAPACITY = 8,
    FIGHT_AI_ZOKUSEI_AISYOU_MODE_WEAKNESS = 2,
    FIGHT_AI_ZOKUSEI_REVISE_COUNT = 2,
    FIGHT_OUT_POKEMON_COUNT = 8,
    FIGHT_TRAINER_IREKAE_CANNOT_FIGHT = 1,
    FIGHT_TRAINER_IREKAE_FIGHT_OUT = 2,
    FIGHT_TRAINER_IREKAE_REFUSED = 3,
    FIGHT_WEATHER_HAIL = 4,
    FIGHT_WEATHER_RAIN = 2,
    FIGHT_WEATHER_SANDSTORM = 3,
    FIGHT_WEATHER_SUNLIGHT = 1,
    JOUTAI_CONTINUING_MOVE = 34,
    JOUTAI_MOVE_RESULT_SUPER_EFFECTIVE = 65,
    MAX_POKEMON_DATA_ID = 65535,
    MIN_AISYOU_VALUE = -65535,
    TOKUSEI_DATA_ID_CHLOROPHYLL = 34,
    TOKUSEI_DATA_ID_RAIN_DISH = 44,
    TOKUSEI_DATA_ID_SAND_VEIL = 8,
    TOKUSEI_DATA_ID_SWIFT_SWIM = 33,
    WAZA_DATA_ID_BATON_PASS = 226,
    WAZA_DATA_ID_NONE = 0,
    WAZA_SHADOW_SPECIAL = 374,
    WAZA_TYPE_ID_IRYOKU = 1,
    ZOKUSEI_DATA_ID_GROUND = 4,
    ZOKUSEI_DATA_ID_ICE = 15,
    ZOKUSEI_DATA_ID_MYSTERY = 9,
    ZOKUSEI_DATA_ID_ROCK = 5,
    ZOKUSEI_DATA_ID_STEEL = 8,
};

s16 fightTrainerAiSelectIrekaeDasuFightPokemon(FIGHT_TRAINER *trainer, u16 fightType, u8 selectType, FightOutPokemon *pokemon)
{
    u16 aiDataId;
    u16 wazaDataId;
    u8 i;
    u16 k;
    u8 partyIndex;
    u16 typeIndex;
    u8 j;
    FightPokemon *candidatePokemon;
    FightPokemon *other;
    FIGHT_TRAINER *otherTrainer;
    FightOutPokemon *enemy;
    FightPokemon *selectedPokemon;
    u16 wazaDataIdAry[FIGHT_AI_WAZA_LIST_CAPACITY];
    FightPokemon *irekaePokemonAry[FIGHT_AI_IREKAE_CANDIDATE_COUNT];
    s32 valueAry[FIGHT_AI_IREKAE_CANDIDATE_COUNT];
    FightOutPokemon *enemies[FIGHT_OUT_POKEMON_COUNT];
    FightOutPokemon *allies[FIGHT_OUT_POKEMON_COUNT];
    FightPokemon *fightPokemonAry[FIGHT_AI_FIGHT_POKEMON_ROSTER_COUNT];
    FightOutSnapshot bios;
    u16 irekaeNum;
    u32 maxSubayasa;
    u16 enemyNum;
    u16 fightWazaNum;
    u8 tenkou;
    u8 lastValueRevise;
    u16 fightPokemonNum;
    s32 maxAisyouValue;
    u16 minPokemonDataId;
    u32 subayasa;
    u16 pokemonDataId;
    u16 wazaNum;
    u8 hitFlag;
    u8 batonPassOut;
    u8 comboPartner;
    u8 keyPlayerFlag;
    u8 reviseIndex;
    u8 reviseZokuseiDataId;
    u16 zokuseiDataId;

    aiDataId = fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(trainer));
    lastValueRevise = fightTrainerAiDB_GetLastValueRevise(aiDataId);
    tenkou = fightTrainerAiGetFightFloorNowTenkouDataId(trainer, 0, 1);
    for (i = 0; i < FIGHT_AI_IREKAE_CANDIDATE_COUNT; i++) valueAry[i] = 0;
    fightOutPokemonBiosCopy(&bios, pokemon);
    if (fightOutPokemonCheckFightOut(pokemon) == 1) {
        batonPassOut = fightOutPokemonIsFightActionAttackWazaOut(pokemon, WAZA_DATA_ID_BATON_PASS, 0);
    }
    irekaeNum = fightTrainerGetIrekaeFightPokemonAry(trainer, irekaePokemonAry);
    enemyNum = fightFloorGetFightTrainerFightOutPokemonPtrAry(0, trainer, enemies, 0, 1);
    fightPokemonNum = fightFloorGetFightTrainerFightPokemonPtrAry(0, trainer, fightPokemonAry, 1, 1);
    fightFloorGetFightTrainerFightOutPokemonPtrAry(0, trainer, allies, 1, 1);
    if (irekaeNum == 0) return -1;
    if (fightTrainerAiDB_GetPokemonSelectRandomFlag(aiDataId) == 1) {
        u16 randomIndex = HSD_Rand() % irekaeNum;
        candidatePokemon = irekaePokemonAry[randomIndex];
        if (candidatePokemon != 0) {
            otherTrainer = fightFloorGetFightPokemonPtrToFightTrainerPtr(0, candidatePokemon);
            return fightPokemon_GetEntryId(candidatePokemon);
        }
    }
    maxSubayasa = 0;
    maxAisyouValue = MIN_AISYOU_VALUE;
    minPokemonDataId = MAX_POKEMON_DATA_ID;
    for (i = 0; i < irekaeNum; i++) {
        candidatePokemon = irekaePokemonAry[i];
        if (candidatePokemon == 0) continue;
        if (fightPokemon_GetEntryId(candidatePokemon) < 0) continue;
        subayasa = fightTrainerAiGetFightPokemonSubayasa(trainer, candidatePokemon);
        s32 aisyouValue = fightTrainerAiGetFightPokemonZokuseiAisyouValue(trainer, candidatePokemon, FIGHT_AI_ZOKUSEI_AISYOU_MODE_WEAKNESS);
        pokemonDataId = pokemon_GetFightTrainerPokemonDataId(fightPokemonGetPokemonPtr(candidatePokemon));
        if (maxSubayasa < subayasa) maxSubayasa = subayasa;
        if (maxAisyouValue < aisyouValue) maxAisyouValue = aisyouValue;
        if (minPokemonDataId > pokemonDataId) minPokemonDataId = pokemonDataId;
    }
    if (fightTrainerAiDB_GetPokemonDataOrderOutFlag(aiDataId) == 1) {
        for (i = 0; i < irekaeNum; i++) {
            candidatePokemon = irekaePokemonAry[i];
            if (candidatePokemon == 0) continue;
            if (fightPokemon_GetEntryId(candidatePokemon) < 0) continue;
            otherTrainer = fightFloorGetFightPokemonPtrToFightTrainerPtr(0, candidatePokemon);
            if (minPokemonDataId < pokemon_GetFightTrainerPokemonDataId(fightPokemonGetPokemonPtr(candidatePokemon))) continue;
            otherTrainer = fightFloorGetFightPokemonPtrToFightTrainerPtr(0, candidatePokemon);
            return fightPokemon_GetEntryId(candidatePokemon);
        }
    }
    for (i = 0; i < irekaeNum; i++) {
        candidatePokemon = irekaePokemonAry[i];
        if (candidatePokemon == 0) continue;
        if (fightPokemon_GetEntryId(candidatePokemon) < 0) continue;
        otherTrainer = fightFloorGetFightPokemonPtrToFightTrainerPtr(0, candidatePokemon);
        fightOutPokemonCreate(pokemon, candidatePokemon, 0);
        wazaNum = fightTrainerAiGetFightOutPokemonWazaDataIdAry(trainer, pokemon, wazaDataIdAry, 0, 1);
        hitFlag = 0;
        for (j = 0; j < enemyNum; j++) {
            enemy = enemies[j];
            if (enemy == 0) continue;
            for (k = 0; k < wazaNum; k++) {
                wazaDataId = wazaDataIdAry[k];
                if (wazaDataId == WAZA_DATA_ID_NONE) continue;
                if (wazaDataId == WAZA_SHADOW_SPECIAL) continue;
                if ((u8)fightTrainerAiWazaDoWazaHitFunc(trainer, pokemon, wazaDataId, enemy) == 1) {
                    hitFlag = 1;
                    break;
                }
            }
            if (hitFlag == 1) break;
        }
        fightOutPokemonBiosCopy(pokemon, &bios);
        fightWazaNum = fightTrainerAiGetFightPokemonWazaDataIdAry(trainer, candidatePokemon, wazaDataIdAry, 0, 1);
        comboPartner = fightTrainerAiIrekae_SelComboPartner(trainer, candidatePokemon, allies[0]);
        if (comboPartner == FIGHT_AI_COMBO_PARTNER_MATCH) valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_COMBO_PARTNER);
        if (comboPartner == FIGHT_AI_COMBO_PARTNER_RESTRICTED) valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_COMBO_PARTNER_KATAOMOTE);
        keyPlayerFlag = fightTrainerAiGetFightPokemonKeyPlayerFlag(trainer, candidatePokemon);
        if (keyPlayerFlag == FIGHT_AI_KEY_PLAYER_STANDARD) valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_IREKAE_KEY_PLAYER);
        if (keyPlayerFlag == FIGHT_AI_KEY_PLAYER_ACE) valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_ACE);
        if (keyPlayerFlag == FIGHT_AI_KEY_PLAYER_BOSS) valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_BOSS);
        for (reviseIndex = 0; reviseIndex < FIGHT_AI_ZOKUSEI_REVISE_COUNT; reviseIndex++) {
            reviseZokuseiDataId = fightTrainerAiDB_GetZokuseiReviseZokuseiDataId(aiDataId, reviseIndex);
            if (reviseZokuseiDataId == ZOKUSEI_DATA_ID_MYSTERY) continue;
            if (fightTrainerAiIsFightPokemonZokuseiDataId(trainer, candidatePokemon, reviseZokuseiDataId) == 1) {
                valueAry[i] = fightTrainerAiReviseValueByAddsubDataId(valueAry[i],
                    fightTrainerAiDB_GetZokuseiReviseValue(aiDataId, reviseIndex), trainer, AI_ADDSUB_ZOKUSEI_REVISE);
            }
        }
        if (fightTrainerAiIsFightPokemonNokoriHpHikui(trainer, candidatePokemon) == 1) {
            valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_NOKORI_HP_HIKUI);
        }
        if (hitFlag == 0) {
            valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_WAZA_ATARANAI);
        }
        if (maxSubayasa <= fightTrainerAiGetFightPokemonSubayasa(trainer, candidatePokemon)) {
            valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_SUBAYASA_ITIBAN_TAKAI);
        }
        if (maxAisyouValue <= fightTrainerAiGetFightPokemonZokuseiAisyouValue(trainer, candidatePokemon, FIGHT_AI_ZOKUSEI_AISYOU_MODE_WEAKNESS)) {
            valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_ZOKUSEI_AISYOU_YOI);
        }
        for (j = 0; j < enemyNum; j++) {
            enemy = enemies[j];
            if (enemy == 0) continue;
            for (k = 0; k < fightWazaNum; k++) {
                wazaDataId = wazaDataIdAry[k];
                if (wazaDataId == WAZA_DATA_ID_NONE) continue;
                zokuseiDataId = fightTrainerAiGetWazaZokuseiDataId(trainer, wazaDataId, pokemon);
                if (zokuseiDataId == ZOKUSEI_DATA_ID_MYSTERY) continue;
                if (fightTrainerAiIsWazaTypeId(trainer, wazaDataId, WAZA_TYPE_ID_IRYOKU) == 0) continue;
                if (fightTrainerAiGetFightOutPokemonZokuseiDataIdWazaJoutaiDataId(trainer, enemy,
                        zokuseiDataId, fightTrainerAiGetWazaIryoku(trainer, wazaDataId)) == JOUTAI_MOVE_RESULT_SUPER_EFFECTIVE) {
                    valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_KOUKANOMI_WAZA_AISYOU_YOI);
                }
            }
        }
        for (j = 0; j < enemyNum; j++) {
            enemy = enemies[j];
            if (enemy == 0) continue;
            u16 enemyWazaNum = fightTrainerAiGetFightOutPokemonWazaDataIdAry(trainer, enemy, wazaDataIdAry, 0, 0);
            for (k = 0; k < enemyWazaNum; k++) {
                wazaDataId = wazaDataIdAry[k];
                if (wazaDataId == WAZA_DATA_ID_NONE) continue;
                zokuseiDataId = fightTrainerAiGetWazaZokuseiDataId(trainer, wazaDataId, enemy);
                if (zokuseiDataId == ZOKUSEI_DATA_ID_MYSTERY) continue;
                if (fightTrainerAiIsWazaTypeId(trainer, wazaDataId, WAZA_TYPE_ID_IRYOKU) == 0) continue;
                if (fightTrainerAiGetFightPokemonZokuseiDataIdWazaJoutaiDataId(trainer, candidatePokemon,
                        zokuseiDataId, fightTrainerAiGetWazaIryoku(trainer, wazaDataId)) == JOUTAI_MOVE_RESULT_SUPER_EFFECTIVE) {
                    valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_TEKI_WAZA_AISYOU_WARUI);
                }
            }
        }
        if (fightTrainerAiDB_GetPokemonSelectWeakPointFlag(aiDataId) == 1) {
            for (typeIndex = 0; typeIndex < *zokusei_data_number; typeIndex++) {
                if (typeIndex == ZOKUSEI_DATA_ID_MYSTERY) continue;
                if (fightTrainerAiGetFightPokemonZokuseiDataIdWazaJoutaiDataId(trainer, candidatePokemon, typeIndex, 1) != JOUTAI_MOVE_RESULT_SUPER_EFFECTIVE) continue;
                for (partyIndex = 0; partyIndex < fightPokemonNum; partyIndex++) {
                    other = fightPokemonAry[partyIndex];
                    if (other == 0) continue;
                    otherTrainer = fightFloorGetFightPokemonPtrToFightTrainerPtr(0, other);
                    if (otherTrainer == 0) continue;
                    u8 irekaeState = fightTrainerCheckCanIrekaeFightPokemon(otherTrainer, other);
                    if (irekaeState == FIGHT_TRAINER_IREKAE_CANNOT_FIGHT) continue;
                    if (irekaeState != FIGHT_TRAINER_IREKAE_FIGHT_OUT && irekaeState != FIGHT_TRAINER_IREKAE_REFUSED) continue;
                    if (fightTrainerAiGetFightPokemonZokuseiDataIdWazaJoutaiDataId(trainer, other, typeIndex, 1) == JOUTAI_MOVE_RESULT_SUPER_EFFECTIVE) {
                        valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_MIKATA_TO_ONAZI_YOWAI_ZOKUSEI);
                    }
                }
            }
        }
        u16 tokuseiAddsubDataId = fightTrainerAiGetFightPokemonIrekaeDasuTokuseiAddsubDataId(trainer, candidatePokemon);
        if (tokuseiAddsubDataId != AI_ADDSUB_NONE) {
            valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, tokuseiAddsubDataId);
        }
        if (tenkou == FIGHT_WEATHER_RAIN) {
            if (fightTrainerAiIsFightPokemonTokuseiDataId(trainer, candidatePokemon, TOKUSEI_DATA_ID_SWIFT_SWIM) == 1 || fightTrainerAiIsFightPokemonTokuseiDataId(trainer, candidatePokemon, TOKUSEI_DATA_ID_RAIN_DISH) == 1) {
                valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_TENKOU_AME);
            }
        } else if (tenkou == FIGHT_WEATHER_SUNLIGHT) {
            if (fightTrainerAiIsFightPokemonTokuseiDataId(trainer, candidatePokemon, TOKUSEI_DATA_ID_CHLOROPHYLL) == 1) {
                valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_TENKOU_HARE);
            }
        } else if (tenkou == FIGHT_WEATHER_SANDSTORM) {
            u8 tenkouFlag = 0;
            if (fightTrainerAiIsFightPokemonTokuseiDataId(trainer, candidatePokemon, TOKUSEI_DATA_ID_SAND_VEIL) == 1) tenkouFlag = 1;
            if (fightTrainerAiIsFightPokemonZokuseiDataId(trainer, candidatePokemon, ZOKUSEI_DATA_ID_STEEL) == 1 || fightTrainerAiIsFightPokemonZokuseiDataId(trainer, candidatePokemon, ZOKUSEI_DATA_ID_ROCK) == 1
                || fightTrainerAiIsFightPokemonZokuseiDataId(trainer, candidatePokemon, ZOKUSEI_DATA_ID_GROUND) == 1) {
                tenkouFlag = 1;
            }
            if (tenkouFlag == 1) {
                valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_TENKOU_SUNAARASI);
            }
        } else if (tenkou == FIGHT_WEATHER_HAIL) {
            if (fightTrainerAiIsFightPokemonZokuseiDataId(trainer, candidatePokemon, ZOKUSEI_DATA_ID_ICE) == 1) {
                valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_TENKOU_ARARE);
            }
        }
        for (j = 0; j < enemyNum; j++) {
            enemy = enemies[j];
            if (enemy == 0) continue;
            if (fightTrainerAiIsFightOutPokemonJoutaiDataId(trainer, enemy, JOUTAI_CONTINUING_MOVE) == 1) {
                u16 motoWazaDataId = fightOutPokemon_GetMotoWazaDataId(enemy);
                s32 damage = fightTrainerAiWazaDoWazaDamageFightPokemonFunc(trainer, enemy,
                    motoWazaDataId, candidatePokemon, 0);
                if (damage >= pokemon_GetHp(fightPokemon_GetPokemonBuffPtr(candidatePokemon))) {
                    valueAry[i] = fightTrainerAiAddValueByAddsubDataId(valueAry[i], trainer, AI_ADDSUB_IREKAE_TEKI_CONTINUING_MOVE_DAMAGE);
                }
            }
        }
        if (dbgMenuFightGetFightTrainerAiLastValueReviseFlag() == 1) {
            valueAry[i] = fightTrainerAiAddValue(valueAry[i], HSD_Rand() % (lastValueRevise * 2 + 1) - lastValueRevise);
        }
    }
    s32 selectedIndex = fightTrainerAiGetValueAryMaxBanme(valueAry, irekaeNum, 1);
    if (selectedIndex < 0) return -1;
    selectedPokemon = irekaePokemonAry[selectedIndex];
    if (selectedPokemon == 0) return -1;
    otherTrainer = fightFloorGetFightPokemonPtrToFightTrainerPtr(0, selectedPokemon);
    return fightPokemon_GetEntryId(selectedPokemon);
}

s32 fightTrainerAiGetFightPokemonIrekaeModosuValue(FIGHT_TRAINER *trainer, FightOutPokemon *pokemon, u16 target) {
    FightOutPokemon *enemies[8];
    u16 moves[8];
    u16 i;u16 move;u16 j;FightOutPokemon *enemy;
    fightTrainerDB_GetAiDataId(fightTrainer_GetFightTrainerDataId(trainer));
    s32 value=0;
    fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0,pokemon);
    u16 speed=fightTrainerAiGetFightOutPokemonBasisSubayasa(trainer,pokemon);
    u16 moveCount=fightTrainerAiGetFightOutPokemonWazaDataIdAry(trainer,pokemon,moves,0,1);
    u16 count=fightFloorGetFightTrainerFightOutPokemonPtrAry(0,trainer,enemies,0,1);
    u8 knockout=0;
    u8 canHit=0;
    for(i=0;i<count;i++){
        enemy=enemies[i];
        if(enemy){
            u16 hp=fightTrainerAiGetFightOutPokemonNowHp(trainer,enemy);
            for(j=0;j<moveCount;j++){
                move=moves[j];
                if(move&&move!=0x176){
                    s32 hit=fightTrainerAiWazaDoWazaHitFunc(trainer,pokemon,move,enemy);
                    if((u8)hit==1)canHit=1;
                    if(fightTrainerAiIsFightOutPokemonJoutaiKie(trainer,enemy)==1)canHit=1;
                    if(fightTrainerAiIsWazaTypeId(trainer,move,1)!=0&&(s32)hp<fightTrainerAiWazaDoWazaDamageFunc(trainer,pokemon,move,enemy,0)&&(u8)hit==1)knockout=1;
                }
            }
        }
    }
    if(fightTrainerAiGetFightOutPokemonKeyPlayerFlag(trainer,pokemon)!=0)value=fightTrainerAiAddValueByAddsubDataId(0,trainer,1);
    if(fightTrainerAiIsFightOutPokemonNokoriHpHikui(trainer,pokemon)==0)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,2);
    else if(fightTrainerAiGetFightOutPokemonKeyPlayerFlag(trainer,pokemon)!=0)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,3);
    if(fightTrainerAiIsFightOutPokemonAllAbiCntTakai(trainer,pokemon)==1)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,4);
    if(fightTrainerAiIsFightOutPokemonAllAbiCntHikui(trainer,pokemon)==1)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,5);
    if(canHit==0)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,6);
    if(knockout==1)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,7);
    if(fightTrainerAiIsFightOutPokemonNokoriHpHikui(trainer,pokemon)==1){for(i=0;i<count;i++)if(enemies[i]&&fightTrainerAiGetFightOutPokemonBasisSubayasa(trainer,enemies[i])>speed)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,8);}
    u16 status=fightTrainerAiGetFightOutPokemonIrekaeJoutaiBadJoutaiAddsbuDataId(trainer,pokemon);
    if((u16)status)value=fightTrainerAiAddValueByAddsubDataId(value,trainer,status);
    for(i=0;i<count;i++){
        enemy=enemies[i];
        if(enemy&&fightTrainerAiIsFightOutPokemonJoutaiDataId(trainer,enemy,0x22)==1){
            s32 damage=fightTrainerAiWazaDoWazaDamageFunc(trainer,pokemon,fightOutPokemon_GetMotoWazaDataId(enemy),enemy,0);
            if(damage>=(s32)fightOutPokemonNowHpWaruValue(pokemon,1))value=fightTrainerAiAddValueByAddsubDataId(value,trainer,0x1A);
        }
    }
    return value;
}

u16 fightTrainerAiGetFightPokemonIrekaeDasuTokuseiAddsubDataId(void *trainer,void *pokemon) {
    u8 weather=fightTrainerAiGetFightFloorNowTenkouDataId(trainer,0,1);
    FightOutPokemon *enemies[8];
    u16 abilities[10]={1,2,35,36,45,50,53,54,59,70};
    u16 count=fightFloorGetFightTrainerFightOutPokemonPtrAry(0,trainer,enemies,0,1);
    if(fightTrainerAiIsFightPokemonTokuseiDataId(trainer,pokemon,22)==1){
        for(u16 i=0;i<count;i++){
            u16 attack=fightTrainerAiGetFightOutPokemonBasisPhyAtk(trainer,enemies[i]);
            u16 special=fightTrainerAiGetFightOutPokemonBasisSpeAtk(trainer,enemies[i]);
            if(attack<special)continue;
            return 40;
        }
    }
    if(fightTrainerAiIsFightPokemonTokuseiDataId(trainer,pokemon,36)==1){
        for(u16 i=0;i<count;i++){
            u16 j;
            u8 found=0;
            for(j=0;j<10;j++)if(fightTrainerAiIsFightOutPokemonTokuseiDataId(trainer,enemies[i],abilities[j])==1){found=1;break;}
            if(found!=1)return 41;
        }
    }
    if((u8)weather!=0){if(fightTrainerAiIsFightPokemonTokuseiDataId(trainer,pokemon,77)==1)return 42;if(fightTrainerAiIsFightPokemonTokuseiDataId(trainer,pokemon,13)==1)return 43;}
    return 0;
}

u16 fightTrainerAiGetFightOutPokemonIrekaeJoutaiBadJoutaiAddsbuDataId(void *arg0, void *arg1) {
    s32 temp_r3;
    s8 temp_r28;
    s8 temp_r29;

    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0,arg1,9) == 1) {
        return 9U;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0xA) == 1) {
        return 0xAU;
    }
    temp_r28 = fightOutPokemonGetKaisuuJoutaiDataId(arg1, 0x1E);
    temp_r29 = fightOutPokemonGetNowKaisuuJoutaiDataId(arg1, 0x1E);
    if ((fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x1E) == 1) && (fightTrainerAiIsFightOutPokemonNokoriHpHikui(arg0, arg1) == 0) && ((s32) (temp_r29 + 1) >= temp_r28)) {
        return 0xBU;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0xE) == 1) {
        return 0xCU;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x17) == 1) {
        return 0xDU;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x18) == 1) {
        return 0xEU;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x19) == 1) {
        return 0xFU;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x1B) == 1) {
        return 0x10U;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x1C) == 1) {
        return 0x11U;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x1D) == 1) {
        return 0x12U;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x26) == 1) {
        return 0x13U;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x27) == 1) {
        return 0x14U;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x28) == 1) {
        return 0x15U;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x29) == 1) {
        return 0x16U;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x2A) == 1) {
        return 0x17U;
    }
    if (fightTrainerAiIsFightOutPokemonJoutaiDataId(arg0, arg1, 0x30) == 1) {
        return 0x18;
    }
    return 0;
}

}
