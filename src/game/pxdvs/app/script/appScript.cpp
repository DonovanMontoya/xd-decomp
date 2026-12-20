#pragma defer_codegen on
#pragma force_active on
extern "C" {
#include <libc/stdio.h>
}
#include <game/pxdvs/app/script/appScriptPrivate.hpp>
#include <game/pxdvs/GSAPI/GSgfxM/video.hpp>

using namespace GSscript;

extern "C" {
void appScriptPlayME_Thread(u8,u32,u32,u8);
void appScriptCommonCall(int);
}

struct ScriptPrintBuffer { char text[256]; };
static const ScriptPrintBuffer scriptPrintInitial = {0};

static void _appScriptModelSetVisibility(_GSmodel*, void*);

extern "C" void GSlogWrite(const char*, ...);

static inline char* scriptPrintString(tigaVariant* value, char* buffer) {
    if (value->type == 3) return value->value.string;
    return value->getCnvString(buffer);
}

static inline GSresID* scriptPrintPeople(tigaVariant* value) {
    if (value->type == 0x23) return (GSresID*)value->value.pointer;
    tigaErrMessage("people not access");
    return 0;
}

AppScript* scriptCreateAppScript() {
    return new AppScript;
}

AppScript::AppScript() {
    memset(waza, 0, sizeof(waza));
}

AppScript::~AppScript() {}

void AppScript::mapping() {
    memset(waza, 0, sizeof(waza));
}

void AppScript::unmapping() {}

tigaWaza* AppScript::allocWazaPtr() {
    tigaWaza* p;
    for (p = &waza[0]; p != &waza[7]; p++) {
        if (p->sequence == 0) {
            p->sequence = 0;
            p->wazaSequence = 0;
            return p;
        }
    }
    return 0;
}

void AppScript::freeWazaPtr(tigaWaza* target) {
    tigaWaza* p;
    if (target == 0) {
        return;
    }
    for (p = &waza[0]; p != &waza[7]; p++) {
        if (p == target) {
            target->sequence = 0;
            target->wazaSequence = 0;
        }
    }
}

void AppScript::unload() {
    tigaWaza* p;
    for (p = &waza[0]; p != &waza[7]; p++) {
        if (p->wazaSequence != 0 || p->sequence != 0) {
            if (p->wazaSequence != 0) {
                WazaSequence_Stop(p->wazaSequence);
                WazaSequence_Free(p->wazaSequence);
            }
            if (p->sequence != 0) {
                Sequence_Free(p->sequence);
            }
            field934--;
            p->sequence = 0;
            p->wazaSequence = 0;
        }
    }
}

int AppScript::execExtendMethod(int group, int cmd, tigaVariant* args, tigaVariant* result) {
    int ret = 0;
    switch (group) {
    case 0x23:
        ret = cmpPeople(cmd, args, result);
        break;
    case 0x21:
        ret = cmpCamera(cmd, args, result);
        break;
    case 0x25:
        ret = cmpPokemon(cmd, args, result);
        break;
    case 0x26:
        ret = cmpFloor(cmd, args, result);
        break;
    case 0x27:
        ret = cmpTask(cmd, args, result);
        break;
    case 0x28:
        ret = cmpMenu(cmd, args, result);
        break;
    case 0x29:
        ret = cmpFade(cmd, args, result);
        break;
    case 0x2A:
        ret = cmpFight(cmd, args, result);
        break;
    case 0x2B:
        ret = cmpHero(cmd, args, result);
        break;
    case 0x2C:
        ret = cmpLight(cmd, args, result);
        break;
    case 0x2D:
        ret = cmpModel(cmd, args, result);
        break;
    case 0x2E:
        ret = cmpCol(cmd, args, result);
        break;
    case 0x2F:
        ret = cmpSound(cmd, args, result);
        break;
    case 0x30:
        ret = cmpPad(cmd, args, result);
        break;
    case 0x31:
        ret = cmpMail(cmd, args, result);
        break;
    case 0x32:
        ret = cmpDirection(cmd, args, result);
        break;
    case 0x33:
        ret = cmpTv(cmd, args, result);
        break;
    case 0x34:
        ret = cmpSodateya(cmd, args, result);
        break;
    case 0x3A:
        ret = cmpWaza(cmd, args, result);
        break;
    case 0x3B:
        ret = cmpDarkPokemon(cmd, args, result);
        break;
    case 0x3C:
        ret = cmpEsaba(cmd, args, result);
        break;
    }
    return ret;
}

