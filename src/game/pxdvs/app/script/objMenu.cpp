#include <game/pxdvs/app/script/objMenuPrivate.hpp>

#define INT_ARG(index) appScriptGetInt(&args[index])
#define SET_RESULT(value) appScriptSetInt(result, (value))

static inline char* menuScriptString(GSscript::tigaVariant* value, char* buffer) {
    if (value->type == 8) {
        return value->value.string;
    }
    return value->getCnvString(buffer);
}

int AppScript::cmpMenu(int method, GSscript::tigaVariant* args, GSscript::tigaVariant* result) {
    s32 selections[128];

    switch (method) {
    case 0x10:
        SET_RESULT(winMsgOpenField(INT_ARG(1), (bool)INT_ARG(2), (bool)INT_ARG(3)));
        break;
    case 0x11:
        SET_RESULT(winMsgOpenFieldWithSE(INT_ARG(1), (bool)INT_ARG(2), (bool)INT_ARG(3), INT_ARG(4)));
        break;
    case 0x12:
        winMsgCloseField((bool)INT_ARG(1));
        break;
    case 0x13:
        SET_RESULT(winMsgOpenFight(INT_ARG(1), (bool)INT_ARG(2), (bool)INT_ARG(3)));
        break;
    case 0x14:
        winMsgCloseFight((bool)INT_ARG(1));
        break;
    case 0x15:
        SET_RESULT(menuSubOpenYesNoField());
        break;
    case 0x16:
        SET_RESULT(menuSubOpenYesNo(INT_ARG(1), INT_ARG(2), INT_ARG(3), INT_ARG(4)));
        break;
    case 0x17:
        SET_RESULT(menuSubOpenColosseumEnter(INT_ARG(1)));
        break;
    case 0x18:
        SET_RESULT(menuOpen(INT_ARG(1), (bool)INT_ARG(2)));
        break;
    case 0x19:
        menuClose(INT_ARG(1));
        break;
    case 0x1A:
        SET_RESULT(menuGetCursor(INT_ARG(1)));
        break;
    case 0x1B:
        SET_RESULT(menuSetCursor(INT_ARG(1), INT_ARG(2)));
        break;
    case 0x1C:
        if (INT_ARG(1) == 0x4D) {
            msgctrlSetValue(0x4D, (u32)GSmsgGetGSchar(INT_ARG(2)));
        } else if (args[2].type == 37) {
            msgctrlSetValue(INT_ARG(1), (u32)appScriptGetPokemon(&args[2]));
        } else if (args[2].type == 1) {
            msgctrlSetValue(INT_ARG(1), INT_ARG(2));
        } else if (args[2].type == 8) {
            msgctrlSetValue(INT_ARG(1), (u32)menuScriptString(&args[2], (char*)field954));
        } else if (args[2].type == 2) {
            msgctrlSetValue(INT_ARG(1), (u32)appScriptGetFloat(&args[2]));
        }
        break;
    case 0x1D:
        if (INT_ARG(2) >= 128) {
            SET_RESULT(0);
            return 1;
        }
        for (s32 i = 0; INT_ARG(2) > i; ++i) {
            selections[i] = appScriptGetInt(menuScriptArray(&args[1])->get(i));
        }
        SET_RESULT(menuSubOpenSelect2(0, selections, INT_ARG(2), INT_ARG(3), INT_ARG(4),
                                      INT_ARG(5), INT_ARG(2), 1));
        break;
    case 0x20:
        SET_RESULT(menuPokemonOpen(6, 0, 0));
        break;
    case 0x21:
        SET_RESULT(menuPokemonOpen(6, 0, 0));
        break;
    case 0x22:
        SET_RESULT(menuPokemonStatus());
        break;
    case 0x23:
        SET_RESULT(menuPokemonStatusOpenWazaList(INT_ARG(1)));
        break;
    case 0x24:
        SET_RESULT(menuNameEntryOpen(INT_ARG(1), INT_ARG(2)));
        break;
    case 0x25:
        menuNameEntry();
        break;
    case 0x27:
        peopleBlock();
        menuShopOpen(INT_ARG(1));
        peopleUnblock();
        break;
    case 0x29:
        menuPda();
        break;
    case 0x2A:
        currentThread->setSaveFlag(false);
        menuPokemonChange();
        break;
    case 0x32:
        scriptOpenItemMenu();
        break;
    case 0x38: {
        s32 number;
        if (menuSubOpenNumberInputDigit(INT_ARG(1), &number) == 1) {
            SET_RESULT(number);
        } else {
            SET_RESULT(-1);
        }
        break;
    }
    case 0x39:
        SET_RESULT(menuScriptTutorial());
        break;
    case 0x3A:
        SET_RESULT(menuScriptEevee());
        break;
    case 0x3B:
        if (INT_ARG(3) >= 128) {
            SET_RESULT(0);
            return 1;
        }
        for (s32 i = 0; INT_ARG(3) > i; ++i) {
            selections[i] = appScriptGetInt(menuScriptArray(&args[2])->get(i));
        }
        SET_RESULT(menuSubOpenSelect2(INT_ARG(1), selections, INT_ARG(3), INT_ARG(4), INT_ARG(5),
                                      INT_ARG(6), INT_ARG(7), (bool)INT_ARG(8)));
        break;
    case 0x3C:
        GSthreadSwitch();
        menuScriptOpenWorldMap(INT_ARG(1));
        break;
    case 0x3D:
        menuIntUnderTakerMenuOpen();
        break;
    case 0x3E:
        menuIntUnderTakerMenuClose();
        break;
    case 0x3F:
        menuScriptUsohachi();
        break;
    case 0x40:
        SET_RESULT(menuScriptWazaMeijin(INT_ARG(1)));
        break;
    case 0x41: {
        s8 learned;
        GSthreadSwitch();
        SET_RESULT(menuScriptWazaBasan(&learned));
        break;
    }
    case 0x42:
        GSthreadSwitch();
        menuScriptSetWazaOboetaFlag(INT_ARG(1));
        break;
    case 0x43:
        menuScriptMoneyOpen(INT_ARG(1), INT_ARG(2));
        break;
    case 0x44:
        menuScriptMoneyClose();
        break;
    case 0x45:
        SET_RESULT(menuScriptWazaBasanCheck());
        break;
    case 0x46:
        menuScriptCouponOpen((s8)INT_ARG(1), (s8)INT_ARG(2));
        break;
    case 0x47:
        menuScriptCouponClose();
        break;
    case 0x48:
        menuOrreColosseum(INT_ARG(1));
        break;
    case 0x49:
        menuScriptUsohachi2();
        break;
    case 0x4A:
        SET_RESULT(menuOrreColosseumGetResult());
        break;
    case 0x4B:
        menuScriptPdaAddFunc(INT_ARG(1));
        break;
    case 0x4C:
        menuPocket2AddItemScript(INT_ARG(1), INT_ARG(2));
        break;
    case 0x4D:
        SET_RESULT(mewWazaSequence());
        break;
    case 0x4E:
        SET_RESULT(mewWazaGet(INT_ARG(1)));
        break;
    case 0x4F:
        SET_RESULT(menuPokemonOpen(8, scriptPokemonTeachWazaIndex(INT_ARG(1)), 0));
        break;
    }
    return 0;
}

#undef INT_ARG
#undef SET_RESULT
