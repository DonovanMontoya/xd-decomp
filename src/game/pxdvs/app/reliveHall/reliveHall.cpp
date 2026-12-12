#include <game/pxdvs/app/reliveHall/reliveHall.hpp>

struct FootStepCounter {
    u32 value;
};
struct FLAGETC {
    u8 pad[0x428];
    u32 value;
};

extern "C" {
extern u32 *zokusei_data_number;
u8 pokemonDataBiosGetZokuseiDataId(void *, u16);
u16 zokuseiGetWazaJoutai(u16, u16);
void *memset(void *, int, u32);
void *memcpy(void *, const void *, u32);
int memcmp(const void *, const void *, u32);
u32 GSflagGet(u32);
void *GSmemAllocClr(u32);
void GSmemFree(void *);
void GSthreadSwitch(void);
void *savedataGetStatus(void *, u32);
s32 heroMoveAddStepCallback(void (*)(long, FootStepCounter, long), long);
void heroMoveInitEvent(void);
void heroMoveSetColision(u8);
void heroMoveTermEvent(void);
void menuScriptInfoRelive(Pokemon *, u8, long);
u16 pokemonBiosGetDarkpokemonDataId(Pokemon *);
bool darkPokemonBiosGetInformationFlag(u16);
s32 darkPokemonBiosGetSteps(u16);
void darkPokemonBiosSetSteps(u16, s32);
u8 pokemonCheckValid(Pokemon *);
void pokemonAddDp(Pokemon *, f32);
void pokemonAllKaihuku(Pokemon *);
void *memmove(void *, const void *, u32);
struct RELIVEHALLDATA { u16 pad; u16 steps; };
extern FLAGETC *flag_etc;
extern RELIVEHALLDATA *relivehall_data;
}

extern "C" void reliveHallInfomationPokemonDP0(Pokemon*);
enum ReliveHallAisyou {
    RELIVE_HALL_AISYOU_MISSING = -1,
    RELIVE_HALL_AISYOU_POOR = 0,
    RELIVE_HALL_AISYOU_GOOD = 1,
    RELIVE_HALL_AISYOU_BEST = 2,
    RELIVE_HALL_AISYOU_UNKNOWN = 123
};

ReliveHallAisyou reliveHallPokemonToAisyou(Pokemon*, Pokemon*);

namespace {
s32 _heroCallBackHandle;
void _heroCallBackFunc(long, FootStepCounter, long);
s32 _tempoBase[5] = {0, 5, 14, 27, 48};
s32 _tempoGood[5] = {0, 6, 6, 6, 12};
s32 _tempoNormal[5] = {0, 2, 2, 2, 4};
s32 _bonusStageBonusTbl[10] = {0, 0, 1, 5, 10, 15, 25, 35, 50, 100};
}

void *_pRelivehallCopy;

static inline void setDancerPlace(CReliveStage *stage, Pokemon *p) {
    pokemonAllKaihuku(p);
    long idx = ((u8 *)stage - (u8 *)CReliveHall::getPointer()) / 0x3D8;
    DarkPokemon *dp = p->getDarkPokemon();
    if (dp) {
        dp->setPlace(place3, idx);
    }
}

void menuPocketDebugMakePokemonByID(Pokemon&,u16,bool,f32);
void menuPocketDebugMakeDarkPokemonByID(Pokemon&,u16,f32);

inline s32 CReliveStage::getEmptyDancerIndex() {
    s32 index = 0;
    do {
        if (!pokemonCheckValid(&dancer[index])) {
            return index;
        }
        ++index;
    } while (index < 4);
    return -1;
}

inline void CReliveStage::putDancer(Pokemon &pokemon) {
    Pokemon *target = &dancer[getEmptyDancerIndex()];
    memcpy(target, &pokemon, sizeof(Pokemon));
    setDancerPlace(this, target);
    pokemonInit((u32)&pokemon);
}

void CReliveStage::init() {
    memset(this, 0, sizeof(CReliveStage));
    pokemonInitAry((u32)dancer, 4);
    pokemonInit((u32)&visitor);
}

Pokemon *CReliveStage::getVisitorPointer() {
    if (pokemonCheckValid(&visitor)) {
        return &visitor;
    }
    return 0;
}