int AppScript::execExtendGlobalFunction(int cmd, tigaVariant* args, tigaVariant* result) {
    s32 a;
    GSresID rid;
    switch (cmd) {
    case 0x81: {
        u32 id = appScriptGetInt(&args[0]);
        if (id != 0 && id <= *flag_data_number) {
            GSflagOn(id);
        }
        break;
    }
    case 0x82: {
        u32 id = appScriptGetInt(&args[0]);
        if (id != 0 && id <= *flag_data_number) {
            GSflagOff(id);
        }
        break;
    }
    case 0x83: {
        u32 id = appScriptGetInt(&args[0]);
        s32 value = appScriptGetInt(&args[1]);
        if (id != 0 && id <= *flag_data_number) {
            GSflagSet(id, value);
        }
        break;
    }
    case 0x84: {
        u32 id = appScriptGetInt(&args[0]);
        if (id != 0 && id <= *flag_data_number) {
            appScriptSetInt(result, GSflagTest(id));
        }
        break;
    }
    case 0x85: {
        u32 id = appScriptGetInt(&args[0]);
        if (id != 0 && id <= *flag_data_number) {
            appScriptSetInt(result, GSflagGet(id));
        }
        break;
    }
    case 0x88:
        fncPrintf(args);
        break;
    case 0x89:
        appScriptSetInt(result, scriptGetRandom(appScriptGetInt(&args[0])));
        break;
    case 0x8A: {
        a = appScriptGetInt(&args[0]);
        darkPokemonBiosSetInfomation(a, appScriptGetInt(&args[1]));
        break;
    }
    case 0x8B:
        appScriptSetInt(result, andFlagTest(args));
        break;
    case 0x8C:
        appScriptSetInt(result, orFlagTest(args));
        break;
    case 0x8E:
        commonCall(args, result);
        break;
    case 0x8F:
        floorSetDispScriptInfo(appScriptGetInt(&args[0]) != 0);
        break;
    case 0x91:
        floorSetHumanColision(appScriptGetInt(&args[0]) != 0);
        break;
    case 0x92:
        appScriptSetInt(result, floorGetHumanColision());
        break;
    case 0x93: {
        a = appScriptGetInt(&args[0]);
        peopleSetTresureSearchDistance(a, appScriptGetFloat(&args[1]));
        break;
    }
    case 0x94:
        appScriptSetVar(result, 8, GSmsgGetGSchar(appScriptGetInt(&args[0])));
        break;
    case 0x95: {
        rid.group = floorGetCurrentGroupID();
        rid.id = floorTresureGetResID(appScriptGetInt(&args[0]));
        appScriptSetResource(result, &rid);
        break;
    }
    case 0x96:
        appScriptSetInt(result, pokemonDB_GetName(appScriptGetInt(&args[0])));
        break;
    case 0x97: {
        tigaArrayFixed* array;
        if (args->type == 7) {
            array = (tigaArrayFixed*)args->value.pointer;
        } else {
            tigaErrMessage("pokemon not access");
            array = 0;
        }
        appScriptSetInt(result, appScriptGetInt(array->get(appScriptGetInt(&args[1]))));
        break;
    }
    case 0x98:
        appScriptSetInt(result, wazaDB_GetHidenFlag(appScriptGetInt(&args[0])));
        break;
    case 0x99: {
        a = (s32)appScriptGetVec(&args[1]);
        appScriptSetFloat(result, PSVECDistance(appScriptGetVec(&args[0]), (GSvec*)a));
        break;
    }
    case 0x9A: {
        if (args->type == 0x23) {
            if (args->type == 0x23) {
                args = (tigaVariant*)args->value.pointer;
            } else {
                tigaErrMessage("people not access");
                args = 0;
            }
            GSresFreeResource(floorGetCurrentGroupID(), ((GSresID*)args)->id);
        } else if (args->type == 1) {
            args = (tigaVariant*)appScriptGetInt(args);
            GSresFreeResource(floorGetCurrentGroupID(), (s32)args);
        }
        break;
    }
    case 0x9B: {
        f32 scale = appScriptGetFloat(&args[0]);
        a = appScriptGetInt(&args[1]);
        s32 b = appScriptGetInt(&args[2]);
        s32 c = appScriptGetInt(&args[3]);
        s32 d = appScriptGetInt(&args[4]);
        scriptGlowStart(a, (bool)b, c != 0, d != 0, appScriptGetInt(&args[5]), scale);
        break;
    }
    case 0x9C:
        scriptGlowEnd();
        break;
    case 0x9D: {
        s32 id = appScriptGetInt(&args[0]);
        f32 visible = appScriptGetFloat(&args[1]);
        f32 x = appScriptGetFloat(&args[2]);
        f32 y = appScriptGetFloat(&args[3]);
        scriptSetLensFlare(id, (bool)visible, x, y, appScriptGetFloat(&args[4]));
        break;
    }
    case 0x9E: {
        rid.group = floorGetCurrentGroupID();
        rid.id = appScriptGetInt(&args[0]);
        appScriptSetResource(result, &rid);
        break;
    }
    case 0x9F:
        appScriptSetFloat(result, GSgfxVideoGetVsyncRate());
        break;
    case 0xA0:
        appScriptSetInt(result, pokecoloGetCountryCode());
        break;
    case 0xA1:
        appScriptSetInt(result, pokecoloGetLanguage());
        break;
    }
    return 0;
}

int AppScript::getExtendVariable(tigaVariant* var, int id, int) {
    if (id >= 0x80 && id <= 0x120) {
        appScriptSetVar(var, 0x23, (GSresID*)resIdTable + (id - 0x80));
        return 1;
    }
    if (id >= 0x200 && id <= 0x2FF) {
        int idx = id - 0x200;
        if (idx >= 0 && idx < arrayCount) {
            appScriptSetVar(var, 7, arrays[idx]);
        } else {
            var->type = 1;
            var->value.integer = 0;
        }
        return 1;
    }
    return 0;
}

int AppScript::setExtendVariable(tigaVariant*, int, int) {
    return 0;
}

