#include <game/pxdvs/app/fight/fightMenuMessage.hpp>
#include <global.h>
extern "C" f64 sqrt(f64);
extern "C" {
extern u8 ActionSeqNo,WildPokemonCatchFlag;extern u8 ServerWork[8];extern u32 GetFailMsgTbl[5],GetYaseiFailMsgTbl[5];extern u8 ITEM_MonsGetFail[],ITEM_MonsGetSuccess[];
const u16 *GSmsgGetGSchar(u32);u32 GSthreadGetCurrentThread();u16 HSD_Rand();u8 darkPokemonBiosGetHokakuritu(u16);u8 darkPokemonBiosGetSnatchSuccessFlag(u16);u8 darkPokemonBiosGetLevel(u16);void *darkPokemonGetDarkPokemon(u32);
void *fightFloorGetFightOutPokemonPtrToFightTrainerPtr(void*,void*);void *fightFloorGetFightOutPokemonPtrToHeroPtr(void*,void*);s32 fightFloorGetFightPokemonEntryCntInc(void*);u32 fightFloor_GetEncountDataId(void*);u32 fightFloor_GetEncountFloorId();u8 fightFloor_GetFightKind(void*);u8 fightFloor_GetFightKindBossFlag(void*);u8 fightFloor_GetFightKindDoZukanTukamaetaFlag(void*);u8 fightFloor_GetFightKindGetFriendFlag(void*);u8 fightFloor_GetFightType(void*);u8 fightFloor_GetFightTypeEntryPokemonNum(void*);s32 fightFloor_GetStockPokemonNum(void*);u8 fightFloor_GetTikeiDataId(void*);u8 fightFloor_GetTrainer(void*);u32 fightFloor_GetTurnCount(void*);
void fightFloor_SetStockPokemonBallID(void*,s32,u8);void fightFloor_SetStockPokemonNum(void*,u8);void fightFloor_SetStockPokemonPtr(void*,s32,void*);u32 fightItem_GetCount(void*);u16 fightItem_GetItemDataId(void*);
void fightMainAllCamera(s32,s32);void fightMenuCloseMsg();u32 fightMenuGetFightOutPokemonPtrToStatusMenuId(void*,u32,s32);void fightMsgctrlSetValue(u32,u32);
const u16 *fightOutPokemonGetNicknamePtr(void*);void *fightOutPokemonGetPokemonPtr(void*);void fightOutPokemonHokakuEffect(void*,u8,u16,u8,u8*);u8 fightOutPokemonIsJoutaiDataId(void*,u16);u8 fightOutPokemonIsZokuseiDataId(void*,u16);void *fightOutPokemon_GetFightItemPtr(void*);void *fightOutPokemon_GetFightPokemonPtr(void*);void *fightOutPokemon_GetMotoFightPokemonPtr(void*);
void fightPokemonCreate(void*,void*,void*,s32);void fightPokemonGetFriendFormPokemonFriendFilterId(void*,s32);void *fightPokemonGetPokemonPtr(void*);void fightPokemon_SetCatchEntryFlag(void*,u8);void fightPokemon_SetHokakuFlag(void*,u8);void fightSeqCheckSetHensinBuffToMotoFightPokemon(void*,u16);void fightSeqKizetuInit(void*);void fightSeqOpenMsg(u32);u8 *fightSeq_GetWazaSeq();void fightSeq_JumpWazaSeq(const u8*);void fightSeq_NextWazaSeq(u32);
void *fightTargetGetPtrAsNowFightType(u32,s32);void fightTrainerHokakuThrowEffect(void*,u16,u8);u8 fightTrainerIsGcHero(void*);void *fightTrainerSearchInvalidFightPokemonPtr(void*,u8);void fightTrainer_SetNigeruCount(void*,u32);u8 figthOutPokemonGetLevel(void*);
void *getDeckDarkPokemonObj__15DeckDarkPokemonFUl(u32);u8 getRevers__15DeckDarkPokemonCFv(void*);s16 heroCatchPokemon(void*,void*,u32,u32,u8);void *heroGetStatus(void*,u16,u16);s32 itemDB_GetBuff(u16);u32 itemDB_GetName(u16);void menuCloseCustom(u32,u32,s32);void menuNameEntryOpen(u32,void*);s8 menuSubOpenYesNoField();u8 pokemonCheckValid(void*);u8 pokemonDB_GetGet(u16);u32 pokemonDB_GetTukamaetaFlag(u32);
u32 pokemonGetLevelToExp(void*,u8);u8 pokemonIsDarkPokemon(void*);u8 pokemonIsJoutaiDataId(void*,u16);void pokemonResetBasisStatus(void*);void pokemonSetCountAsJoutaiDataId(void*,u16,u32);void pokemonSetOnDarkPokemonFlag(void*,u8);void pokemonSetOnZukanFlag(void*,u8);u16 pokemon_GetDarkpokemonDataId(void*);u16 pokemon_GetHp(void*);u16 pokemon_GetMaxHp(void*);const u16 *pokemon_GetNicknamePtr(void*);u16 pokemon_GetPokemonDataId(void*);void pokemon_SetExp(void*,u32);void pokemon_SetFightTrainerPokemonDataId(void*,u16);void pokemon_SetHp(void*,u16);void pokemon_SetLevel(void*,u8);void setPlace__11DarkPokemonF16darkPokemonWhereUc(void*,s32,u8);void setReversPattern__11DarkPokemonFUc(void*,u8);void soundOpenPlayME(u32,u32,u32);void winMsgOpenField(u32,s32,s32);
u8 fightSeqItemSeq_AddPoke__FP7PokemonUcP13FIGHT_TRAINERP4Hero(void*,u8,void*,void*);
void WS_GETEND(void) {
    ActionSeqNo = 1;
}

void WS_ITEMEND(void) {
    ActionSeqNo = 1;
}

void WS_ITEM_CONDITION_RECOVER(void) {
    fightSeq_GetWazaSeq();
    fightSeq_NextWazaSeq(1);
}

void WS_ITEM_HP_KAIFUKU(void) {
    fightSeq_GetWazaSeq();
    fightSeq_NextWazaSeq(1);
}

void WS_NICKNAME(void) {
    fightSeq_GetWazaSeq();
    fightSeq_NextWazaSeq(5);
}

void WS_ZUKAN(void) {
    fightSeq_GetWazaSeq();
    fightSeq_NextWazaSeq(1);
}

void WS_ZUKAN_CHECK(void) {
    fightSeq_GetWazaSeq();
    fightSeq_NextWazaSeq(5);
}

void WS_ADD_POKE(void) {
    s32 temp_r3;
    void *temp_r28;
    void *temp_r28_2;
    void *temp_r27;
    void *temp_r26;
    u8 temp_r25;
    void *temp_r24;
    void *temp_r23;
    u8 temp_r23_2;
    u8 temp_r29;
    u8 var_r31;
    u8 *temp_r30;

    var_r31 = 0;
    temp_r29 = fightFloor_GetFightType(0);
    temp_r30 = fightSeq_GetWazaSeq();
    temp_r28 = fightTargetGetPtrAsNowFightType(0x11, 0);
    void *item=fightOutPokemon_GetFightItemPtr(temp_r28);
    u16 itemId=fightItem_GetItemDataId(item);
    temp_r25 = itemDB_GetBuff(itemId);
    temp_r27 = fightTargetGetPtrAsNowFightType(0x12, 0);
    void *original=fightOutPokemon_GetMotoFightPokemonPtr(temp_r27);
    temp_r26 = fightPokemonGetPokemonPtr(original);
    temp_r24 = fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0, temp_r27);
    temp_r28_2 = fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0, temp_r28);
    temp_r23 = fightFloorGetFightOutPokemonPtrToHeroPtr(0, temp_r28);
    if (fightFloor_GetFightKind(0) == 0xC) {
        var_r31 = fightSeqItemSeq_AddPoke__FP7PokemonUcP13FIGHT_TRAINERP4Hero(temp_r26, temp_r25, temp_r28_2, temp_r23);
    } else if (pokemonIsDarkPokemon(temp_r26) == 1) {
        temp_r3 = fightFloor_GetStockPokemonNum(0);
        fightFloor_SetStockPokemonBallID(0, temp_r3, temp_r25);
        fightFloor_SetStockPokemonPtr(0, temp_r3, temp_r26);
        fightFloor_SetStockPokemonNum(0, (u8) (temp_r3 + 1));
        temp_r23_2 = fightMenuGetFightOutPokemonPtrToStatusMenuId(temp_r27, temp_r29, 0);
        if (GSthreadGetCurrentThread() != 0U) {
            menuCloseCustom(temp_r23_2, 2, 1);
        } else {
            menuCloseCustom(temp_r23_2, 2, 0);
        }
    }
    pokemon_SetHp(temp_r26, 0U);
    pokemon_SetHp(fightOutPokemonGetPokemonPtr(temp_r27),0);
    fightSeqKizetuInit(temp_r27);
    fightPokemon_SetHokakuFlag(fightOutPokemon_GetFightPokemonPtr(temp_r27),1);
    fightSeqCheckSetHensinBuffToMotoFightPokemon(temp_r27, 0xD2);
    fightTrainer_SetNigeruCount(temp_r24, 1);
    if (var_r31 == 1) {
        fightMainAllCamera(1, 0);
        fightSeq_NextWazaSeq(5);
        return;
    }
    if (fightFloor_GetFightKind(0) == 0xC) {
        fightSeqOpenMsg(0x5002);
        fightMenuCloseMsg();
    }
    fightSeq_JumpWazaSeq(*(const u8**)(temp_r30+1));
}