void CReliveStage::putVisitor(Pokemon &p) {
    memcpy(&visitor, &p, 0xC4);
    setDancerPlace(this, &visitor);
    pokemonInit((u32)&p);
}

Pokemon *CReliveStage::getDancerPointer(long i) {
    Pokemon *p = &dancer[i];
    return pokemonCheckValid(p) ? p : 0;
}

long CReliveStage::getDancerQuantity()
{
    long quantity;
    for (quantity = 0; quantity < 4; quantity++) {
        if (!pokemonCheckValid(&dancer[quantity])) {
            break;
        }
    }
    return quantity;
}

void CReliveStage::exchangeDancer(Pokemon &p, long i) {
    Pokemon *d = &dancer[i];
    Pokemon tmp = *d;
    memcpy(d, &p, 0xC4);
    memcpy(&p, &tmp, 0xC4);
    setDancerPlace(this, d);
}

void CReliveStage::exchangeVisitor(Pokemon &p) {
    Pokemon *d = &visitor;
    Pokemon tmp = *d;
    memcpy(d, &p, 0xC4);
    memcpy(&p, &tmp, 0xC4);
    setDancerPlace(this, d);
}

void CReliveStage::pickupDancer(Pokemon &p, long i) {
    Pokemon *d = &dancer[i];
    memcpy(&p, d, 0xC4);
    long n = 4 - (i + 1);
    if (n != 0) {
        memmove(d, &dancer[i + 1], n * 0xC4);
    }
    pokemonInit((u32)&dancer[3]);
}

void CReliveStage::insertDancer(Pokemon &p, long i) {
    long n = 4 - (i + 1);
    if (n != 0) {
        memmove(&dancer[i + 1], &dancer[i], n * 0xC4);
    }
    Pokemon *d = &dancer[i];
    memcpy(d, &p, 0xC4);
    setDancerPlace(this, d);
    pokemonInit((u32)&p);
}

void CReliveStage::pickupVisitor(Pokemon &p) {
    memcpy(&p, &visitor, 0xC4);
    pokemonInit((u32)&visitor);
}

s32 CReliveStage::getPassion() {
    s32 passion = getPassionWoBonus();
    if (isBonusGet()) {
        passion += _bonusStageBonusTbl[CReliveHall::getPointer()->getReliveGiveStageQuantity()];
    }
    return passion;
}

bool CReliveStage::isBonusGet() {
    s32 passion = getPassionWoBonus();
    bool r = false;
    if (isPokemonZokuseiAllUnique(true) && passion == 0xC0) {
        r = true;
    }
    return r;
}

static inline float getPassionAisyouRate(Pokemon *visitor, Pokemon *dancer)
{
    float rates[] = {1.0f, 1.5f, 2.0f};
    ReliveHallAisyou aisyou = reliveHallPokemonToAisyou(visitor, dancer);
    return aisyou == RELIVE_HALL_AISYOU_MISSING ? 0.0f : rates[aisyou];
}

long CReliveStage::getPassionWoBonus()
{
    Pokemon *visitor = getVisitorPointer();
    if (visitor == 0) {
        return 0;
    }

    int tempo = getTempo();
    if (tempo == 0) {
        return 0;
    }

    Pokemon *centerDancer = getDancerPointer(pairIndex);
    return tempo * getPassionAisyouRate(visitor, centerDancer);
}

long CReliveStage::getTempo()
{
    long dancerQuantity = getDancerQuantity();
    long dancerTempo = _tempoBase[dancerQuantity];
    long tempo = 0;

    for (long i = 0; i < dancerQuantity; i++) {
        long aisyouTempo;
        switch (reliveHallPokemonToAisyou(getDancerPointer(i), getDancerPointer((i + 1) % dancerQuantity))) {
        case RELIVE_HALL_AISYOU_MISSING:
            aisyouTempo = 0;
            break;
        case RELIVE_HALL_AISYOU_POOR:
            aisyouTempo = 0;
            break;
        case RELIVE_HALL_AISYOU_GOOD:
            aisyouTempo = _tempoNormal[dancerQuantity];
            break;
        case RELIVE_HALL_AISYOU_BEST:
            aisyouTempo = _tempoGood[dancerQuantity];
            break;
        }
        tempo += aisyouTempo;
    }
    return tempo + dancerTempo;
}