int AppScript::fncPrintf(tigaVariant* args) {
    ScriptPrintBuffer buffer = scriptPrintInitial;
    int length = 0;
    int argument = 1;
    char* format = scriptPrintString(args, (char*)field954);
    for (; *format != 0; ++format) {
        if (*format == '%') {
            ++format;
            if (*format == 'd' || *format == 'D') {
                if (args[argument].type == 1) {
                    length = sprintf(buffer.text, "%s%d", buffer.text, appScriptGetInt(&args[argument]));
                } else {
                    GSlogWrite("script error line[%d] : printf argument %d error \n", Tiga::m_cpCurrentObject->currentThread->lineNumber, argument);
                    return 0;
                }
            } else if (*format == 'f' || *format == 'F') {
                if (args[argument].type == 2) {
                    length = sprintf(buffer.text, "%s%f", buffer.text, appScriptGetFloat(&args[argument]));
                } else {
                    GSlogWrite("script error line[%d] : printf argument %d error \n", Tiga::m_cpCurrentObject->currentThread->lineNumber, argument);
                    return 0;
                }
            } else if (*format == 's' || *format == 'S') {
                if (args[argument].type == 3) {
                    length = sprintf(buffer.text, "%s%s", buffer.text, scriptPrintString(&args[argument], (char*)field954));
                } else {
                    GSlogWrite("script error line[%d] : printf argument %d error \n", Tiga::m_cpCurrentObject->currentThread->lineNumber, argument);
                    return 0;
                }
            } else if (*format == 'c' || *format == 'C') {
                if (args[argument].type == 3) {
                    length = sprintf(buffer.text, "%s%c", buffer.text, scriptPrintString(&args[argument], (char*)field954));
                } else {
                    GSlogWrite("script error line[%d] : printf argument %d error \n", Tiga::m_cpCurrentObject->currentThread->lineNumber, argument);
                    return 0;
                }
            } else if (*format == 'v' || *format == 'V') {
                if (args[argument].type == 4) {
                    GSvec* vector = appScriptGetVec(&args[argument]);
                    length = sprintf(buffer.text, "%s x:%f y:%f z:%f", buffer.text, vector->param1, vector->param2, vector->param3);
                } else {
                    GSlogWrite("script error line[%d] : printf argument %d error \n", Tiga::m_cpCurrentObject->currentThread->lineNumber, argument);
                    return 0;
                }
            } else if (*format == 'p' || *format == 'P') {
                if (args[argument].type == 0x23) {
                    GSresID* person = scriptPrintPeople(&args[argument]);
                    length = sprintf(buffer.text, "%s grpID:%d resID:%d", buffer.text, person->group, person->id);
                } else {
                    GSlogWrite("script error line[%d] : printf argument %d error \n", Tiga::m_cpCurrentObject->currentThread->lineNumber, argument);
                    return 0;
                }
            }
            ++argument;
        } else if (*format == '\\') {
            ++format;
            if (*format == 'n') {
                sprintf(buffer.text, "%s\n", buffer.text);
                GSlogWrite(buffer.text);
                for (int i = 0; i < 256; ++i) buffer.text[i] = 0;
                length = 0;
            } else if (*format == 't') {
                length = sprintf(buffer.text, "%s\t", buffer.text);
            }
        } else {
            buffer.text[length] = (s8)*format;
            ++length;
        }
    }
    if (buffer.text[length] != '\n' && length != 0) {
        buffer.text[length] = '\n';
        GSlogWrite(buffer.text);
    }
    return 0;
}

int AppScript::andFlagTest(tigaVariant* args) {
    u8 result;
    int i;
    char* fmt;
    i = 1;
    result = 1;
    fmt = appScriptGetString(args, (char*)field954);
    for (; *fmt != 0; fmt++) {
        if (*fmt == '0') {
            if (GSflagTest(appScriptGetInt(&args[i])) == 1) {
                result = 0;
            }
            i++;
        } else if (*fmt == '1') {
            if (GSflagTest(appScriptGetInt(&args[i])) == 0) {
                result = 0;
            }
            i++;
        } else {
            return -1;
        }
    }
    return result;
}

int AppScript::orFlagTest(tigaVariant* args) {
    u8 result;
    int i;
    char* fmt;
    i = 1;
    result = 0;
    fmt = appScriptGetString(args, (char*)field954);
    for (; *fmt != 0; fmt++) {
        if (*fmt == '0') {
            if (GSflagTest(appScriptGetInt(&args[i])) == 0) {
                result = 1;
            }
            i++;
        } else if (*fmt == '1') {
            if (GSflagTest(appScriptGetInt(&args[i])) == 1) {
                result = 1;
            }
            i++;
        } else {
            return -1;
        }
    }
    return result;
}

int AppScript::commonCall(tigaVariant* args, tigaVariant* result) {
    s32 count;
    s32 id;
    id = appScriptGetInt(&args[0]);
    count = appScriptGetInt(&args[1]);
    floorGetCommonScript()->runParamsWait(id, &args[2], count, 0);
    return 1;
}

int AppScript::cmpPokemon(int cmd, tigaVariant* args, tigaVariant* result) {
    Pokemon* p;
    if (cmd != 0x10) {
        if (args->type != 0x25) {
            appScriptSetInt(result, 0);
            return 1;
        }
        p = appScriptGetPokemon(args);
    }
    switch (cmd) {
    case 0x10:
        scriptPlayPokemonNakigoe(appScriptGetInt(&args[1]));
        break;
    case 0x13:
        pokemonPlayVoice(p);
        break;
    case 0x12: {
        s32 a = appScriptGetInt(&args[1]);
        pokemonWazaCopy(p, a, appScriptGetInt(&args[2]));
        break;
    }
    case 0x11:
        pokemonWazaForget(p, appScriptGetInt(&args[1]));
        break;
    case 0x14:
        appScriptSetInt(result, pokemonGetWazaCount(p));
        break;
    case 0x15:
        appScriptSetInt(result, pokemonBiosGetCatchBallId(p));
        break;
    case 0x16:
        appScriptSetVar(result, 8, pokemon_GetNicknamePtr(p));
        break;
    case 0x18:
        appScriptSetInt(result, pokemonBiosGetDarkFlag(p));
        break;
    case 0x19:
        appScriptSetInt(result, pokemonBiosGetPokemonWazaDataId(p, appScriptGetInt(&args[1])));
        break;
    case 0x1A:
        appScriptSetInt(result, pokemonBiosGetHp(p));
        break;
    case 0x1B:
        appScriptSetInt(result, pokemonBiosGetDp(p));
        break;
    case 0x1C:
        appScriptSetInt(result, pokemonBiosGetPokemonDataId(p));
        break;
    case 0x1D:
        appScriptSetInt(result, p->isLegend());
        break;
    case 0x1E:
        appScriptSetInt(result, pokemonBiosGetFriend(p));
        break;
    case 0x1F:
        appScriptSetInt(result, pokemonDB_GetName(pokemonBiosGetPokemonDataId(p)));
        break;
    case 0x20:
        appScriptSetInt(result, pokemonBiosGetItemDataId(p));
        break;
    case 0x21:
        appScriptSetInt(result, pokemonBiosGetCatchTrainerRnd(p));
        break;
    case 0x22: {
        s32 a = appScriptGetInt(&args[1]);
        s32 b = appScriptGetInt(&args[2]);
        appScriptSetInt(result, pokemonSetWazaStatus(p, a, b != 0));
        break;
    }
    case 0x23:
        appScriptSetInt(result, scriptPokemonRememberWaza(p, appScriptGetInt(&args[1])));
        break;
    case 0x24:
        appScriptSetInt(result, pokemonDB_GetTeachWaza(pokemonBiosGetPokemonDataId(p), scriptPokemonTeachWazaIndex(appScriptGetInt(&args[1]))));
        break;
    case 0x25:
        appScriptSetInt(result, menuPokemonStatusOpenWazaLearn(p, appScriptGetInt(&args[1])));
        break;
    case 0x26:
        appScriptSetInt(result, menuPokemonStatusOpenWazaLearnList(p, appScriptGetInt(&args[1])));
        break;
    }
    return 0;
}