u8 fightSeqItemSeq_AddPoke__FP7PokemonUcP13FIGHT_TRAINERP4Hero(void *arg0, u8 arg1, void *arg2, void *arg3) {
    u8 var_r29;
    s32 temp_r28;
    u8 temp_r27;
    void *temp_r26;
    void *temp_r25;
    void *temp_r3_4;
    s16 temp_r3_2;
    u8 temp_r3;
    u32 exp;
    u8 revers;
    void *temp_r3_3;
    u16 hpPercent;
    u16 previousHP;
    u16 restoredHP;

    var_r29 = 0;
    temp_r28 = fightFloor_GetEncountFloorId();
    temp_r25 = getDeckDarkPokemonObj__15DeckDarkPokemonFUl(pokemon_GetDarkpokemonDataId(arg0));
    temp_r26 = darkPokemonGetDarkPokemon(pokemon_GetDarkpokemonDataId(arg0));
    temp_r27 = (u8)fightFloor_GetFightTypeEntryPokemonNum(0);
    if (fightFloor_GetFightKind(0) == 0xC) {
        WildPokemonCatchFlag = 1;
        fightMsgctrlSetValue(0x16, (u32)pokemon_GetNicknamePtr(arg0));
        winMsgOpenField(0x4F85, 1, 1);
        if (menuSubOpenYesNoField() == 0) {
            menuNameEntryOpen(4,0);
        }
    }
    if (pokemonIsDarkPokemon(arg0) == 1) {
        previousHP = pokemon_GetHp(arg0);
        u16 maxHP = pokemon_GetMaxHp(arg0);
        hpPercent = previousHP * 100 / maxHP;
        temp_r3 = darkPokemonBiosGetLevel(pokemon_GetDarkpokemonDataId(arg0));
        pokemon_SetLevel(arg0, temp_r3);
        exp = pokemonGetLevelToExp(arg0, temp_r3);
        pokemon_SetExp(arg0, exp);
        pokemonResetBasisStatus(arg0);
        maxHP = pokemon_GetMaxHp(arg0);
        restoredHP = hpPercent * maxHP / 100;
        if ((restoredHP == 0) && (previousHP != 0)) {
            restoredHP = 1;
        }
        pokemon_SetHp(arg0, restoredHP);
    }
    revers = getRevers__15DeckDarkPokemonCFv(temp_r25);
    setReversPattern__11DarkPokemonFUc(temp_r26, revers);
    pokemon_SetFightTrainerPokemonDataId(arg0, 0);
    temp_r3_2 = heroCatchPokemon(arg3, arg0, temp_r28, arg1, 1);
    if (temp_r3_2 == -1) {
        var_r29 = 1;
    }
    if ((var_r29 == 0) && (temp_r3_2 >= 0)) {
        temp_r25 = fightTrainerSearchInvalidFightPokemonPtr(arg2, temp_r27);
        temp_r3_3 = temp_r25;
        if (temp_r3_3 != 0) {
            temp_r3_4 = heroGetStatus(arg3, 3, (u16) temp_r3_2);
            if ((temp_r3_4 != 0) && (pokemonCheckValid(temp_r3_4) == 1)) {
                if (temp_r26 != 0U) {
                    setPlace__11DarkPokemonF16darkPokemonWhereUc(temp_r26, 1, 0);
                }
                if (pokemonIsJoutaiDataId(temp_r3_4, 4) == 1) {
                    pokemonSetCountAsJoutaiDataId(temp_r3_4, 4, 1);
                }
                fightPokemonCreate(arg2, temp_r3_3, temp_r3_4, fightFloorGetFightPokemonEntryCntInc(0));
                fightPokemon_SetCatchEntryFlag(temp_r3_3, 1);
                if ((fightFloor_GetFightKindGetFriendFlag(0) == 1) && (fightFloor_GetFightKindBossFlag(0) == 1) && (fightTrainerIsGcHero(arg2) == 1)) {
                    fightPokemonGetFriendFormPokemonFriendFilterId(temp_r3_3, 3);
                }
            }
        }
    }
    if ((fightFloor_GetFightKindDoZukanTukamaetaFlag(0) == 1) && (fightTrainerIsGcHero(arg2) == 1)) {
        pokemonSetOnZukanFlag(arg0, 1);
        pokemonSetOnDarkPokemonFlag(arg0, 1);
    }
    return var_r29;
}