#pragma dont_inline on
bool CReliveStage::isPokemonZokuseiAllUnique(bool includeVisitor) {
    s32 n;
    u8 *used;
    s32 total;
    s32 i;
    Pokemon *p;
    s32 prev;
    s32 j;
    s32 zid;
    used = (u8 *)__alloca(*zokusei_data_number);
    memset(used, 0, *zokusei_data_number);
    n = getDancerQuantity();
    total = n;
    if (includeVisitor) {
        total = n + 1;
    }
    for (i = 0; i < total; i++) {
        if (i == n) {
            p = getVisitorPointer();
            if (p == 0) {
                break;
            }
        } else {
            p = getDancerPointer(i);
        }
        prev = -1;
        for (j = 0; j < 2; j++) {
            zid = pokemonDataBiosGetZokuseiDataId(p->getPokemonDataPtr(), (u16)j);
            if (j == 1 && zid == prev) {
                break;
            }
            prev = zid;
            if (used[zid]) {
                return false;
            }
            used[zid] = 1;
        }
    }
    return true;
}
#pragma dont_inline reset

Pokemon *CReliveStage::heroWalkReliveCallBack(long steps, bool flag) {
    if (getPassion() == 0) {
        return 0;
    }
    Pokemon *v = getVisitorPointer();
    if (v->getPokemonDataId() == 0xF9) {
        return 0;
    }
    u16 id = pokemonBiosGetDarkpokemonDataId(v);
    if (darkPokemonBiosGetReliveFlag(id)) {
        return 0;
    }
    if (v->getDarkPointDirect() == 0) {
        return 0;
    }
    s32 cur = darkPokemonBiosGetSteps(id);
    if ((u16)cur >= relivehall_data->steps && flag) {
        s32 passion = getPassion();
        pokemonAddDp(v, (f32)-passion);
        darkPokemonBiosSetSteps(id, cur - relivehall_data->steps);
        if (v->getDarkPointDirect() != 0) {
            return 0;
        }
        return v;
    }
    darkPokemonBiosSetSteps(id, (u16)(cur + steps));
    return 0;
}

bool CReliveStage::isReliveReady() {
    Pokemon *v = getVisitorPointer();
    if (!v) {
        return false;
    }
    if (isLugiaReliveReady()) {
        return true;
    }
    return v->getDarkPoint() <= 0.0f && getDancerQuantity() != 0;
}

bool CReliveStage::isLugiaReliveReady() {
    Pokemon *v = getVisitorPointer();
    if (!v) {
        return false;
    }
    bool r = false;
    if (CReliveHall::getPointer()->isReliveReadyDarkLugiaExist() && v->getPokemonDataId() == 0xF9) {
        r = true;
    }
    return r;
}

s32 CReliveStage::getState() {
    if (isReliveReady()) {
        return 3;
    }
    s32 t = getTempo();
    if (t == 0) {
        return 0;
    }
    s32 r = 1;
    if (t == 0x60) {
        r = 2;
    }
    return r;
}

CReliveStage *CReliveHall::getStage(long i) {
    return &stages[i];
}

void CReliveHall::init() {
    CReliveStage *s = stages;
    memset(s, 0, sizeof(CReliveHall));
    u32 i = 0;
    do {
        s->init();
        i++;
        s++;
    } while (i < 9);
}

s32 CReliveHall::getReliveGiveStageQuantity() {
    s32 count = 0;
    for (s32 i = 0; i < 9; i++) {
        CReliveStage *stage = CReliveHall::getPointer()->getStage(i);
        s32 tempo = stage->getTempo();
        bool r = false;
        if (stage->isPokemonZokuseiAllUnique(false) && tempo == 0x60) {
            r = true;
        }
        if (r) {
            count++;
        }
    }
    return count;
}

Pokemon *CReliveHall::heroWalkReliveCallBack(long steps) {
    CReliveStage *s = stages;
    Pokemon *r = 0;
    u32 i = 0;
    do {
        if (!r) {
            r = s->heroWalkReliveCallBack(steps, true);
        } else {
            s->heroWalkReliveCallBack(steps, false);
        }
        i++;
        s++;
    } while (i < 9);
    return r;
}

bool CReliveHall::isReliveReadyPokemonExist() {
    CReliveStage *s = stages;
    u32 i = 0;
    do {
        if (s->isReliveReady()) {
            return true;
        }
        i++;
        s++;
    } while (i < 9);
    return false;
}