int AppScript::cmpTask(int cmd, tigaVariant* args, tigaVariant* result) {
    switch (cmd) {
    case 0x10: {
        s32 a = appScriptGetInt(&args[1]);
        s32 b = appScriptGetInt(&args[2]);
        s32 c = appScriptGetInt(&args[3]);
        s32 d = appScriptGetInt(&args[4]);
        floorExecScriptInteger(a, b, c, d, appScriptGetInt(&args[5]));
        break;
    }
    case 0x11: {
        s32 a = appScriptGetInt(&args[1]);
        s32 b = appScriptGetInt(&args[2]);
        s32 c = appScriptGetInt(&args[3]);
        s32 d = appScriptGetInt(&args[4]);
        floorExecScriptIntegerThread(a, b, c, d, appScriptGetInt(&args[5]));
        break;
    }
    case 0x12: {
        char* name = appScriptGetString(&args[1], (char*)field954);
        s32 a = appScriptGetInt(&args[2]);
        s32 b = appScriptGetInt(&args[3]);
        s32 c = appScriptGetInt(&args[4]);
        floorExecScriptIntegerByName(name, a, b, c, appScriptGetInt(&args[5]));
        break;
    }
    case 0x13: {
        char* name = appScriptGetString(&args[1], (char*)field954);
        s32 a = appScriptGetInt(&args[2]);
        s32 b = appScriptGetInt(&args[3]);
        s32 c = appScriptGetInt(&args[4]);
        floorExecScriptIntegerByNameThread(name, a, b, c, appScriptGetInt(&args[5]));
        break;
    }
    case 0x14:
        appScriptSetInt(result, floorGetScriptResult());
        break;
    case 0x15:
        scriptWaitTime(appScriptGetFloat(&args[1]));
        break;
    }
    return 0;
}

int AppScript::cmpFade(int cmd, tigaVariant* args, tigaVariant* result) {
    switch (cmd) {
    case 0x10: {
        s32 id = appScriptGetInt(&args[1]);
        fadeSet(id, appScriptGetFloat(&args[2]));
        break;
    }
    case 0x11:
        appScriptSetInt(result, fadeCheck(appScriptGetInt(&args[1]) != 0));
        break;
    }
    return 0;
}