void WS_BALL_THROW(void) {
    u32 threshold;
    u32 value;
    u8 rate = 0;
    void* target;
    u8 shakes;
    u8 work[8];
    void* pokemon;
    u16 darkId;
    u16 ball;
    u32 tikei;
    void* attacker;
    u16 monsId;
    void* item;
    u32 level;
    s32 hp;
    s32 maxHp;
    u8 catchRate;
    u8 bonus;
    void* trainer;
    bonus = 0;
    fightFloor_GetEncountDataId(0);
    fightSeq_GetWazaSeq();
    tikei = fightFloor_GetTikeiDataId(0);
    attacker = fightTargetGetPtrAsNowFightType(0x11, 0);
    item = fightOutPokemon_GetFightItemPtr(attacker);
    fightItem_GetCount(item);
    ball = fightItem_GetItemDataId(item);
    target = fightTargetGetPtrAsNowFightType(0x12, 0);
    pokemon = fightOutPokemonGetPokemonPtr(target);
    darkId = pokemon_GetDarkpokemonDataId(pokemon);
    monsId = pokemon_GetPokemonDataId(pokemon);
    level = figthOutPokemonGetLevel(target);
    hp = pokemon_GetHp(pokemon);
    maxHp = pokemon_GetMaxHp(pokemon);
    trainer = fightFloorGetFightOutPokemonPtrToFightTrainerPtr(0, attacker);
    if (pokemonIsDarkPokemon(pokemon) == 1) {
        catchRate = darkPokemonBiosGetHokakuritu(darkId);
    } else {
        catchRate = pokemonDB_GetGet(monsId);
    }

    switch (ball) {
    case 2:
        rate = 20;
        break;
    case 3:
        rate = 15;
        break;
    case 4:
    case 5:
        rate = 10;
        break;
    case 6:
        if (fightOutPokemonIsZokuseiDataId(target, 0xB) == 1 || fightOutPokemonIsZokuseiDataId(target, 6) == 1) {
            rate = 30;
        } else {
            rate = 10;
        }
        break;
    case 7:
        if ((u16)(tikei - 3) <= 1 || tikei == 5) {
            rate = 35;
        } else {
            rate = 10;
        }
        break;
    case 8:
        if (level < 40) {
            rate = 40 - level;
            if (rate < 10) {
                rate = 10;
            }
        } else {
            rate = 10;
        }
        break;
    case 9:
        if (pokemonIsDarkPokemon(pokemon) == 1) {
            if (darkPokemonBiosGetSnatchSuccessFlag(darkId) == 1) {
                bonus = 1;
            }
        } else if ((bool)pokemonDB_GetTukamaetaFlag(0) == 1) {
            bonus = 1;
        }
        if (bonus == 1) {
            rate = 30;
        } else {
            rate = 10;
        }
        break;
    case 10:
        rate = fightFloor_GetTurnCount(0) + 10;
        if (rate > 40) {
            rate = 40;
        }
        break;
    case 11:
    case 12:
        rate = 10;
        break;
    }

    if (ball == 1 || darkId == 1) {
        shakes = 4;
    } else {
        value = ((catchRate * rate) / 10 * (maxHp * 3 - hp * 2)) / (maxHp * 3);
        if (fightOutPokemonIsJoutaiDataId(target, 8) == 1 || fightOutPokemonIsJoutaiDataId(target, 7) == 1) {
            value *= 2;
        }
        if (fightOutPokemonIsJoutaiDataId(target, 3) == 1 || fightOutPokemonIsJoutaiDataId(target, 4) == 1 ||
            fightOutPokemonIsJoutaiDataId(target, 5) == 1 || fightOutPokemonIsJoutaiDataId(target, 6) == 1) {
            value = (value * 15) / 10;
        }
        if (value >= 0xFF) {
            shakes = 4;
        } else {
            u32 root = (u32)sqrt((f64)(0xFF0000U / value));
            threshold = 0xFFFF0U / (u32)sqrt((f64)root);
            for (shakes = 0; shakes < 4; shakes++) {
                if ((u16)HSD_Rand() >= threshold) {
                    break;
                }
            }
        }
    }

    fightTrainerHokakuThrowEffect(trainer, ball, 0);
    fightOutPokemonHokakuEffect(target, shakes, ball, 0, work);
    if (!fightFloor_GetTrainer(0)) {
        fightTrainerHokakuThrowEffect(trainer, ball, 3);
    }
    if (fightFloor_GetFightKind(0) == 0xC || fightFloor_GetFightKind(0) == 0xD) {
        fightMsgctrlSetValue(0x5D, 0);
        fightMsgctrlSetValue(0x29, (u32)GSmsgGetGSchar(itemDB_GetName(ball)));
        fightMenuOpenMsg(0x4FFC);
    } else {
        fightMsgctrlSetValue(0x5D, 0);
        fightMenuOpenMsg(0x4FD9);
    }
    fightTrainerHokakuThrowEffect(trainer, ball, 1);
    fightTrainerHokakuThrowEffect(trainer, ball, 2);
    if (fightFloor_GetTrainer(0)) {
        fightTrainerHokakuThrowEffect(trainer, ball, 3);
    }
    fightOutPokemonHokakuEffect(target, shakes, ball, 1, work);
    fightMsgctrlSetValue(0x16, (u32)fightOutPokemonGetNicknamePtr(target));
    if (shakes >= 4) {
        fightTrainerHokakuThrowEffect(trainer, ball, 4);
        if (fightFloor_GetFightKind(0) == 0xC || fightFloor_GetFightKind(0) == 0xD) {
            fightMsgctrlSetValue(0x5D, 0);
            fightMenuOpenMsg(0x4FF9);
        } else {
            fightMsgctrlSetValue(0x5D, 0);
            fightMenuOpenMsg(0x4FE0);
        }
        soundOpenPlayME(0x36B, 0, 0xFF);
        fightTrainerHokakuThrowEffect(trainer, ball, 5);
        fightMenuCloseMsg();
        fightSeq_JumpWazaSeq(ITEM_MonsGetSuccess);
    } else {
        fightOutPokemonHokakuEffect(target, shakes, ball, 2, work);
        ServerWork[5] = shakes;
        if (fightFloor_GetFightKind(0) == 0xC || fightFloor_GetFightKind(0) == 0xD) {
            fightMenuOpenMsg(GetYaseiFailMsgTbl[ServerWork[5]]);
        } else {
            fightMenuOpenMsg(GetFailMsgTbl[ServerWork[5]]);
        }
        fightOutPokemonHokakuEffect(target, shakes, ball, 3, work);
        fightMenuCloseMsg();
        fightSeq_JumpWazaSeq(ITEM_MonsGetFail);
    }
    fightTrainerHokakuThrowEffect(trainer, ball, 6);
    fightOutPokemonHokakuEffect(target, shakes, ball, 4, work);
}

}
