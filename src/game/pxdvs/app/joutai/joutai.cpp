#include <global.h>
#include <game/pxdvs/app/joutai/joutai.hpp>

extern "C" {
u8 joutaiDataBiosGetWriteMode(u16);
u8 joutaiDataBiosGetKaisuuDataId(u16);
s32 kaisuuGetKaisuu(u32);
u16 joutaiDataBiosGetSameJoutai(u16);
u8 joutaiDataBiosGetUseBanme(u16);
s32 joutaiDataBiosGetStatusKind(u16);
s32 joutaiDataBiosGetStatus(u16);
FightJoutai *statusGetStatus(s32, void*, s32, s32, s32);
s32 joutaiBiosGetNowKaisuu(FightJoutai*);
s32 joutaiBiosGetKaisuu(FightJoutai*);
void init__7_JOUTAIFv(FightJoutai*);
u8 isValid__7_JOUTAIFv(FightJoutai*);
u8 joutaiIsJoutaiDataId(void*, u16);
static FightJoutai *_joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(void*, u16);
static void _joutaiInit__FP7_JOUTAI(FightJoutai*);

void writeJoutaiDataId__7_JOUTAIFUsUs(FightJoutai *record, u16 condition, u16 userFightTargetId) {
    u8 mode;
    u8 count;
    u8 previous;

    if (condition != 0) {
        mode = joutaiDataBiosGetWriteMode(condition);
        if (mode == 4) {
            previous = joutaiBiosGetCount(record);
        } else {
            previous = 0;
        }
        init__7_JOUTAIFv(record);
        record->dataId = condition;
        record->userFightTargetId = userFightTargetId;
        record->kaisuu = kaisuuGetKaisuu(joutaiDataBiosGetKaisuuDataId(condition));
        if (mode == 4) {
            count = previous;
            ++count;
            u8 maximum = joutaiDataBiosGetMaxCount(condition);
            if (maximum < count) {
                count = maximum;
            }
            record->count = count;
        }
    }
}

s32 checkWriteJoutaiDataId__7_JOUTAIFUs(FightJoutai *arg0, u16 arg1) {
    u16 temp_r31;
    u8 temp_r3;

    if (arg1 == 0) {
        return 1;
    }
    temp_r31 = arg0->dataId;
    temp_r3 = joutaiDataBiosGetWriteMode(arg1);
    switch ((s32) temp_r3) {                        /* irregular */
    case 0:
        return 2;
    case 1:
        return 2;
    case 2: {
        u32 valid=isValid__7_JOUTAIFv(arg0);return (valid==0)+1; }
    case 3:
        if (isValid__7_JOUTAIFv(arg0) == 0) {
            return 2;
        }
        if ((temp_r31 != arg1) && (arg1 != joutaiDataBiosGetSameJoutai(temp_r31))) {
            return 2;
        }
        return 1;
    case 4:
        if (isValid__7_JOUTAIFv(arg0) == 0) {
            return 2;
        }
        if ((temp_r31 == arg1) || (arg1 == joutaiDataBiosGetSameJoutai(temp_r31))) {
            return 2;
        }
        return 1;
    default:
        return 0;
    }
}

u8 isValid__7_JOUTAIFv(FightJoutai *arg0) {
    return joutaiBiosGetJoutaiDataId(arg0) != 0;
}

void init__7_JOUTAIFv(FightJoutai *arg0) {
    arg0->dataId = 0;
    arg0->userFightTargetId = 0;
    arg0->kaisuu = 0;
    arg0->nowKaisuu = 0;
    arg0->count = 0;
    arg0->buff = 0;
    arg0->idBuff = 0;
}

void joutaiCopy(void *destination, void *source, u16 condition) {
    FightJoutai *to;
    FightJoutai *from;

    if (condition != 0) {
        to = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(destination, condition);
        if ((to != NULL) && (joutaiIsJoutaiDataId(source, condition) != 0)) {
            from = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(source, condition);
            if (from != NULL) {
                to->dataId = from->dataId;
                to->userFightTargetId = from->userFightTargetId;
                to->kaisuu = from->kaisuu;
                to->nowKaisuu = from->nowKaisuu;
                to->count = from->count;
                to->reserved07 = from->reserved07;
                to->buff = from->buff;
                to->idBuff = from->idBuff;
            }
        }
    }
}

void joutaiSetBuff(void *arg0, u16 arg1, u32 arg2) {
    FightJoutai *target;
    if ((arg1 != 0) && (joutaiIsJoutaiDataId(arg0, arg1) != 0) && ((target = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(arg0, arg1)) != NULL)) {
        joutaiBiosSetBuff(target, arg2);
    }
}

u32 joutaiGetBuff(void *arg0, u16 arg1) {
    if (arg1 == 0) {
        return 0;
    }
    if (joutaiIsJoutaiDataId(arg0, arg1) == 0) {
        return 0;
    }
    FightJoutai *target = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(arg0, arg1);
    if (target == NULL) {
        return 0;
    }
    return joutaiBiosGetBuff(target);
}

void joutaiSetIdBuff(void *arg0, u16 arg1, u16 arg2) {
    FightJoutai *target;
    if ((arg1 != 0) && (joutaiIsJoutaiDataId(arg0, arg1) != 0) && ((target = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(arg0, arg1)) != NULL)) {
        joutaiBiosSetIdBuff(target, arg2);
    }
}

u16 joutaiGetIdBuff(void *arg0, u16 arg1) {
    if (arg1 == 0) {
        return 0;
    }
    if (joutaiIsJoutaiDataId(arg0, arg1) == 0) {
        return 0;
    }
    FightJoutai *target = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(arg0, arg1);
    if (target == NULL) {
        return 0;
    }
    return joutaiBiosGetIdBuff(target);
}

u16 joutaiGetUserFightTargetId(void *target, u16 condition) {
    if (condition == 0) {
        return 0;
    }
    if (joutaiIsJoutaiDataId(target, condition) == 0) {
        return 0;
    }
    FightJoutai *record = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(target, condition);
    if (record == NULL) {
        return 0;
    }
    return joutaiBiosGetUserFightTargetId(record);
}

void joutaiSetKaisuuJoutaiDataId(void *arg0, u16 arg1, u8 arg2) {
    FightJoutai *temp_r3;

    if ((arg1 != 0) && (joutaiIsJoutaiDataId(arg0, arg1) != 0)) {
        temp_r3 = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(arg0, arg1);
        if (temp_r3 != NULL) {
            temp_r3->kaisuu = arg2;
        }
    }
}

void joutaiSetNowKaisuuJoutaiDataId(void *arg0, u16 arg1, u8 arg2) {
    FightJoutai *target;
    if ((arg1 != 0) && (joutaiIsJoutaiDataId(arg0, arg1) != 0) && ((target = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(arg0, arg1)) != NULL)) {
        joutaiBiosSetNowKaisuu(target, arg2);
    }
}

s32 joutaiGetNowKaisuuJoutaiDataId(void *arg0, u16 arg1) {
    if (arg1 == 0) {
        return -1;
    }
    if (joutaiIsJoutaiDataId(arg0, arg1) == 0) {
        return -1;
    }
    FightJoutai *target = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(arg0, arg1);
    if (target == NULL) {
        return -1;
    }
    return joutaiBiosGetNowKaisuu(target);
}

s32 joutaiGetKaisuuJoutaiDataId(void *arg0, u16 arg1) {
    if (arg1 == 0) {
        return -1;
    }
    if (joutaiIsJoutaiDataId(arg0, arg1) == 0) {
        return -1;
    }
    FightJoutai *target = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(arg0, arg1);
    if (target == NULL) {
        return -1;
    }
    return joutaiBiosGetKaisuu(target);
}

void joutaiSetCountAsJoutaiDataId(void *arg0, u16 arg1, u8 arg2) {
    FightJoutai *temp_r3;

    if ((arg1 != 0) && (joutaiIsJoutaiDataId(arg0, arg1) != 0)) {
        temp_r3 = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(arg0, arg1);
        if (temp_r3 != NULL) {
            temp_r3->count = arg2;
        }
    }
}

s32 joutaiGetCountAsJoutaiDataId(void *arg0, u16 arg1) {
    if (arg1 == 0) {
        return -1U;
    }
    if (joutaiIsJoutaiDataId(arg0, arg1) == 0) {
        return -1U;
    }
    FightJoutai *target = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(arg0, arg1);
    if (target == NULL) {
        return -1U;
    }
    return joutaiBiosGetCount(target);
}

void joutaiWriteJoutaiDataId(void *arg0, u16 arg1, u16 arg2) {
    FightJoutai *target;
    if ((arg1 != 0) && ((target = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(arg0, arg1)) != NULL)) {
        writeJoutaiDataId__7_JOUTAIFUsUs(target, arg1, arg2);
    }
}

s32 joutaiCheckWriteJoutaiDataId(void *arg0, u16 arg1) {
    if (arg1 == 0) {
        return 1;
    }
    FightJoutai *target = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(arg0, arg1);
    if (target == NULL) {
        return 0;
    }
    return checkWriteJoutaiDataId__7_JOUTAIFUs(target, arg1);
}

u8 joutaiIsJoutaiDataId(void *arg0, u16 arg1) {
    FightJoutai *temp_r3;

    if (arg1 == 0) {
        return 0U;
    }
    temp_r3 = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(arg0, arg1);
    if (temp_r3 == NULL) {
        return 0U;
    }
    if ((isValid__7_JOUTAIFv(temp_r3) == 1) && (arg1 == joutaiBiosGetJoutaiDataId(temp_r3))) {
        return 1U;
    }
    return 0U;
}

void joutaiInitJoutaiDataId(void *arg0, u16 arg1) {
    FightJoutai *target;
    if ((arg1 != 0) && (joutaiIsJoutaiDataId(arg0, arg1) != 0) && ((target = _joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(arg0, arg1)) != NULL)) {
        _joutaiInit__FP7_JOUTAI(target);
    }
}

void joutaiInitAry(FightJoutai *arg0, u16 arg1) {
 if(arg0 != 0) { for(u16 i=0; i<arg1; i++) _joutaiInit__FP7_JOUTAI(arg0+i); }
}

void _joutaiInit__FP7_JOUTAI(FightJoutai *arg0) {
    if (arg0 != 0) {
        init__7_JOUTAIFv(arg0);
    }
}

FightJoutai *_joutaiGetTargetJoutaiPtrAsJoutaiDataId__FPvUs(void *arg0, u16 arg1) {
    u16 temp_r31;
    s32 temp_r30;
    FightJoutai *temp_r3;
    s32 status;

    temp_r31 = joutaiDataBiosGetUseBanme(arg1);
    temp_r30 = joutaiDataBiosGetStatusKind(arg1);
    status = joutaiDataBiosGetStatus(arg1);
    temp_r3 = statusGetStatus(temp_r30, arg0, 0, status, 0);
    if (temp_r3 == 0U) {
        return 0;
    }
    return temp_r3 + (u16)temp_r31;
}
}