int AppScript::cmpFight(int command, GSscript::tigaVariant* args, GSscript::tigaVariant* result)
{
    FIGHT_ENCOUNT* encount;
    switch (command) {
    case 0x10: appScriptSetInt(result, scriptEncount(appScriptGetInt(&args[1]), appScriptGetInt(&args[2]) != 0, appScriptGetInt(&args[3]))); break;
    case 0x11: appScriptSetInt(result, fightEncount(appScriptGetInt(&args[1]))); break;
    case 0x12: appScriptSetInt(result, fightGetFightResultId()); break;
    case 0x13: fightSoundOpenPlay(appScriptGetInt(&args[1]) != 0); break;
    case 0x14: fightSoundOpenPlayEnv(appScriptGetInt(&args[1]) != 0); break;
    case 0x15:
        if (darkPokemonGetDarkPokemon((u16)appScriptGetInt(&args[1]))->getStatus() > 2) {
            fightEncount(appScriptGetInt(&args[2]));
        } else {
            fightEncount(appScriptGetInt(&args[3]));
        }
        break;
    case 0x16: result->value.pointer = fightEncountGetStrObj(); break;
    case 0x17:
        encount = fightEncountGetStrObj();
        if (encount->getDirtyFlag() == 1) {
            encount->clear();
        }
        encount->setField(appScriptGetInt(&args[1]));
        break;
    case 0x18: appScriptSetInt(result, fightEncountGetStrObj()->getField()); break;
    case 0x19:
        encount = fightEncountGetStrObj();
        appScriptSetInt(result, encount->getMsg(appScriptGetInt(&args[1])));
        break;
    case 0x1A:
        encount = fightEncountGetStrObj();
        if (encount->getDirtyFlag() == 1) {
            encount->clear();
        }
        encount->setMsg(appScriptGetInt(&args[1]), appScriptGetInt(&args[2]));
        break;
    case 0x1B: appScriptSetInt(result, fightEncountGetStrObj()->getAddMode()); break;
    case 0x1C: appScriptSetInt(result, fightEncountGetStrObj()->getAddPlace()); break;
    case 0x1D: appScriptSetInt(result, fightEncountGetStrObj()->getAddID()); break;
    case 0x1E:
        encount = fightEncountGetStrObj();
        if (encount->getDirtyFlag() == 1) {
            encount->clear();
        }
        encount->setAddMode(appScriptGetInt(&args[1]));
        encount->setAddPlace(appScriptGetInt(&args[2]));
        encount->setAddID(appScriptGetInt(&args[3]));
        break;
    case 0x1F: appScriptSetInt(result, fightEncountGetStrObj()->getSwapMode()); break;
    case 0x20: appScriptSetInt(result, fightEncountGetStrObj()->getSwapDeckNO()); break;
    case 0x21:
        encount = fightEncountGetStrObj();
        if (encount->getDirtyFlag() == 1) {
            encount->clear();
        }
        encount->setSwapMode(appScriptGetInt(&args[1]));
        encount->setSwapDeckNO((u8)appScriptGetInt(&args[2]));
        break;
    case 0x22: appScriptSetInt(result, fightEncountGetStrObj()->getSwapDeckNO()); break;
    case 0x23:
        encount = fightEncountGetStrObj();
        if (encount->getDirtyFlag() == 1) {
            encount->clear();
        }
        encount->setFightMode(appScriptGetInt(&args[1]));
        break;
    case 0x24: appScriptSetInt(result, fightEncountGetStrObj()->getDestroyFlag()); break;
    case 0x25:
        encount = fightEncountGetStrObj();
        if (encount->getDirtyFlag() == 1) {
            encount->clear();
        }
        encount->setDestroyFlag(appScriptGetInt(&args[1]));
        break;
    case 0x26: appScriptSetInt(result, fightEncountGetStrObj()->getTrainerKind()); break;
    case 0x27:
        encount = fightEncountGetStrObj();
        if (encount->getDirtyFlag() == 1) {
            encount->clear();
        }
        encount->setTrainerKind(appScriptGetInt(&args[1]));
        break;
    case 0x28: fightEncountAnnihilationRecovery(); break;
    case 0x29: appScriptSetInt(result, fightEncountGetStrObj()->getRoundNo()); break;
    case 0x2A:
        encount = fightEncountGetStrObj();
        if (encount->getDirtyFlag() == 1) {
            encount->clear();
        }
        encount->setRoundNo(appScriptGetInt(&args[1]));
        break;
    }
    return 0;
}

int AppScript::cmpLight(int cmd, tigaVariant* args, tigaVariant* result) {
    switch (cmd) {
    case 0x10: {
        s32 a = appScriptGetInt(&args[1]);
        scriptLightSetDisp(a, appScriptGetInt(&args[2]));
        break;
    }
    case 0x11: {
        s32 a = appScriptGetInt(&args[1]);
        s32 b = appScriptGetInt(&args[2]);
        s32 c = appScriptGetInt(&args[3]);
        scriptLightSetMotion(a, b, c, appScriptGetInt(&args[4]));
        break;
    }
    case 0x12:
        scriptLightStopMotion(appScriptGetInt(&args[1]));
        break;
    case 0x13: {
        s32 a = appScriptGetInt(&args[1]);
        appScriptSetInt(result, scriptLighgtWaitMotion(a, appScriptGetInt(&args[2])));
        break;
    }
    case 0x14: {
        GSlight* light = lightGetLight(appScriptGetInt(&args[1]));
        GSlightSetType(light, appScriptGetInt(&args[2]));
        break;
    }
    case 0x15: {
        GSlight* light = lightGetLight(appScriptGetInt(&args[1]));
        GSlightSetPosition(light, appScriptGetVec(&args[2]));
        break;
    }
    case 0x16: {
        GSlight* light = lightGetLight(appScriptGetInt(&args[1]));
        AppScriptColor components;
        components.r = appScriptGetInt(&args[2]);
        components.g = appScriptGetInt(&args[3]);
        components.b = appScriptGetInt(&args[4]);
        components.a = appScriptGetInt(&args[5]);
        AppScriptColor color = components;
        GSlightSetColor(light, &color);
        break;
    }
    case 0x17: {
        f32 pos[3];
        GSlightGetPosition(lightGetLight(appScriptGetInt(&args[1])), (GSvec*)pos);
        appScriptCopyVec(&work()->vec, pos);
        work()->ret.value.vector = &work()->vec;
        work()->ret.type = 4;
        break;
    }
    }
    return 0;
}

static void _appScriptModelSetVisibility(_GSmodel* model, void* flag) {
    GSmodelSetVisibility(model, flag != 0);
}