s32 CReliveHall::getReliveReadyVisitorQuantity() {
    CReliveStage *s = stages;
    s32 n = 0;
    u32 i = 0;
    do {
        if (s->isReliveReady()) {
            n++;
        }
        i++;
        s++;
    } while (i < 9);
    return n;
}

bool CReliveHall::isReliveReadyDarkLugiaExist()
{
    unsigned long i = 0;
    while (true) {
        Pokemon *visitor = stages[i].getVisitorPointer();
        if (visitor != 0 && visitor->getPokemonDataId() == 0xF9) {
            break;
        }
        if (++i >= 9) {
            return false;
        }
    }
    for (unsigned long j = 0; j < 9; j++) {
        if (stages[j].getTempo() != 0x60) {
            return false;
        }
    }
    return true;
}

CReliveHall *CReliveHall::getPointer() {
    return (CReliveHall *)savedataGetStatus(savedataGetStatus(0, 0), 0x15);
}

void CReliveHall::allocMakeBackup() {
    _pRelivehallCopy = GSmemAllocClr(sizeof(CReliveHall));
    memcpy(_pRelivehallCopy, this, sizeof(CReliveHall));
}

void CReliveHall::checkWithBackupSet() {
    CReliveStage *backup;
    Pokemon *bv;
    CReliveStage *cur;
    s32 offset2;
    Pokemon *v;
    u32 i;
    s32 offset;
    CReliveStage *stage;
    u32 k;
    u16 id;
    bool found;
    u32 j;
    stage = stages;
    i = 0;
    offset = 0;
    do {
        if (memcmp(stage, (u8 *)_pRelivehallCopy + offset, 0x3D8) != 0) {
            v = stage->getVisitorPointer();
            if (v) {
                darkPokemonBiosSetSteps(pokemonBiosGetDarkpokemonDataId(v), 0);
            }
        }
        i++;
        stage++;
        offset += 0x3D8;
    } while (i < 9);
    k = 0;
    offset2 = 0;
    do {
        backup = (CReliveStage *)((u8 *)_pRelivehallCopy + offset2);
        bv = backup->getVisitorPointer();
        if (bv) {
            id = pokemonBiosGetDarkpokemonDataId(bv);
            found = false;
            cur = stages;
            j = 0;
            do {
                v = cur->getVisitorPointer();
                if (v && id == pokemonBiosGetDarkpokemonDataId(v)) {
                    found = true;
                    break;
                }
                j++;
                cur++;
            } while (j < 9);
            if (!found) {
                darkPokemonBiosSetSteps(id, 0);
            }
        }
        k++;
        offset2 += 0x3D8;
    } while (k < 9);
    if (_pRelivehallCopy) {
        GSmemFree(_pRelivehallCopy);
        _pRelivehallCopy = 0;
    }
}

bool CReliveHall::isOpen() {
    return GSflagGet(0x3C4) >= flag_etc->value;
}

