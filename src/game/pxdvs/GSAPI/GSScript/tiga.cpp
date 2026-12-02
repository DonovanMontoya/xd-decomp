#pragma defer_codegen on

extern "C" {
#include <libc/stdio.h>
}
#include <game/pxdvs/GSAPI/GSScript/tiga.hpp>
#include <libc/string.h>

extern "C" {
int sprintf(char*,const char*,...);
int printf(const char*,...);
double sin(double);
double cos(double);
double tan(double);
double atan2(double,double);
double acos(double);
extern f32 __float_nan[];
int atoi(const char*);
double atof(const char*);
void* floorCreateThreadLocal(int, int, int, void (*)(GSscript::Tiga*, long));
void GSthreadSetName(void*, const char*);
void* GSgfxLayerFindByName_C(const char*);
void GSprint(void*,int,int,u32,const char*,...);
void GSthreadSetArgs(void*, int, ...);
}

#pragma auto_inline off

namespace GSscript {

// Makes a script the current one for the duration of a scope.
struct TigaCurrentScope {
    Tiga* previous;
    TigaCurrentScope(Tiga* tiga) {
        previous = Tiga::m_cpCurrentObject;
        Tiga::m_cpCurrentObject = tiga;
    }
    ~TigaCurrentScope() { Tiga::m_cpCurrentObject = previous; }
};

struct TigaFunctionEntry {
    union Address {
        u32 index;
        TPCCode* pointer;
    } code;
    union Name {
        u32 offset;
        const char* string;
    } name;
};

struct TigaChunkHeader {
    u8 reserved0[0x10];
    u32 count;
    u32 reserved14;
    u32 flags;
    u32 reserved1C;
};
struct TigaArrayTable {
    u32 count;
    u8 reserved04[12];
    tigaArrayFixed* entries[1];
};

static inline void assignThreadArgument(tigaVariant* dst, const tigaVariant* src) { dst->type=src->type; dst->flags=src->flags; dst->value=src->value; }

static inline void releaseExpression(tigaVariant* value) {
    if(value->type==1 || value->type==2)value->type=0;
    else{Tiga::m_cpCurrentObject->cellMemory->freeVariant(value);value->type=0;}
}

static inline s32 expressionInteger(tigaVariant* value) {
    if(value->type==1)return value->value.integer;
    if(value->type==2)return (s32)value->value.single;
    return value->getCnvInteger();
}

static inline f32 expressionSingle(tigaVariant* value) {
    if(value->type==1)return (f32)value->value.integer;
    if(value->type==2)return value->value.single;
    return value->getCnvSingle();
}
static inline char* expressionString(tigaVariant* value,char* buffer) {
    if(value->type==3)return value->value.string;
    return value->getCnvString(buffer);
}
static inline f32 expressionSquareRoot(f32 value) {
    if(value>0.0f){
        double guess=__frsqrte(value);
        guess=0.5*guess*(3.0-guess*guess*value);
        guess=0.5*guess*(3.0-guess*guess*value);
        guess=0.5*guess*(3.0-guess*guess*value);
        return (f32)(value*guess);
    }
    if(value<0.0)return __float_nan[0];
    union {f32 value;u32 bits;} check;
    check.value=value;
    s32 category;
    switch(check.bits&0x7f800000){
    case 0x7f800000:if(check.bits&0x7fffff)category=1;else category=2;break;
    case 0:if(check.bits&0x7fffff)category=5;else category=3;break;
    default:category=4;break;
    }
    if(category==1)return __float_nan[0];
    return value;
}
static inline void expressionSetInteger(tigaVariant* result,s32 value) {
    result->type=1;
    result->value.integer=value;
}

static inline void retainExpression(tigaVariant* value) {
    if(value->type!=1 && value->type!=2)Tiga::m_cpCurrentObject->cellMemory->dupVariant(value);
}
static inline void clearExpression(tigaVariant* value) {
    value->type=0;value->value.integer=0;
}
static inline void prepareVector(Tiga* owner, tigaVariant* value, u8 requestedType) {
    if (requestedType != 4 || value->type == 4) return;
    releaseExpression(value);
    GSvec* vector = owner->objManager.newVector();
    value->type = 4;
    value->flags = 0;
    value->value.vector = vector;
}

Tiga* Tiga::m_cpCurrentObject;

#pragma push
#pragma optimization_level 1
void tigaErrMessage(const char* msg)
{
    if (Tiga::m_cpCurrentObject != 0) {
        const char* m = msg;
    }
}
#pragma pop

void _executeScriptThread(Tiga* tiga, long id) {
    tiga->executeOneThread(timeGetLastFrameSec(), id);
    while (tiga->isRunningThread(id)) {
        GSthreadSwitch();
        if (!tiga->isRunningThread(id)) {
            break;
        }
        tiga->executeOneThread(timeGetLastFrameSec(), id);
    }
}

TigaObjManager::TigaObjManager() {
    clear();
}

TigaObjManager::~TigaObjManager() {}

void TigaObjManager::clear() {
    memset(vectorUse, 0, 0x80);
    memset(resourceUse, 0, 0x40);
}

GSvec* TigaObjManager::newVector() {
    s8* p;
    int i;
    i = 0;
    for (p = vectorUse; p <= vectorUse + 0x80; p++, i++) {
        if (*p == 0) {
            *p = 1;
            vectors[i].param1 = 0.0f;
            vectors[i].param2 = 0.0f;
            vectors[i].param3 = 0.0f;
            return &vectors[i];
        }
    }
    return 0;
}

void TigaObjManager::deleteVector(GSvec* vec) {
    int index = getVectorIdx(vec);
    if (index >= 0) {
        s8 use = vectorUse[index];
        if (use > 0) {
            vectorUse[index] = use - 1;
        }
    }
}

int TigaObjManager::getVectorIdx(GSvec* vec) {
    if (vec < vectors || vec >= vectors + 0x80) {
        return -1;
    }
    int index = vec - vectors;
    if (index < 0 || index >= 0x80) {
        return -1;
    }
    return index;
}

void TigaObjManager::addVectorIdx(GSvec* vec) {
    int index = getVectorIdx(vec);
    if (index >= 0) {
        vectorUse[index]++;
    }
}

GSresID* TigaObjManager::newResource() {
    int i = 0;
    for (s8* p = resourceUse; p <= resourceUse + 0x40; p++, i++) {
        if (*p == 0) {
            *p = 1;
            resources[i].group = 0;
            resources[i].id = 0;
            return &resources[i];
        }
    }
    return 0;
}

int TigaObjManager::getResourceIdx(GSresID* res) {
    if (res < resources || res >= resources + 0x40) {
        return -1;
    }
    int index = res - resources;
    if (index < 0 || index >= 0x40) {
        return -1;
    }
    return index;
}

GSresID* TigaObjManager::getResource(int index) {
    if (index < 0 || index >= 0x40) {
        return 0;
    }
    return &resources[index];
}

TigaThread::TigaThread() {
    state = 0;
    stackArea = 0;
    frameStack = 0;
    memset(&sleepTime + 1, 0, 0x144);
    thread = 0;
    setStackArea(0x100, 0x80);
}

TigaThread::~TigaThread() {
    free();
}

void TigaThread::free() {
    if (registers[0].type == 1 || registers[0].type == 2) {
        registers[0].type = 0;
    } else {
        Tiga::m_cpCurrentObject->cellMemory->freeVariant(&registers[0]);
        registers[0].type = 0;
    }
    if (stackArea != 0) {
        delete[] stackArea;
        stackArea = 0;
    }
    if (frameStack != 0) {
        delete[] frameStack;
        frameStack = 0;
    }
    state = 0;
}

void TigaThread::setStackArea(int count, int count2) {
    free();
    stackArea = new tigaVariant[count];
    frameStack = new tigaVariant*[count2];
    stackCount = count;
    stackCount2 = count2;
}

void TigaThread::initTiga() {
    memset(&sleepTime + 1, 0, 0x144);
    stackPtr10 = stackArea + stackCount;
    frameStackPtr = frameStack + stackCount2;
    stackBase38 = stackArea;
    frameStackBase = frameStack;
    stackPtr10 = stackPtr10 - 1;
    stackPtr10->type = 0x35;
    *(s32*)&stackPtr10->value = 0;
    stackPtr0C = stackPtr10;
    lineNumber = 0;
    state = 0;
    group = 0;
    thread = 0;
}

bool TigaThread::checkSleepEnd() {
    if (state & 4) {
        if (owner->timers[timerIndex] >= timerLimit) {
            state &= ~4;
        } else {
            return false;
        }
    }
    if (waitMode != 0) {
        if (waitMode == 2) {
            if (owner->getFlag(flagIndex) != flagValue) {
                return false;
            }
        } else if (waitMode == 1) {
            if (owner->getFlag(flagIndex) >= flagValue) {
                return false;
            }
        }
        waitMode = 0;
    }
    return true;
}

void TigaThread::makeStateData(GSBinWriteStream* stream) {
    int i;
    if (!(state & 0x10)) {
        stream->writeU32(state);
    } else {
        stream->writeU32(0);
    }
    stream->writeFloat(sleepTime);
    u32 offset14 = ((u32)frameStackPtr - (u32)frameStackBase) >> 2;
    u32 codeOffset = ((u32)code - (u32)owner->codeBase) / sizeof(TPCCode);
    stream->writeU32(codeOffset);
    stream->writeU32(((u32)stackPtr0C - (u32)stackBase38) >> 3);
    stream->writeU32(((u32)stackPtr10 - (u32)stackBase38) >> 3);
    stream->writeU32(offset14);
    for (i = 0; i < 4; i++) {
        registers[i].makeStateData(stream);
    }
    stream->writeU32(lineNumber);
    stream->writeU32(stackCount);
    for (i = 0; i < stackCount; i++) {
        stackArea[i].makeStateData(stream);
    }
    stream->writeU32(stackCount2);
    for (i = 0; i < stackCount2; i++) {
        codeOffset = ((u32)(frameStack + i) - (u32)frameStackBase) >> 2;
        stream->writeU32(codeOffset);
    }
    stream->writeU8(timerIndex);
    stream->writeFloat(timerLimit);
    stream->writeU8(waitMode);
    stream->writeU8(flagIndex);
    stream->writeU32(flagValue);
}

bool TigaThread::restoreStateData(GSBinReadStream* stream) {
    int i;
    TPCCode* codeBase = owner->codeBase;
    state = stream->readU32();
    sleepTime = stream->readFloat();
    u32 codeOffset = stream->readU32();
    u32 offset0C = stream->readU32();
    u32 offset10 = stream->readU32();
    u32 offset14 = stream->readU32();
    code = codeBase + codeOffset;
    stackPtr0C = stackBase38 + offset0C;
    stackPtr10 = stackBase38 + offset10;
    frameStackPtr = frameStackBase + offset14;
    for (i = 0; i < 4; i++) {
        registers[i].restoreStateData(stream);
    }
    lineNumber = stream->readU32();
    stackCount = stream->readU32();
    for (i = 0; i < stackCount; i++) {
        stackArea[i].restoreStateData(stream);
    }
    stackCount2 = stream->readU32();
    for (i = 0; i < stackCount2; i++) {
        frameStack[i] = stackBase38 + stream->readU32();
    }
    timerIndex = stream->readU8();
    timerLimit = stream->readFloat();
    waitMode = stream->readU8();
    flagIndex = stream->readU8();
    flagValue = stream->readU32();
    return true;
}

void TigaThread::stop() {
    state = 0;
    if (thread != 0) {
        GSthreadTerminate(thread);
        thread = 0;
    }
}

void TigaThread::setSaveFlag(bool enable) {
    if (state != 0) {
        if (enable) {
            state &= ~0x10;
        } else {
            state |= 0x10;
        }
    }
}

Tiga::Tiga() {
    if (m_cpCurrentObject == 0) {
        m_cpCurrentObject = this;
    }
    funcCount = 0;
    globalCount = 0;
    field930 = 0;
    currentThread = 0;
    field978 = 0x200;
    field97C = 0;
    nextHandle = 1;
    cellMemory = new tigaCellMemory;
    for (int i = 0; i < 8; i++) {
        threads[i] = new TigaThread;
        threads[i]->owner = this;
    }
    for (f32* p = timers; p < (f32*)threads; p++) {
        *p = 0.0f;
    }
    memset(flags, 0, 16);
    field934 = 0;
    resultVar = 0;
}

Tiga::~Tiga() {
    free();
    delete cellMemory;
}

void Tiga::free() {
    int i;
    m_cpCurrentObject = this;
    for (i = 0; i < globalCount; i++) {
        releaseExpression(&globals[i]);
    }
    for (i = 0; i < 8; i++) {
        delete threads[i];
    }
    resultVar = 0;
}

int Tiga::execExtendMethod(int, int, tigaVariant*, tigaVariant*) { return 0; }

int Tiga::execExtendGlobalFunction(int, tigaVariant*, tigaVariant*) { return 0; }

int Tiga::getExtendVariable(tigaVariant*, int, int) { return 0; }

int Tiga::setExtendVariable(tigaVariant*, int, int) { return 0; }

void Tiga::mappingScript(char* data) {
    field934 = 0;
    for (f32* p = timers; p < (f32*)threads; p++) {
        *p = 0.0f;
    }
    chunk.loadFromMemory(data, 0);
    setTpcChank(&chunk);
}

void Tiga::unmappingScript() {
    funcCount = 0;
    field940 = 0;
    codeBase = 0;
    globalCount = 0;
    globals = 0;
    field950 = 0;
    field954 = 0;
    field958 = 0;
    field95C = 0;
    resIdCount = 0;
    resIdTable = 0;
    codeCount = 0;
    codeTable = 0;
    chunk.loadFromMemory(0, 0);
    resultVar = 0;
    unmapping();
    objManager.clear();
}

int Tiga::setTpcChank(CChank* source) {
    if(source==0){unmappingScript();return 0;}
    currentThread=0;
    threadCount=0;
    chunk.chankD=*(u32*)(source->chankA+4);
    chunk.blockA=0;
    TigaChunkHeader* header=(TigaChunkHeader*)source->searchChankID("HEAD",0);
    if(header==0)return 0;
    funcCount=header->count;
    header->flags=1;
    field940=(s32)(header+1);
    header=(TigaChunkHeader*)source->searchChankID("CODE",0);
    if(header==0)return 0;
    codeBase = (TPCCode*)(header + 1);
    header=(TigaChunkHeader*)source->searchChankID("GVAR",0);
    if(header==0)return 0;
    globalCount=header->count;
    globals=(tigaVariant*)(header+1);
    header=(TigaChunkHeader*)source->searchChankID("STRG",0);
    if(header==0)return 0;
    field950=header->count;
    field954=(s32)(header+1);
    header=(TigaChunkHeader*)source->searchChankID("VECT",0);
    if(header==0)return 0;
    field958=header->count;
    field95C=(s32)(header+1);
    header=(TigaChunkHeader*)source->searchChankID("GIRI",0);
    if(header){resIdCount=header->count;resIdTable=(u32*)(header+1);}
    header = (TigaChunkHeader*)source->searchChankID("FTBL", 0);
    if (header) {
        codeCount = header->count;
        chunk.blockA = header->flags;
        codeTable = (TigaFunctionEntry*)(header + 1);
        for (TigaFunctionEntry* entry = codeTable; entry != codeTable + codeCount; ++entry) {
            entry->code.pointer = codeBase + entry->code.index;
            entry->name.string = (const char*)header + entry->name.offset;
        }
    } else {
        codeTable = 0;
    }
    header=(TigaChunkHeader*)source->searchChankID("ARRY",0);
    if (header) {
        TigaArrayTable* table = (TigaArrayTable*)&header->count;
        int offset;
        int i;
        arrayCount = table->count;
        arrays = table->entries;
        i = 0;
        offset = 0;
        for (; i < arrayCount; ++i, offset += sizeof(*arrays)) {
            *(u32*)((u32)arrays + offset) = (u32)table + *(u32*)((u32)arrays + offset);
            (*(tigaArrayFixed**)((u32)arrays + offset))->arrayIndex = i;
        }
    } else {
        arrayCount = 0;
        arrays = 0;
    }
    mapping();
    return 1;
}

long Tiga::runParams(int id, tigaVariant* params, int count, bool flag) {
    if (funcCount == 0) {
        return 0;
    }
    if ((id >> 16) == 0) {
        return 0;
    }
    int index = (u16)id;
    if (index >= funcCount || index < 0) {
        return 0;
    }
    TPCCode* code = getIdToCodeAdress(index);
    return runParamsPC(code, params, count, flag);
}

s32 Tiga::runParamsPC(TPCCode* code, tigaVariant* args, int count, bool useThread)
{
    int index;
    long handle;
    TigaThread* prev = currentThread;
    if (makeThread(code, index, handle)) {
        currentThread = threads[index];
        TigaThread* t = threads[index];
        tigaVariant* sp = t->stackPtr10;
        for (int i = 0; i < count; i++) {
            sp--;
            assignThreadArgument(sp, &args[count - i - 1]);
            sp->flags = 0;
        }
        sp--;
        sp->type = 0x35;
        sp->flags = 0;
        sp->value.integer = 0;
        t->stackPtr10 = sp;
        t->frameStackPtr--;
        *t->frameStackPtr = t->stackPtr0C;
        t->stackPtr0C = sp;
        if (useThread) {
            void* g = floorCreateThreadLocal(1, 0x2000, 1, _executeScriptThread);
            GSthreadSetName(g, "GSscript thread");
            GSthreadSetArgs(g, 2, this, handle);
            t->thread = g;
        } else {
            execute(t);
        }
        currentThread = prev;
        return t->handle;
    }
    currentThread = prev;
    return 0;
}

int Tiga::runParamsWait(int id, tigaVariant* params, int count, tigaVariant* result) {
    long handle = runParams(id, params, count, false);
    if (handle == 0) {
        return 0;
    }
    while (isRunningThread(handle)) {
        executeOneThread(timeGetLastFrameSec(), handle);
        if (!isRunningThread(handle)) {
            break;
        }
        GSthreadSwitch();
    }
    if (result != 0) {
        tigaVariant* v = resultVar;
        result->type = v->type;
        result->flags = v->flags;
        result->value.integer = v->value.integer;
    }
    return 1;
}

bool Tiga::makeThread(TPCCode* code, int& index, long& handle) {
    int i = 0;
    TigaThread** p = threads;
    for (; p < (TigaThread**)&cellMemory; p++, i++) {
        if ((*p)->state == 0) {
            (*p)->initTiga();
            handle = nextHandle;
            (*p)->handle = nextHandle;
            (*p)->group = floorGetCurrentFloorGroupID();
            TigaThread* t = *p;
            t->code = code;
            t->state = 1;
            t->sleepTime = 0.0f;
            threadCount++;
            index = i;
            nextHandle++;
            if (nextHandle == 0) {
                nextHandle = 1;
            }
            return true;
        }
    }
    return false;
}

TigaThread* Tiga::getHandleToThread(long id) {
    TigaThread** end = (TigaThread**)&cellMemory;
    TigaThread** p = threads;
    for (; p < end; p++) {
        TigaThread* t = *p;
        if (t->state != 0 && id == t->handle) {
            return t;
        }
    }
    return 0;
}

void Tiga::deleteThread(long id) {
    TigaThread* t = getHandleToThread(id);
    if (t != 0) {
        t->stop();
        threadCount--;
    }
}

bool Tiga::isRunningThread(long id) {
    TigaThread* t = getHandleToThread(id);
    if (t != 0) {
        return t->state != 0;
    }
    return false;
}

void Tiga::deleteThreadGroup(unsigned long group) {
    TigaThread** end;
    TigaThread** p = threads;
    end = threads + 8;
    for (; p < end; p++) {
        TigaThread* t = *p;
        if (t->state != 0 && group == t->group) {
            deleteThread(t->handle);
        }
    }
}

void Tiga::blockThreadGroup(unsigned long group) {
    TigaThread** end;
    TigaThread** p = threads;
    end = threads + 8;
    for (; p < end; p++) {
        TigaThread* t = *p;
        if (t->state != 0 && group == t->group) {
            blockThread(t->handle);
        }
    }
}

void Tiga::unblockThreadGroup(unsigned long group) {
    TigaThread** end;
    TigaThread** p = threads;
    end = threads + 8;
    for (; p < end; p++) {
        TigaThread* t = *p;
        if (t->state != 0 && group == t->group) {
            unblockThread(t->handle);
        }
    }
}

void Tiga::blockThread(long id) {
    TigaThread* t = getHandleToThread(id);
    if (t != 0 && t->state != 0) {
        t->state |= 2;
    }
}

void Tiga::unblockThread(long id) {
    TigaThread* t = getHandleToThread(id);
    if (t != 0) {
        t->state &= ~2;
    }
}

int Tiga::executeThread(float dt) {
    Tiga* prev = m_cpCurrentObject;
    m_cpCurrentObject = this;
    hitFlag = 0;
    for (f32* p = timers; p < (f32*)threads; p++) {
        *p += dt;
    }
    m_cpCurrentObject = prev;
    return 0;
}

int Tiga::executeOneThread(float dt, long id) {
    TigaThread* prevThread;
    TigaThread* t = getHandleToThread(id);
    if (t == 0) {
        return 0;
    }
    Tiga* prev = m_cpCurrentObject;
    m_cpCurrentObject = this;
    hitFlag = 0;
    if (t->state == 0) {
        return 0;
    }
    if (t->state & 2) {
        return 1;
    }
    prevThread = currentThread;
    currentThread = t;
    if (t->sleepTime > 0.0f) {
        t->sleepTime -= dt;
    }
    if (t->checkSleepEnd()) {
        if (t->sleepTime <= 0.0f) {
            execute(t);
        }
    }
    currentThread = prevThread;
    m_cpCurrentObject = prev;
    return 1;
}

void Tiga::calcExpr1(int operation,tigaVariant* result,tigaVariant* operand) {
    char buffer[256];
    *result=*operand;
    switch(operation) {
    case 0x10:
        if(operand->type==1)result->value.integer=~operand->value.integer;
        else if(operand->type==2)result->value.single=(f32)~(s32)operand->value.single;
        break;
    case 0x11:
        if(operand->type==1)result->value.integer=-operand->value.integer;
        else if(operand->type==2)result->value.single=-operand->value.single;
        else if(operand->type==4){
            result->value.vector->param1=-result->value.vector->param1;
            result->value.vector->param2=-result->value.vector->param2;
            result->value.vector->param3=-result->value.vector->param3;
        }
        break;
    case 0x12:
        buffer[0]=0;
        if(operand->type==1)sprintf(buffer,"%08x",operand->value.integer);
        else if(operand->type==2)sprintf(buffer,"%08x",(s32)operand->value.single);
        result->type=3;
        result->value.string=buffer;
        if(result->type!=1 && result->type!=2)Tiga::m_cpCurrentObject->cellMemory->dupVariant(result);
        break;
    case 0x13:
        buffer[0]=0;
        if(operand->type==1)sprintf(buffer,"%d",operand->value.integer);
        else if(operand->type==2)sprintf(buffer,"%.3f",operand->value.single);
        else if(operand->type==2)break;
        else if(operand->type==4)sprintf(buffer,"<%.3f, %.3f, %.3f>",operand->value.vector->param1,operand->value.vector->param2,operand->value.vector->param3);
        result->type=3;
        result->value.string=buffer;
        if(result->type!=1 && result->type!=2)Tiga::m_cpCurrentObject->cellMemory->dupVariant(result);
        break;
    case 0x14:
        if(operand->type==2){result->type=1;result->value.integer=(s32)operand->value.single;}
        else if(operand->type==3){result->type=1;result->value.integer=atoi(operand->value.string);}
        break;
    case 0x15:
        if(operand->type==1){result->type=2;result->value.single=(f32)operand->value.integer;}
        else if(operand->type==3){result->type=2;result->value.single=atof(operand->value.string);}
        break;
    case 0x16: {
        f32 value;
        if(operand->type==4)value=operand->value.vector->param1;
        else{tigaErrMessage("vec.vx not access");value=0.0f;}
        result->type=2;
        result->value.single=value;
        break;
    }
    case 0x17: {
        f32 value;
        if(operand->type==4)value=operand->value.vector->param2;
        else{tigaErrMessage("vec.vy not access");value=0.0f;}
        result->type=2;
        result->value.single=value;
        break;
    }
    case 0x18: {
        f32 value;
        if(operand->type==4)value=operand->value.vector->param3;
        else{tigaErrMessage("vec.vz not access");value=0.0f;}
        result->type=2;
        result->value.single=value;
        break;
    }
    case 0x19:result->type=2;result->value.single=0.0f;break;
    }
}

void Tiga::calcExpr2(int operation,tigaVariant* result,tigaVariant* left,tigaVariant* right) {
    switch(operation) {
    case 0x20: {
        s32 first=expressionInteger(left);
        s32 second=expressionInteger(right);
        result->type=1;
        result->value.integer=first ^ second;
        break;
    }
    case 0x21: {
        s32 first=expressionInteger(left);
        s32 second=expressionInteger(right);
        result->type=1;
        result->value.integer=first | second;
        break;
    }
    case 0x22: {
        s32 first=expressionInteger(left);
        s32 second=expressionInteger(right);
        result->type=1;
        result->value.integer=first & second;
        break;
    }
    case 0x23:left->add(result,right);break;
    case 0x24:left->sub(result,right);break;
    case 0x25:left->mul(result,right);break;
    case 0x26:left->div(result,right);break;
    case 0x27:left->mod(result,right);break;
    case 0x30:left->condEqu(result,right);break;
    case 0x31:left->condGt(result,right);break;
    case 0x32:left->condGe(result,right);break;
    case 0x33:left->condLs(result,right);break;
    case 0x34:left->condLe(result,right);break;
    case 0x35:left->condNot(result,right);break;
    }
}

int Tiga::execute(TigaThread* thread) {
    tigaVariant result;
    int i;
    bool running=1;
    TigaWorkPrefix* previousWork;
    Tiga* previous;
    TPCCode*& pc = thread->code;
    previous=m_cpCurrentObject;
    m_cpCurrentObject=this;
    previousWork=workBuffer;
    workBuffer=(TigaWorkPrefix*)&thread->code;
    while(running){
        tigaVariant* stack=thread->stackPtr10;
        if(stack<=thread->stackArea)break;
        TPCCode* instruction = pc;
        switch(instruction->opcode){
        case 0:pc = instruction + 1;break;
        case 1:
            if(instruction->subcode<0x20){
                calcExpr1(instruction->subcode,&result,stack);
                releaseExpression(thread->stackPtr10);
            }else{
                calcExpr2(instruction->subcode,&result,stack+1,stack);
                releaseExpression(thread->stackPtr10);
                ++thread->stackPtr10;
                releaseExpression(thread->stackPtr10);
            }
            *thread->stackPtr10=result;
            ++pc;
            break;
        case 2:{
            u8 type=instruction->subcode;
            u16 index = instruction->argument.signedValue;
            --thread->stackPtr10;
            thread->stackPtr10->type=type;
            thread->stackPtr10->flags=0;
            if(type<=2){
                ++pc;
                thread->stackPtr10->value.integer=*(s32*)pc;
            }else if(type==0x35){
                thread->stackPtr10->type=1;
                ++pc;
                thread->stackPtr10->value.integer=*(s32*)pc;
            }else if(type==3)thread->stackPtr10->value.string=(char*)field954+(u16)index;
            else if(type==4)thread->stackPtr10->value.vector=(GSvec*)field95C+(u16)index;
            else if(type==0x2c)thread->stackPtr10->value.pointer=resIdTable+(u16)index*2;
            retainExpression(thread->stackPtr10);
            ++pc;
            break;
        }
        case 3:{
            s16 index=instruction->argument.signedValue;
            u32 kind=instruction->subcode&15;
            --thread->stackPtr10;
            if(kind==0){*thread->stackPtr10=globals[index];}
            else if(kind==1){*thread->stackPtr10=thread->stackPtr0C[index];}
            else if(kind==2){*thread->stackPtr10=thread->registers[index];}
            else if(kind==3){getPresetVar(thread->stackPtr10,index,0);}
            retainExpression(thread->stackPtr10);
            ++pc;
            break;
        }
        case 17:{
            s16 index=instruction->argument.signedValue;
            u32 kind=instruction->subcode&15;
            --thread->stackPtr10;
            if(kind==0){
                prepareVector(this, &globals[index], pc[1].subcode);
                *thread->stackPtr10=globals[index];}
            else if(kind==1){
                prepareVector(this, &thread->stackPtr0C[index], pc[1].subcode);
                *thread->stackPtr10=thread->stackPtr0C[index];}
            else if(kind==2){
                if (pc[1].subcode == 4) {
                    prepareVector(this, &thread->registers[index], 4);
                }
                *thread->stackPtr10=thread->registers[index];}
            else if(kind==3){getPresetVar(thread->stackPtr10,index,0);}
            if(thread->stackPtr10->type==4){
                GSvec* vector;
                if(thread->stackPtr10->type==4)vector=thread->stackPtr10->value.vector;
                else vector=thread->stackPtr10->getCnvVector();
                objManager.addVectorIdx(vector);
            }
            ++pc;
            break;
        }
        case 4:{
            s16 index=instruction->argument.signedValue;
            u32 kind=instruction->subcode&15;
            if(kind==0){releaseExpression(&globals[index]);globals[index]=*thread->stackPtr10;}
            else if(kind==1){releaseExpression(&thread->stackPtr0C[index]);thread->stackPtr0C[index]=*thread->stackPtr10;}
            else if(kind==2){releaseExpression(&thread->registers[index]);thread->registers[index]=*thread->stackPtr10;}
            else if(kind==3){setPresetVar(stack,index,0);}
            clearExpression(thread->stackPtr10);
            ++thread->stackPtr10;
            ++pc;
            break;
        }
        case 5:{
            u32 kind=instruction->subcode;
            s16 index=instruction->argument.signedValue;
            int component=(kind>>4)&15;
            if((u32)(kind&15)==0)globals[index].setVectorIdx(component,stack);
            else if((u32)(kind&15)==1)thread->stackPtr0C[index].setVectorIdx(component,stack);
            else if((u32)(kind&15)==2)thread->registers[index].setVectorIdx(component,stack);
            else if((u32)(kind&15)==3)setPresetVar(stack,index,component);
            clearExpression(thread->stackPtr10);
            ++thread->stackPtr10;
            ++pc;
            break;
        }
        case 6:{
            u8 count=instruction->subcode;
            for(i=0;i<count;++i){releaseExpression(thread->stackPtr10);++thread->stackPtr10;}
            ++pc;
            break;
        }
        case 7:
            --thread->stackPtr10;
            thread->stackPtr10->type=0x35;
            thread->stackPtr10->value.pointer = pc + 1;
            instruction = pc;
            pc = codeBase + (instruction->argument.unsignedValue + (instruction->subcode << 16));
            --thread->frameStackPtr;
            *thread->frameStackPtr=thread->stackPtr0C;
            thread->stackPtr0C=thread->stackPtr10;
            break;
        case 8:{
            thread->stackPtr0C=*thread->frameStackPtr;
            ++thread->frameStackPtr;
            void* address=thread->stackPtr10->value.pointer;
            if(address){
                pc = (TPCCode*)address;
                clearExpression(thread->stackPtr10);
                ++thread->stackPtr10;
            }else{
                resultVar=&thread->registers[0];
                ++thread->stackPtr10;
                thread->stop();running=0;--threadCount;
            }
            break;
        }
        case 9:{
            int wait=execMethod(instruction->subcode,instruction->argument.signedValue,stack,&thread->registers[0]);
            workBuffer=(TigaWorkPrefix*)&thread->code;
            running=(u8)wait==0;
            ++pc;
            break;
        }
        case 10:
            if (stack->value.integer != 0)
                pc = codeBase + (instruction->argument.unsignedValue + (instruction->subcode << 16));
            else
                pc = instruction + 1;
            clearExpression(thread->stackPtr10);
            ++thread->stackPtr10;
            break;
        case 11:
            if (stack->value.integer == 0)
                pc = codeBase + (instruction->argument.unsignedValue + (instruction->subcode << 16));
            else
                pc = instruction + 1;
            clearExpression(thread->stackPtr10);
            ++thread->stackPtr10;
            break;
        case 12:
            pc = codeBase + (instruction->argument.unsignedValue + (instruction->subcode << 16));
            break;
        case 13:{
            u8 count=instruction->subcode;
            for(i=0;i<count;++i){--thread->stackPtr10;clearExpression(thread->stackPtr10);}
            ++pc;
            break;
        }
        case 14:{
            u8 count=instruction->subcode;
            for(i=0;i<count;++i){releaseExpression(thread->stackPtr10);++thread->stackPtr10;}
            ++pc;
            break;
        }
        case 15:running=0;thread->stop();--threadCount;++pc;break;
        case 16:
            thread->lineNumber = instruction->argument.signedValue;
            ++pc;
            break;
        }
    }
    workBuffer=previousWork;
    m_cpCurrentObject=previous;
    return 1;
}

int Tiga::execMethod(int category,int operation,tigaVariant* args,tigaVariant* result) {
    char firstBuffer[256];
    char secondBuffer[256];
    result->type=1;
    result->value.integer=0;
    int wait=0;
    if(category==0){
        switch(operation){
        case 0x11:currentThread->sleepTime=expressionSingle(&args[0]);wait=1;break;
        case 0x10:case 0x17:case 0x19:case 0x1a:break;
        case 0x12:
            for(s32 i=0;i<expressionInteger(&args[0]);++i)GSthreadSwitch();
            break;
        case 0x15:{
            if(expressionInteger(&args[0])>=4)tigaErrMessage("timer error");
            f32 limit=expressionSingle(&args[1]);
            s32 index=expressionInteger(&args[0]);
            TigaThread* thread=currentThread;
            thread->timerIndex=index;
            thread->timerLimit=limit;
            thread->state|=4;
            wait=1;
            break;
        }
        case 0x14:{
            if(expressionInteger(&args[0])>=4)tigaErrMessage("timer error");
            f32 value=timers[expressionInteger(&args[0])];
            result->type=2;
            result->value.single=value;
            break;
        }
        case 0x13:{
            if(expressionInteger(&args[0])>=4)tigaErrMessage("timer error");
            s32 index=expressionInteger(&args[0]);
            timers[index]=expressionSingle(&args[1]);
            break;
        }
        case 0x16: ::printf(expressionString(&args[0],firstBuffer));break;
        case 0x1c:{s32 value=args[0].type;result->type=1;result->value.integer=value;break;}
        case 0x1d:
            strncpy(workBuffer->string,tigaVariant::getTypeString(args[0].type),255);
            workBuffer->result.value.string=workBuffer->string;
            workBuffer->result.type=3;
            break;
        case 0x30:{
            f32 value=(f32)sin(0.017453292f*expressionSingle(&args[0]));
            result->type=2;result->value.single=value;break;
        }
        case 0x31:{
            f32 value=(f32)cos(0.017453292f*expressionSingle(&args[0]));
            result->type=2;result->value.single=value;break;
        }
        case 0x32:{
            f32 value=(f32)tan(0.017453292f*expressionSingle(&args[0]));
            result->type=2;result->value.single=value;break;
        }
        case 0x33:{
            f32 x=expressionSingle(&args[1]);
            f32 value=(f32)atan2(expressionSingle(&args[0]),x);
            result->type=2;result->value.single=57.29578f*value;break;
        }
        case 0x34:{
            f32 value=(f32)acos(expressionSingle(&args[0]));
            result->type=2;result->value.single=57.29578f*value;break;
        }
        case 0x35:{
            f32 value=expressionSquareRoot(expressionSingle(&args[0]));
            result->type=2;result->value.single=value;break;
        }
        case 0x21:{
            int first=expressionInteger(&args[0]);
            int second=expressionInteger(&args[1]);
            result->type=1;result->value.integer=first | (1 << second);break;
        }
        case 0x22:{
            int first=expressionInteger(&args[0]);
            int second=expressionInteger(&args[1]);
            result->type=1;result->value.integer=first & ~(1 << second);break;
        }
        case 0x23:{
            int first=expressionInteger(&args[0]);
            int second=expressionInteger(&args[1]);
            second=first|second;
            result->type=1;result->value.integer=second;break;
        }
        case 0x24:{
            int first=expressionInteger(&args[0]);
            int second=expressionInteger(&args[1]);
            second=first&~second;
            result->type=1;result->value.integer=second;break;
        }
        case 0x1e:{
            char* string=expressionString(&args[0],firstBuffer);
            s32 index=expressionInteger(&args[1]);
            if(string && index>=0 && strlen(string)>(u32)index){s8 value=string[index];expressionSetInteger(result,(u8)value);}
            else{result->type=1;result->value.integer=0;}
            break;
        }
        case 0x1f:
            firstBuffer[0]=expressionInteger(&args[0]);
            firstBuffer[1]=0;
            strncpy(workBuffer->string,firstBuffer,255);
            workBuffer->result.value.string=workBuffer->string;
            workBuffer->result.type=3;
            break;
        case 0x20:{
            char* text=expressionString(&args[0],firstBuffer);
            char* pattern=expressionString(&args[0],secondBuffer);
            s32 index;
            u32 length=strlen(pattern);
            index=0;
            while(*text){
                if(strncmp(text,pattern,length)==0){result->type=1;result->value.integer=index;break;}
                ++text;++index;
            }
            // The original overwrites the temporary match index on both paths.
            result->type=1;result->value.integer=-1;
            break;
        }
        default:return execExtendGlobalFunction(operation,args,result);
        }
    }else if(category==0x36)wait=cmpThread(operation,args,result);
    else if(category==4)wait=cmpVector(operation,args,result);
    else if(category==7)wait=cmpArray(operation,args,result);
    else return execExtendMethod(category,operation,args,result);
    return wait;
}

void Tiga::getPresetVar(tigaVariant* var, int a, int b) {
    var->type = 0;
    switch (a) {
    case 5:
        var->type = 1;
        var->value.integer = currentThread ? currentThread->handle : 0;
        break;
    default:
        getExtendVariable(var, a, b);
        break;
    }
}

int Tiga::setPresetVar(tigaVariant* var, int a, int b) {
    return setExtendVariable(var, a, b);
}

u32* Tiga::searchResID(unsigned long a, unsigned long b) {
    u32* p = resIdTable;
    u32* end = resIdTable + resIdCount * 2;
    for (; p != end; p += 2) {
        if (p[0] == a && p[1] == b) {
            return p;
        }
    }
    return 0;
}

TPCCode* Tiga::getIdToCodeAdress(int id) {
    int index = (u16)id;
    if (index < 0 || index > codeCount) {
        return 0;
    }
    return codeTable[index].code.pointer;
}

int Tiga::getResultValue(long) {
    tigaVariant* v = resultVar;
    if (v != 0 && (v->type == 1 || v->type == 2)) {
        if (v->type == 1) {
            return v->value.integer;
        }
        if (v->type == 2) {
            return (int)v->value.single;
        }
        return v->getCnvInteger();
    }
    return 0;
}

int Tiga::getNameToFuncId(const char* name) {
    int index = 0;
    if (funcCount == 0) {
        return 0;
    }
    for (TigaFunctionEntry* p = codeTable; p != codeTable + codeCount; ++p, ++index) {
        if (strcmp(p->name.string, name) == 0) {
            return index | 0x01000000;
        }
    }
    return 0;
}

void Tiga::makeStateData(GSBinWriteStream* stream) {
    int i;
    stream->writeU32(0);
    stream->writeU32(field8D8);
    stream->writeU32(chunk.blockA);
    stream->writeU32(chunk.chankD);
    stream->writeU32(threadCount);
    for (i = 0; i < 4; i++) {
        stream->writeFloat(timers[i]);
    }
    for (i = 0; i < 16; i++) {
        stream->writeU8(flags[i]);
    }
    stream->writeU32(nextHandle);
    stream->writeBool(hitFlag);
    stream->writeU32(field930);
    stream->writeU32(globalCount);
    for (i = 0; i < globalCount; i++) {
        globals[i].makeStateData(stream);
    }
    stream->writeU32(arrayCount);
    for (i = 0; i < arrayCount; i++) {
        stream->writeBool(arrays[i]->isDynamic);
        if (arrays[i]->isDynamic == 0) {
            stream->writeU32(arrays[i]->count);
            for (int j = 0; j < arrays[i]->count; j++) {
                arrays[i]->get(j)->makeStateData(stream);
            }
        }
    }
    stream->writeU32(8);
    for (i = 0; i < 8; i++) {
        threads[i]->makeStateData(stream);
    }
}

bool Tiga::restoreStateData(void* data, unsigned long size) {
    struct {
        s32 handle;
        int count;
        int saved;
    } restored;
    int i, j;
    GSBinReadStream stream(data, size);
    TigaCurrentScope scope(this);
    if (size == 0) {
        return false;
    }
    if (stream.readU32() != 0) {
        return false;
    }
    field8D8 = stream.readU32();
    u32 blockA = stream.readU32();
    if (blockA != chunk.blockA && (blockA != 0 || chunk.blockA != 0)) {
        return false;
    }
    u32 chankD = stream.readU32();
    if (chankD != chunk.chankD) {
        return false;
    }
    threadCount = stream.readU32();
    for (i = 0; i < 4; i++) {
        timers[i] = stream.readFloat();
    }
    for (i = 0; i < 16; i++) {
        flags[i] = stream.readU8();
    }
    nextHandle = stream.readU32();
    hitFlag = stream.readBool();
    field930 = stream.readU32();
    globalCount = stream.readU32();
    for (i = 0; i < globalCount; i++) {
        globals[i].restoreStateData(&stream);
    }
    arrayCount = stream.readU32();
    for (i = 0; i < arrayCount; i++) {
        stream.readU8();
        if (arrays[i]->isDynamic == 0) {
            stream.readU32();
            for (j = 0; j < arrays[i]->count; j++) {
                arrays[i]->get(j)->restoreStateData(&stream);
            }
        }
    }
    restored.count = 8;
    restored.saved = stream.readU32();
    if (restored.saved < restored.count) {
        restored.count = restored.saved;
    }
    for (i = 0; i < restored.count; i++) {
        threads[i]->initTiga();
        threads[i]->restoreStateData(&stream);
        if (threads[i]->state != 0) {
            threads[i]->handle = nextHandle++;
            threads[i]->group = floorGetCurrentFloorGroupID();
            if (nextHandle == 0) {
                nextHandle = 1;
            }
        }
    }
    for (i = 0; i < restored.count; i++) {
        if (threads[i]->state != 0) {
            restored.handle = threads[i]->handle;
            void* thread = floorCreateThreadLocal(1, 0x2000, 1, _executeScriptThread);
            GSthreadSetName(thread, "GSscript thread");
            GSthreadSetArgs(thread, 2, this, restored.handle);
            threads[i]->thread = thread;
        }
    }
    return true;
}

int Tiga::getStateSize() {
    GSBinWriteSizeStream stream;
    makeStateData(&stream);
    return stream.getWriteSize();
}

static inline int getStackPosition(const TigaThread& thread) {
    const u8* sp = reinterpret_cast<const u8*>(thread.stackPtr10);
    const u8* base = reinterpret_cast<const u8*>(thread.stackBase38);
    return (sp - base) / sizeof(tigaVariant);
}

void Tiga::debugDump() {
    GSprint(GSgfxLayerFindByName_C("debug menu"), 16, 40, 0xe0d0ffff, "run thread size = %d", threadCount);
    GSprint(GSgfxLayerFindByName_C("debug menu"), 16, 52, 0xe0d0ffff, "timer");
    GSprint(GSgfxLayerFindByName_C("debug menu"), 60, 52, 0xe0d0ffff, "%3.1f", timers[0]);
    GSprint(GSgfxLayerFindByName_C("debug menu"), 108, 52, 0xe0d0ffff, "%3.1f", timers[1]);
    GSprint(GSgfxLayerFindByName_C("debug menu"), 156, 52, 0xe0d0ffff, "%3.1f", timers[2]);
    GSprint(GSgfxLayerFindByName_C("debug menu"), 204, 52, 0xe0d0ffff, "%3.1f", timers[3]);
    GSprint(GSgfxLayerFindByName_C("debug menu"), 16, 64, 0xe0d0ffff, "- : Line  sp  ");
    GSprint(GSgfxLayerFindByName_C("debug menu"), 16, 76, 0xe0d0ffff, "------------------");
    int depth;
    int row;
    int i;
    for (i = 0, row = 88; i < 8; ++i, row += 12) {
        TigaThread* thread = threads[i];
        if (thread->state == 0) {
            GSprint(GSgfxLayerFindByName_C("debug menu"), 16, row, 0xe0d0ffff, "%d : --", i);
        } else {
            depth = getStackPosition(*thread);
            TigaFunctionEntry* previous = 0;
            for (TigaFunctionEntry* entry = codeTable; entry != codeTable + codeCount; ++entry) {
                TigaFunctionEntry* saved = previous;
                previous = entry;
                if (entry->code.pointer == thread->code) {
                    break;
                }
                if (entry->code.pointer > thread->code) {
                    previous = saved;
                    break;
                }
            }
            const char* name;
            if (previous == 0) {
                name = "unknown";
            } else {
                name = previous->name.string;
            }
            GSprint(GSgfxLayerFindByName_C("debug menu"), 16, row, 0xe0d0ffff, "%d : %4d %3d %s", i, thread->lineNumber, depth, name);
        }
    }
}

}  // namespace GSscript