int AppScript::cmpModel(int cmd, tigaVariant* args, tigaVariant* result) {
    switch (cmd) {
    case 0x10:
        appScriptSetInt(result, scriptModelOpen(appScriptGetInt(&args[1])));
        break;
    case 0x11:
        scriptModelClose(appScriptGetInt(&args[1]));
        break;
    case 0x12: {
        s32 a = appScriptGetInt(&args[1]);
        scriptModelSetDisp(a, appScriptGetInt(&args[2]));
        break;
    }
    case 0x13: {
        s32 a = appScriptGetInt(&args[1]);
        s32 b = appScriptGetInt(&args[2]);
        s32 c = appScriptGetInt(&args[3]);
        scriptModelSetMotion(a, b, c, appScriptGetInt(&args[4]));
        break;
    }
    case 0x14:
        scriptModelStopMotion(appScriptGetInt(&args[1]));
        break;
    case 0x15: {
        s32 a = appScriptGetInt(&args[1]);
        appScriptSetInt(result, scriptModelWaitMotion(a, appScriptGetInt(&args[2])));
        break;
    }
    case 0x16: {
        s32 a = appScriptGetInt(&args[1]);
        s32 b = appScriptGetInt(&args[2]);
        appScriptSetInt(result, scriptModelAttach(a, b, appScriptGetInt(&args[3])));
        break;
    }
    case 0x17:
        appScriptSetInt(result, scriptModelDetach(appScriptGetInt(&args[1])));
        break;
    case 0x18: {
        s32 a = appScriptGetInt(&args[1]);
        s32 b = appScriptGetInt(&args[2]);
        scriptModelSetParticle(a, b, appScriptGetInt(&args[3]));
        break;
    }
    case 0x19: {
        s32 a = appScriptGetInt(&args[1]);
        scriptModelDeleteParticle(a, appScriptGetInt(&args[2]) != 0);
        break;
    }
    case 0x1A: {
        void* model;
        void* part;
        f32 pos[3];
        s32 a = appScriptGetInt(&args[1]);
        model = GSresGetResource(floorGetCurrentGroupID(), a);
        if (model == 0) {
            return 0;
        }
        part = GSmodelGetPart(model, appScriptGetInt(&args[2]));
        GSpartGetTransform(part, pos, 0, 0);
        GSpartFree(part);
        appScriptCopyVec(&work()->vec, pos);
        work()->ret.value.vector = &work()->vec;
        work()->ret.type = 4;
        break;
    }
    case 0x1B: {
        void* model;
        s32 a = appScriptGetInt(&args[1]);
        model = GSresGetResource(floorGetCurrentGroupID(), a);
        if (model == 0) {
            return 0;
        }
        GSmodelAddPosition(model, appScriptGetVec(&args[2]));
        break;
    }
    case 0x1C:
        GSmodelIterateList(_appScriptModelSetVisibility, appScriptGetInt(&args[1]));
        break;
    case 0x1D: {
        s32 a = appScriptGetInt(&args[1]);
        s32 b = appScriptGetInt(&args[2]);
        s32 c = appScriptGetInt(&args[3]);
        f32 rate = appScriptGetFloat(&args[4]);
        scriptModelSetMotionRate(a, b, c, rate, appScriptGetInt(&args[5]));
        break;
    }
    case 0x1E: {
        void* model;
        s32 a = appScriptGetInt(&args[1]);
        model = GSresGetResource(floorGetCurrentGroupID(), a);
        GSmodelSetBoundCheck(model, appScriptGetInt(&args[2]) != 0);
        break;
    }
    case 0x1F: {
        s32 a = appScriptGetInt(&args[1]);
        s32 b = appScriptGetInt(&args[2]);
        appScriptSetInt(result, scriptModelSetEndedMotion(a, b, appScriptGetInt(&args[3]) != 0));
        break;
    }
    case 0x20: {
        s32 a = appScriptGetInt(&args[1]);
        s32 b = appScriptGetInt(&args[2]);
        scriptModelPartPaticle(a, b, appScriptGetInt(&args[3]));
        break;
    }
    case 0x21: {
        s32 a = appScriptGetInt(&args[1]);
        scriptModelSetFractionalFramesFlag(a, appScriptGetInt(&args[2]) != 0);
        break;
    }
    case 0x22: {
        s32 a = appScriptGetInt(&args[1]);
        GSmodelRecalculateBound(GSresGetResource(floorGetCurrentGroupID(), a));
        break;
    }
    case 0x23: {
        s32 a = appScriptGetInt(&args[1]);
        GSmodelUseRootJointAnimation(GSresGetResource(floorGetCurrentGroupID(), a), 1);
        break;
    }
    }
    return 0;
}

int AppScript::cmpCol(int cmd, tigaVariant* args, tigaVariant*) {
    switch (cmd) {
    case 0x10: {
        s32 col = appScriptGetInt(&args[1]);
        scriptSetCol(col, appScriptGetInt(&args[2]) != 0);
        break;
    }
    case 0x11:
        scriptGetEventColID();
        break;
    case 0x12:
        scriptSetEventCol(appScriptGetInt(&args[1]) != 0);
        break;
    }
    return 0;
}

int AppScript::cmpSound(int cmd, tigaVariant* args, tigaVariant* result) {
    switch (cmd) {
    case 0x10: {
        appScriptSetInt(result, soundOpenPlay(appScriptGetInt(&args[1]), appScriptGetInt(&args[2]), appScriptGetInt(&args[3])));
        break;
    }
    case 0x11: {
        appScriptSetInt(result, soundOpenPlayEnv(appScriptGetInt(&args[1]), appScriptGetInt(&args[2]), appScriptGetInt(&args[3])));
        break;
    }
    case 0x12: {
        appScriptSetInt(result, soundStop(appScriptGetInt(&args[1]), appScriptGetInt(&args[2])));
        break;
    }
    case 0x13:
        appScriptSetInt(result, soundStopEnv(appScriptGetInt(&args[1])));
        break;
    case 0x14: {
        appScriptSetInt(result,
            soundCreateEmitter(appScriptGetInt(&args[1]), appScriptGetFloat(&args[2]), appScriptGetFloat(&args[3]), appScriptGetFloat(&args[4])));
        break;
    }
    case 0x15:
        appScriptSetInt(result, soundCreateListener());
        break;
    case 0x16: {
        appScriptSetInt(result, soundSetVolume(appScriptGetInt(&args[1]), appScriptGetInt(&args[2])));
        break;
    }
    case 0x17: {
        appScriptSetInt(result, scriptSoundOpenPlayME(appScriptGetInt(&args[1]), appScriptGetInt(&args[2]), appScriptGetInt(&args[3])));
        break;
    }
    case 0x18: {
        appScriptSetInt(result, soundSetVolumeID(appScriptGetInt(&args[1]), appScriptGetInt(&args[2]), appScriptGetInt(&args[3])));
        break;
    }
    case 0x19: {
        appScriptSetInt(result,
            soundOpenPlayFadeOutIn(appScriptGetInt(&args[1]), appScriptGetInt(&args[2]), appScriptGetInt(&args[3]), appScriptGetInt(&args[4])));
        break;
    }
    case 0x1A: {
        appScriptSetInt(result,
            soundOpenPlayEnvFadeOutIn(appScriptGetInt(&args[1]), appScriptGetInt(&args[2]), appScriptGetInt(&args[3]), appScriptGetInt(&args[4])));
        break;
    }
    case 0x1B:
        appScriptSetInt(result, soundGetBGMID());
        break;
    case 0x1C:
        peopleTalkMessageBgmMask(appScriptGetInt(&args[1]) != 0);
        break;
    case 0x1D: {
        peopleTalkMessageBgmSetFadeSpeed(appScriptGetFloat(&args[1]), appScriptGetFloat(&args[2]));
        break;
    }
    case 0x1E:
        peopleTalkMessageBgmSetVolumeRate(appScriptGetFloat(&args[1]));
        break;
    case 0x1F:
        soundPlayWait(appScriptGetInt(&args[1]));
        break;
    case 0x20: {
        appScriptSetInt(result, soundPlayME(appScriptGetInt(&args[1]), appScriptGetInt(&args[2]), appScriptGetInt(&args[3])));
        break;
    }
    case 0x21: {
        GSthread* thread = floorCreateThread(0x80, 0, 1, (s32 (*)(GSthread*))appScriptPlayME_Thread);
        GSthreadSetArgs(thread, 4,
            appScriptGetInt(&args[1]), appScriptGetInt(&args[2]), appScriptGetInt(&args[3]), appScriptGetInt(&args[4]));
        break;
    }
    }
    return 0;
}