// Keep the debug setup loops from hoisting their local Pokemon addresses.
#pragma opt_loop_invariants off
void CReliveHall::debugPokemonSetup(long mode) {
    static f32 _darkRateTbl[2][10]={
        {0,0,0,0,0,0,0,0,0,0},
        {0.1f,0.2f,0.3f,0.4f,0.5f,0.5f,0.5f,0.5f,0.5f,0}
    };
    if(mode==0 || mode==1) {
        memset(this, 0, sizeof(CReliveHall));
        u32 stageIndex = 0;
        CReliveStage *initialStage = stages;
        do {
            initialStage->init();
            ++stageIndex;
            ++initialStage;
        } while (stageIndex < 9);
        for(s32 i=0;i<8;i++) {
            CReliveStage *stage = getStage(i);
            Pokemon pokemon;
            s32 count[10]={4,3,2,1,1,1,1,1,1,0};
            s32 quantity = count[i];
            static u16 tempMaxTbl[4]={185,280,387,306};
            static u16 tempMaxTbl2[3]={390,292,312};
            for(s32 j=0;j<quantity;j++) {
                u16 id;
                if(i==0) id=tempMaxTbl[j];
                else if(i==1) id=tempMaxTbl2[j];
                else id=i * 2 + j;
                menuPocketDebugMakePokemonByID(pokemon,id,false,0.0f);
                stage->putDancer(pokemon);
            }
            static u16 dptbl[9]={68,186,187,188,189,190,191,192,193};
            menuPocketDebugMakePokemonByID(pokemon,dptbl[i],true,_darkRateTbl[mode == 1 ? 0 : 1][i]);
            stage->putVisitor(pokemon);
            stage->pairIndex=0;
        }
        return;
    }
    if(mode==2) {
        memset(this, 0, sizeof(CReliveHall));
        u32 stageIndex = 0;
        CReliveStage *initialStage = stages;
        do {
            initialStage->init();
            ++stageIndex;
            ++initialStage;
        } while (stageIndex < 9);
        for(s32 i=0;i<9;i++) {
            CReliveStage *stage = getStage(i);
            Pokemon pokemon;
            for(s32 j=0;j<4;j++) {
                static u16 tempMaxTbl[4]={185,280,387,306};
                menuPocketDebugMakePokemonByID(pokemon,tempMaxTbl[j],false,0.0f);
                stage->putDancer(pokemon);
            }
            static u16 dptbl[9]={73,1,2,3,4,5,6,7,8};
            menuPocketDebugMakeDarkPokemonByID(pokemon,dptbl[i],_darkRateTbl[1][i]);
            stage->putVisitor(pokemon);
            stage->pairIndex=0;
        }
    }
}

#pragma opt_loop_invariants reset

static u16 jyoutai2levelTbl[4] = {0x43, 0x42, 0x3F, 0x41};

static inline ReliveHallAisyou getZokuseiAisyou(long attack, long defense)
{
    if (attack == 0 && defense == 0) {
        return RELIVE_HALL_AISYOU_BEST;
    }
    int joutai = zokuseiGetWazaJoutai(attack, defense);
    for (int i = 0; i < sizeof(jyoutai2levelTbl) / sizeof(jyoutai2levelTbl[0]); i++) {
        if (joutai == jyoutai2levelTbl[i]) {
            int aisyou = i - 1;
            return (ReliveHallAisyou)(aisyou < 0 ? RELIVE_HALL_AISYOU_POOR : aisyou);
        }
    }
    return RELIVE_HALL_AISYOU_UNKNOWN;
}

ReliveHallAisyou reliveHallPokemonToAisyou(Pokemon *pokemon, Pokemon *partner)
{
    Pokemon *pair[2];
    pair[0] = pokemon;
    pair[1] = partner;
    if (pokemon == 0 || partner == 0) {
        return RELIVE_HALL_AISYOU_MISSING;
    }
    int zokusei[2][2];
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            zokusei[i][j] = (u8)pokemonDataBiosGetZokuseiDataId(pair[i]->getPokemonDataPtr(), j);
        }
    }
    ReliveHallAisyou best = RELIVE_HALL_AISYOU_POOR;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            int attack = zokusei[0][i];
            int defense = zokusei[1][j];
            ReliveHallAisyou aisyou = getZokuseiAisyou(attack, defense);
            if (best < aisyou) {
                best = aisyou;
            }
        }
    }
    return best;
}

namespace {
void _heroCallBackFunc(long, FootStepCounter, long steps) {
    if (GSflagGet(0x3C4) >= flag_etc->value) {
        Pokemon *p = CReliveHall::getPointer()->heroWalkReliveCallBack(steps);
        if (p) {
            reliveHallInfomationPokemonDP0(p);
        }
    }
}
}

extern "C" void reliveHallInfomationPokemonDP0(Pokemon *p) {
    if (!darkPokemonBiosGetInformationFlag(pokemonBiosGetDarkpokemonDataId(p))) {
        darkPokemonWhere place;
        u8 slot;
        heroMoveInitEvent();
        heroMoveSetColision(1);
        GSthreadSwitch();
        p->getDarkPokemon()->getPlace(place, slot);
        menuScriptInfoRelive(p, place != place3, place);
        heroMoveTermEvent();
    }
}

extern "C" void reliveHallCallBackInit(void) {
    _heroCallBackHandle = heroMoveAddStepCallback(_heroCallBackFunc, 0);
}

extern "C" void reliveHallDebugPokemonSetup(long arg) {
    CReliveHall::getPointer()->debugPokemonSetup(arg);
}