s32 motorFun(u8 a, u8 b, u32 c, u8 d, bool e) {
    u32 n = c;
    if (!e) {
        return 0;
    }
    while (n != 0) {
        GSinputMotorStart(1, a, b, c, d);
        GSthreadSwitch();
        n--;
    }
    return 0;
}

int AppScript::cmpPad(int cmd, tigaVariant* args, tigaVariant* result) {
    switch (cmd) {
    case 0x10:
        appScriptSetInt(result, scriptIsButtonPush());
        break;
    case 0x11:
        appScriptSetInt(result, scriptIsMoveButtonPush());
        break;
    case 0x12:
        appScriptSetInt(result, scriptIsTrigerPush());
        break;
    case 0x13:
        if (gamedatasaveGetStatus(0, 9) == 0) {
            GSthread* thread = floorCreateThread(0x80, 0, 1, (s32 (*)(GSthread*))motorFun);
            s32 a = appScriptGetInt(&args[1]);
            s32 b = appScriptGetInt(&args[2]);
            s32 c = appScriptGetInt(&args[3]);
            GSthreadSetArgs(thread, 5, a, b, c, appScriptGetInt(&args[4]), 1);
        }
        break;
    case 0x14:
        appScriptSetInt(result, GSinputButtonsPressed(1));
        break;
    }
    return 0;
}

int AppScript::cmpMail(int cmd, tigaVariant* args, tigaVariant* result) {
    switch (cmd) {
    case 0x10:
        mailMainSendByScrpt(appScriptGetInt(&args[1]));
        break;
    case 0x11:
        appScriptSetInt(result, scriptSetMemoFlag());
        break;
    case 0x12:
        menuScriptReciveMail();
        break;
    case 0x13:
        menuScriptReadMail(appScriptGetInt(&args[1]));
        break;
    case 0x14:
        menuScriptReciveMail();
        mailMainSendByScrpt(appScriptGetInt(&args[1]));
        menuScriptReadMail(appScriptGetInt(&args[1]));
        break;
    }
    return 0;
}

int AppScript::cmpDirection(int cmd, tigaVariant* args, tigaVariant* result) {
    switch (cmd) {
    case 0x10:
        evolution();
        break;
    case 0x11: {
        s32 a = appScriptGetInt(&args[1]);
        s32 b = appScriptGetInt(&args[2]);
        preReliveSetParameter(a, b, appScriptGetInt(&args[3]) != 0);
        break;
    }
    case 0x12:
        reliveMain();
        break;
    case 0x13:
        preReliveDisplayHokoraParticle();
        break;
    case 0x14: {
        s32 a = appScriptGetInt(&args[1]);
        appScriptSetInt(result, menuUseItemScriptCologn(a, appScriptGetInt(&args[2])));
        break;
    }
    case 0x15:
        appScriptSetInt(result, underTakerGetMiraboPlace());
        break;
    case 0x16:
        underTakerMiraboDisAppear();
        break;
    }
    return 0;
}

int AppScript::cmpTv(int cmd, tigaVariant* args, tigaVariant* result) {
    switch (cmd) {
    case 0x10:
        appScriptSetInt(result, controlTV(appScriptGetInt(&args[1])));
        break;
    case 0x11:
        appScriptSetInt(result, controlTVScreen());
        break;
    }
    return 0;
}

int AppScript::cmpSodateya(int cmd, tigaVariant* args, tigaVariant* result) {
    switch (cmd) {
    case 0x11:
        appScriptSetInt(result, sodateyaGetPokemonLevelUpValue());
        break;
    case 0x12:
        appScriptSetInt(result, sodateyaGetPokemonDPValue());
        break;
    case 0x13:
        sodateyaRaise(appScriptGetInt(&args[1]));
        break;
    case 0x14:
        sodateyaReclaim(appScriptGetInt(&args[1]));
        break;
    case 0x15:
        break;
    case 0x16:
        appScriptSetInt(result, sodateyaCalcPrice(appScriptGetInt(&args[1])));
        break;
    case 0x17:
        appScriptSetInt(result, sodateyaeChekcRais());
        break;
    case 0x18:
        appScriptSetVar(result, 0x25, sodateyaGetPokemonPtr(0));
        break;
    }
    return 0;
}

int AppScript::cmpWaza(int cmd, tigaVariant* args, tigaVariant* result) {
    switch (cmd) {
    case 0x10: {
        tigaWaza* w = allocWazaPtr();
        if (w != 0) {
            w->sequence = Sequence_CreateNull();
            appScriptSetVar(result, 0x3A, w);
            field934 = field934 + 1;
        }
        break;
    }
    case 0x11: {
        tigaWaza* w = appScriptGetWaza(&args[0]);
        if (w != 0) {
            if (w->wazaSequence == 0) {
                s32 a = appScriptGetInt(&args[1]);
                s32 b = appScriptGetInt(&args[2]);
                s32 c = appScriptGetInt(&args[3]);
                w->wazaSequence = Sequence_LoadWaza(w->sequence, a, b, c);
            }
            WazaSequence_Start(w->wazaSequence, 0);
            if (appScriptGetInt(&args[4]) == 1) {
                while (WazaSequence_IsActive(w->wazaSequence)) {
                    GSthreadSwitch();
                }
            }
        }
        break;
    }
    case 0x12: {
        tigaWaza* w = appScriptGetWaza(&args[0]);
        if (w != 0) {
            Sequence_SetPosition(w->sequence, appScriptGetVec(&args[1]));
        }
        break;
    }
    case 0x13: {
        tigaWaza* w = appScriptGetWaza(&args[0]);
        if (w != 0) {
            GSvec* v = appScriptGetVec(&args[1]);
            v->param1 = 0.017453292f * v->param1;
            v->param2 = 0.017453292f * v->param2;
            v->param3 = 0.017453292f * v->param3;
            Sequence_SetRotation(w->sequence, v);
        }
        break;
    }
    case 0x14: {
        tigaWaza* w = appScriptGetWaza(&args[0]);
        if (w != 0) {
            Sequence_SetScale(w->sequence, appScriptGetVec(&args[1]));
        }
        break;
    }
    case 0x15: {
        tigaWaza* w = appScriptGetWaza(&args[0]);
        if (w != 0) {
            while (WazaSequence_IsActive(w->wazaSequence)) {
                GSthreadSwitch();
            }
        }
        break;
    }
    case 0x16: {
        tigaWaza* w = appScriptGetWaza(&args[0]);
        if (w != 0) {
            if (w->wazaSequence != 0) {
                WazaSequence_Free(w->wazaSequence);
            }
            if (w->sequence != 0) {
                Sequence_Free(w->sequence);
            }
            freeWazaPtr(w);
        }
        field934 = field934 - 1;
        break;
    }
    }
    return 0;
}

int AppScript::cmpDarkPokemon(int cmd, tigaVariant* args, tigaVariant* result) {
    Hero* hero = (Hero*)savedataGetStatus(0, 2);
    DarkPokemon* dark = darkPokemonGetDarkPokemon((u16)appScriptGetInt(&args[1]));
    if (dark == 0) {
        appScriptSetInt(result, 0);
        return 1;
    }
    switch (cmd) {
    case 0x10:
        if (dark->getStatus() == darkStatus4) {
            appScriptSetInt(result, 1);
        } else {
            appScriptSetInt(result, 0);
        }
        break;
    case 0x11:
        if (dark->getStatus() >= darkStatus3) {
            appScriptSetInt(result, 1);
        } else {
            appScriptSetInt(result, 0);
        }
        break;
    case 0x12:
        dark->setStatus((darkPokemonStatus)appScriptGetInt(&args[2]));
        break;
    case 0x13:
        appScriptSetInt(result, dark->getPokemonID());
        break;
    case 0x14:
        appScriptSetInt(result, dark->getStatus());
        break;
    case 0x15: {
        u8 count = hero->getMeetDarkPokemonCount();
        hero->setMeetDarkPokemonCount(count + 1);
        dark->setSnatchIndex(count);
        dark->addStatus(darkStatus1);
        dark->setCatchFloorId(0xB5);
        dark->setUpdate(true);
        break;
    }
    case 0x16: {
        s32 where = appScriptGetInt(&args[2]);
        dark->setPlace((darkPokemonWhere)where, appScriptGetInt(&args[3]));
        break;
    }
    }
    return 0;
}

int AppScript::cmpEsaba(int cmd, tigaVariant* args, tigaVariant* result) {
    switch (cmd) {
    case 0x10:
        GSthreadSwitch();
        appScriptSetInt(result, esabaSet(appScriptGetInt(&args[1])));
        if (appScriptGetInt(result) != 0) {
            soundOpenPlay(0x576, 0, 0xFF);
        }
        break;
    case 0x11:
        appScriptSetInt(result, esabaGetPokemonID(appScriptGetInt(&args[1])));
        break;
    case 0x12: {
        s32 a = appScriptGetInt(&args[1]);
        esabaSetEsaNum(a, appScriptGetInt(&args[2]));
        break;
    }
    case 0x13:
        appScriptSetInt(result, esabaGetEsaNum(appScriptGetInt(&args[1])));
        break;
    case 0x14:
        appScriptSetInt(result, esabaGetPokemonIsRare(appScriptGetInt(&args[1])));
        break;
    }
    return 0;
}
extern "C" {
void appScriptCommonCall(int id) {
    floorGetCommonScript()->runParamsWait(id, 0, 0, 0);
}

void appScriptPlayME_Thread(u8 open, u32 me, u32 time, u8 flag) {
    if (open != 0) {
        soundOpenPlayME(me, time, flag);
    } else {
        soundPlayME(me, time, flag);
    }
}
}
