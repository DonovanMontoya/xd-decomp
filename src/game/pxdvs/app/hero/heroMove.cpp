#include <game/pxdvs/GSAPI/GSgfxM/video.hpp>
#pragma defer_codegen on
#pragma dollar_identifiers on

#include <game/maximum/GSAPI/baselib/math_support.h>
#include <game/pxdvs/GSAPI/GScolsys/GScolsys2Walk.hpp>
#include <game/pxdvs/app/hero/heroMovePrivate.hpp>

struct FOOTSTEP {
    f32 speed[4];
    GSvec positions[4];
};

struct _GSmodel;

static HeroMoveWork HeroMove;
static FloorModuleInterface _floorModuleHero;

extern "C" {
s32 heroMoveGetLeader();
void heroMoveCallStepCallback(FootStepCounter counter, s32 amount);
void PSVECAdd(GSvec*, GSvec*, GSvec*);
s32 GScolsys2CheckGetEventID(GSvec*, GSvec*, HeroMoveQueuedEvent*);
double sin(double);
double cos(double);
void GSthreadSwitch();
f32 timeGetLastFrameSec();
void fadeEffectDokuStart();
void heroMoveInitEvent();
void heroMoveTermEvent();
void* pokemonBiosGetNicknamePtr(Pokemon*);
void msgctrlSetValue(u32, void*);
void winMsgOpenField(u32, u32, u32);
void winMsgCloseField(u32);
u32 getHp__7PokemonCFv(const Pokemon*);
u32 heroGetObjID(void*);
u32 floorGetNextFloorID();
s32 menuCBBios_GetToolBattleTrainerKind();
u8 GSfloorIsPop();
void peopleOpen(u32, u32, u32);
void GSmodelEnableAnimBlend(void*);
void peopleAddCollision(u32, u32);
void peopleSetFlags(u32, u32, u32);
void peopleSetNeckLimitHold(u32, u32, u8);
void peopleSetRot(u32, u32, GSvec*);
void heroSetFollowerWithID(u8, u8);
s8 GSinputGetLeftStickXData(s32, s32);
s8 GSinputGetLeftStickYData(s32, s32);
s8 GSinputGetRightStickXData(s32, s32);
s8 GSinputGetRightStickYData(s32, s32);
void* GSmodelGetPart(_GSmodel*,s32);
void GSpartGetTransform(void*,GSvec*,GSvec*,GSvec*);
void GSpartFree(void*);
f32 cameraGetRotY();
f32 peopleGetBlendFactor(f32,f32,f32);
void peopleRotateToAngle(u32,u32,f32,f32);
void peopleMoveForward(u32,u32,f32);
void peopleRotateStop(u32,u32);
f32 peopleInfoBiosGetColBallSize(void*);
bool GScolsys2HitCollision(GSvec*,GSvec*,f32,GSvec*);
void PSVECScale(GSvec*,GSvec*,f32);
s32 GScolsys2HumanCollision(void*,GSvec*,GSvec*,s32);
tagPeopleWork* peopleTalkCheck(u32,u32,f32,f32);
void GSinputResetLeftSmoothing(u32,s32,s32);
void GSinputResetRightSmoothing(u32,s32,s32);
void peopleGetNeckPos(u32,u32,GSvec*);
void peopleRotateToXYZ(u32,u32,f32,f32,f32,f32);
u8 peopleCheckTresure(u32,u32);
void floorEventCtrlTresure(u32,u32,s32);
void peopleBlockMoveScript(u32);
void peopleUnblockMoveScript(u32);
void peopleWalkPause(u32,u32,s32);
s32 peopleGetTalkSctID(u32,u32);
void peopleWalkPauseTalkMode(u32,u32,s32);
void floorExecScriptRes(s32,u32,u32);
void peopleTalkMsgEnd(u32,u32);
u8 peopleBiosCheckFlag(void*,u32);
f32 peopleVecCalcRotY(GSvec*,GSvec*,f32);
f32 GScolsys2HumanGetWalkHeight(GSvec*);
void peopleMoveAlongAngle(u32,u32,f32,f32);
void PSVECNormalize(GSvec*,GSvec*);
u8 heroMoveCallStepCallbackAll();
u32 heroMoveGetKenObjID();
u8 heroMoveChkHinderClear(s32 member);

static f32 radius_fix$2457;
static s8 init$2458;
static f32 len_fix$2474;
static s8 init$2475;
}

static void _heroMoveInitialize(unsigned int, FloorEnterMode mode);
static void _closeHeroThread();
static const char* _heroMoveGetModuleName();
static tagPeopleWork* _heroGetPeople(HEROMOVE_MEMBER member);
static u8 isStoryMode();
static void _setStickData(s8 a, s8 b, s8 c, s8 d);
static u32 getEquipItemEffect(u16 item);
static void initFootWork(FOOTWORK* w);
static void setRot(HEROMOVE_MEMBER member, GSvec* rot);
static void getRot(GSvec* rot, HEROMOVE_MEMBER member);
static void* getModel(HEROMOVE_MEMBER member);
static void getPos(GSvec* pos, HEROMOVE_MEMBER member);
static void setPos(HEROMOVE_MEMBER member, GSvec* pos);
static void setDisp(HEROMOVE_MEMBER member, bool disp);
static void initLeaderLog();
static f32 GSvecDistanceXZ(GSvec* a, GSvec* b);
static void updateAnimation(f32 rate, HEROMOVE_MEMBER member);
static void updateMotion(HEROMOVE_MEMBER member, f32 rate);
static void actionFriendSet(Pokemon* pokemon, u16 level);
static bool getLeaderLog(GSvec* out, int index);
static void initHeroMove();
static void cbTsureFriend(long, FootStepCounter counter, long amount);
static void remakeFormation();
static void _heroMoveFinalize(unsigned int floorId, FloorEnterMode);
static f32 moveLeader(HEROMOVE_MEMBER member);
static void proc1Step(f32 dt);
static f32 moveLeaderPosition(HEROMOVE_MEMBER member);
static void _heroMoveSlowStopFactor(float factor, bool moveFollowers);
static void cbPoison(long, FootStepCounter counter, long);
static void initFloor();
static void _getStickData(s8& x, s8& y, s8& rawX, s8& rawY);
static void updateLeaderMovement(HEROMOVE_MEMBER member,float* movement);
static u8 updateChat(HEROMOVE_MEMBER member);
static void procStep(HEROMOVE_MEMBER member);
static f32 moveParty(HEROMOVE_MEMBER member);

static bool getResID(unsigned long* group, unsigned long* res, HEROMOVE_MEMBER member) {
    unsigned long ids[4] = {0x64, 0x65, 0x68, 0x69};
    if (member < 0 || member >= 4) {
        return false;
    }
    *group = 0;
    *res = ids[member];
    return true;
}

static s32 getObjID(HEROMOVE_MEMBER member) {
    unsigned long group;
    unsigned long res;
    void* people;
    if (!getResID(&group, &res, member)) {
        return -1;
    }
    people = peopleSearchID(peopleGetHumanID(group, res));
    if (people == 0) {
        return -1;
    }
    return *(s32*)((u8*)people + 0x1C);
}

static void* getHumanPeople(HEROMOVE_MEMBER member) {
    unsigned long group;
    unsigned long res;
    getResID(&group, &res, member);
    return peopleSearchID(peopleGetHumanID(group, res));
}

extern "C" void heroMoveAllInit() {
    initHeroMove();
    heroMoveJoinMember(0);
    heroMoveAppointLeader(0);
    HeroMove.footsteps.distance = 0.0f;
    HeroMove.state.autoEvent[0] = 0;
    HeroMove.footsteps.callbacks[0].fn = 0;
    HeroMove.footsteps.callbacks[1].fn = 0;
    HeroMove.footsteps.callbacks[2].fn = 0;
    HeroMove.footsteps.callbacks[3].fn = 0;
    HeroMove.footsteps.callbacks[4].fn = 0;
    HeroMove.footsteps.callbacks[5].fn = 0;
    HeroMove.footsteps.callbacks[6].fn = 0;
    HeroMove.footsteps.callbacks[7].fn = 0;
    HeroMove.footsteps.poisonSteps = 0;
    heroMoveAddStepCallback(cbPoison, 0);
    HeroMove.footsteps.friendshipSteps = 0;
    heroMoveAddStepCallback(cbTsureFriend, 0);
    HeroMove.state.stickOverride = 0;
    HeroMove.state.stepPool[0] = 0;
    HeroMove.state.stepPool[1] = 0;
    HeroMove.state.stepPool[2] = 0;
    HeroMove.state.stepPool[3] = 0;
    HeroMove.state.analog.init();
    FloorModuleInterface_clear(&_floorModuleHero);
    _floorModuleHero.pre = _heroMoveInitialize;
    _floorModuleHero.post = _heroMoveFinalize;
    _floorModuleHero.getName = _heroMoveGetModuleName;
    floorRegisterModule(0x80, 0, &_floorModuleHero);
}

extern "C" void fn_80151F6C() {
    HeroMove.state.stepPool[0] = 0;
    HeroMove.state.stepPool[1] = 0;
    HeroMove.state.stepPool[2] = 0;
    HeroMove.state.stepPool[3] = 0;
}

static void initHeroMove() {
    HeroMove.members[0].flags = 0;
    HeroMove.members[1].flags = 0;
    HeroMove.members[2].flags = 0;
    HeroMove.members[3].flags = 0;
    HeroMove.leader = 0;
    HeroMove.state.lockFrame = 0;
    HeroMove.state.stickOverride = 0;
    HeroMove.state.analog.init();
}

extern "C" void heroMoveSyncWithHero() {
    u8 join = 0;
    if (isStoryMode()) {
        if (heroGetStatus(0, 0x18, 0) != 0) {
            join = 1;
        }
    }
    if (join) {
        heroMoveJoinMember(1);
    } else {
        heroMoveDismissMember(1);
    }
}

extern "C" s32 heroMoveInit(GSvec* position, GSvec* rotation) {
    s32 animationIndex;
    void* models[4];
    if (!GSfloorIsPop()) {
        u32 id = heroMoveGetKenObjID();
        peopleOpen(0, 0x64, id);
        peopleOpen(0, 0x65, 0x16C70400);
        peopleOpen(0, 0x68, 0x195B0400);
        peopleOpen(0, 0x69, 0x19540400);
    }
    for (s32 i = 0; i < 4; ++i) {
        models[i] = getModel((HEROMOVE_MEMBER)i);
        if (models[i]) GSmodelEnableAnimBlend(models[i]);
    }
    peopleAddCollision(0, 0x64);
    peopleAddCollision(0, 0x65);
    peopleAddCollision(0, 0x68);
    peopleAddCollision(0, 0x69);
    if (!GSfloorIsPop()) {
        peopleSetFlags(0, 0x64, 0x40000F00);
        peopleSetFlags(0, 0x65, 0x701);
        peopleSetFlags(0, 0x68, 0x701);
        peopleSetFlags(0, 0x69, 0x701);
    }
    peopleSetNeckLimitHold(0, 0x65, 1);
    peopleSetNeckLimitHold(0, 0x68, 1);
    peopleSetNeckLimitHold(0, 0x69, 1);
    if (!GSfloorIsPop()) {
        peopleSetPos(0, 0x64, position);
        peopleSetRot(0, 0x64, rotation);
    }
    animationIndex = 0;
    do {
        updateAnimation(0.0f, (HEROMOVE_MEMBER)animationIndex);
        ++animationIndex;
    } while (animationIndex < 4);
    initFloor();
    initLeaderLog();
    HeroMove.state.eventCount1 = 0;
    HeroMove.state.eventCount2 = 0;
    HeroMove.state.eventCount3 = 0;
    HeroMove.state.lockFrame = 0;
    HeroMove.state.analog.init();
    Hero* hero = Hero::getHeroPtr();
    u8 follower = hero->getFollowerID();
    u8 level = hero->getFollowerModelLevel();
    if (follower) {
        heroMoveJoinMember(follower);
        heroSetFollowerWithID(follower, level);
    } else {
        heroMoveDismissMember(1);
        heroMoveDismissMember(2);
        heroMoveDismissMember(3);
    }
    return 0;
}

extern "C" u32 heroMoveGetKenObjID() {
    u32 floors[20] = {0x20, 0x17, 0x21, 0x18, 0x22, 0x19, 0x11, 0x1A, 0x12, 0x1B,
                      0x13, 0x1C, 0x0C, 0x1D, 0x0D, 0x1E, 0x0E, 0x1F, 0x0F, 0x10};
    struct TrainerModel { s32 kind; u32 id; } models[5] = {
        {0, 0x16C90400}, {1, 0x16C90400}, {2, 0x16C90400}, {3, 0x16C90400}, {4, 0x16C90400}
    };
    if (isStoryMode()) return heroGetObjID(0);
    u32 floor = floorGetNextFloorID();
    s32 i;
    for (i = 0; i < 20; ++i) if (floor == floors[i]) break;
    if (i >= 20) return heroGetObjID(0);
    s32 kind = menuCBBios_GetToolBattleTrainerKind();
    for (i = 0; i < 5; ++i) if (kind == models[i].kind) break;
    return models[i].id;
}

static void initFloor() {
    GSvec rotation, position, followerPosition;
    GSwalkHit heights[8];
    s32 i;
    if (!GSfloorIsPop()) {
        getPos(&position, (HEROMOVE_MEMBER)heroMoveGetLeader());
        getRot(&rotation, (HEROMOVE_MEMBER)heroMoveGetLeader());
        f32 sx, cx, dx, dz;
        sx = sin(rotation.param2);
        cx = cos(rotation.param2);
        dx = -sx;
        followerPosition.param2 = position.param2;
        dz = -cx;
        f32 distance = 10.0f;
        for (i = 0; i < 4; ++i) {
            if (heroMoveIsMember(i) && i != heroMoveGetLeader()) {
                followerPosition.param1 = dx * distance + position.param1;
                followerPosition.param2 = position.param2;
                followerPosition.param3 = dz * distance + position.param3;
                s32 count = GScolsys2WalkGetHeight(&followerPosition, heights);
                if (count > 0) {
                    if (count >= 2) {
                        f32 height;
                        f32 highest;
                        f32 closest;
                        s32 j;
                        s32 found;
                        closest = -1000000.0f;
                        highest = closest;
                        found = 0;
                        for (j = 0; j < count; ++j) {
                            height = heights[j].height;
                            if (highest < height) highest = height;
                            if (!(height - followerPosition.param2 >= 100.0f) && closest < height) {
                                closest = height;
                                found = 1;
                            }
                        }
                        if (found) followerPosition.param2 = closest;
                        else followerPosition.param2 = highest;
                    } else {
                        followerPosition.param2 = heights[0].height;
                    }
                }
                distance += 10.0f;
                setPos((HEROMOVE_MEMBER)i, &followerPosition);
                setRot((HEROMOVE_MEMBER)i, &rotation);
            }
        }
    }
    setDisp(HEROMOVE_MEMBER_0, heroMoveIsMember(0));
    if (!GSfloorIsPop()) {
        for (i = 1; i < 4; ++i) setDisp((HEROMOVE_MEMBER)i, heroMoveIsMember(i));
    }
    for (i = 0; i < 4; ++i) initFootWork(&HeroMove.members[i].footWork);
    for (i = 0; i < 4; ++i) {
        if (heroMoveIsMember(i)) heroMoveSetNeckMode(i, heroMoveGetNeckMode(i));
    }
    HeroMove.members[0].field0C = 300;
    HeroMove.members[1].field0C = 300;
    HeroMove.members[2].field0C = 300;
    HeroMove.members[3].field0C = 300;
    HeroMove.footsteps.distance = 0.0f;
}

static void initLeaderLog() {
    HeroMove.leaderLog.field00 = 0;
    HeroMove.leaderLog.count = 0;
}

static void updateLeaderLog() {
    GSvec previous,current;
    u8 append=0;
    getPos(&current,(HEROMOVE_MEMBER)heroMoveGetLeader());
    if(getLeaderLog(&previous,1)) {
        f32 x=previous.param1-current.param1;
        f32 z=previous.param3-current.param3;
        f32 xs=x*x,zs=z*z;
        f32 mag=xs+zs;
        if(mag>0.0f) {
            f64 guess=__frsqrte((f64)mag);
            guess=0.5*guess*(3.0-guess*guess*mag);
            guess=0.5*guess*(3.0-guess*guess*mag);
            guess=0.5*guess*(3.0-guess*guess*mag);
            mag=(f32)(mag*guess);
        } else if(mag<0.0)mag=__float_nan[0];
        else {
            s32 classification;
            f32 classifyValue=mag;
            switch(*(s32*)&classifyValue & 0x7F800000) {
            case 0x7F800000: if(*(s32*)&classifyValue & 0x7FFFFF)classification=1;else classification=2;break;
            case 0: if(*(s32*)&classifyValue & 0x7FFFFF)classification=5;else classification=3;break;
            default: classification=4;break;
            }
            if(classification==1)mag=__float_nan[0];
        }
        if(mag>1.0f)append=1;
    } else append=1;
    if(append) {
        for(s32 i=58;i>=0;i--) {
            HeroMove.leaderLog.positions[i + 1].param1 = HeroMove.leaderLog.positions[i].param1;
            HeroMove.leaderLog.positions[i + 1].param2 = HeroMove.leaderLog.positions[i].param2;
            HeroMove.leaderLog.positions[i + 1].param3 = HeroMove.leaderLog.positions[i].param3;
        }
        HeroMove.leaderLog.field00 = 0;
        HeroMove.leaderLog.positions[0].param1 = current.param1;
        HeroMove.leaderLog.positions[0].param2 = current.param2;
        HeroMove.leaderLog.positions[0].param3 = current.param3;
        if (HeroMove.leaderLog.count < 60) {
            ++HeroMove.leaderLog.count;
        }
    }
}

static bool getLeaderLog(GSvec* out, int index) {
    if (index >= HeroMove.leaderLog.count) {
        return false;
    }
    if (index >= 0x3C) {
        return false;
    }
    out->param1 = HeroMove.leaderLog.positions[index].param1;
    out->param2 = HeroMove.leaderLog.positions[index].param2;
    out->param3 = HeroMove.leaderLog.positions[index].param3;
    return true;
}

extern "C" bool heroMoveAppointLeader(s32 member) {
    if (!heroMoveIsMember(member)) {
        return false;
    }
    HeroMove.leader = member;
    if (heroMoveGetNeckMode(member) == 1) {
        heroMoveSetNeckMode(member, 0);
    }
    remakeFormation();
    initLeaderLog();
    return true;
}

extern "C" s32 heroMoveGetLeader() {
    return HeroMove.leader;
}

extern "C" s32 heroMoveJoinMember(s32 member) {
    Hero* hero;
    HeroMoveMember* m;
    if (member < 0 || member >= 4) {
        return 0;
    }
    if (heroMoveIsMember(member)) {
        return 1;
    }
    hero = Hero::getHeroPtr();
    hero->setFollowerGrpID(0);
    switch (member) {
    case 1:
        hero->setFollowerResID(0x65);
        hero->setFollowerID(1);
        break;
    case 2:
        hero->setFollowerResID(0x68);
        hero->setFollowerID(2);
        break;
    case 3:
        hero->setFollowerResID(0x69);
        hero->setFollowerID(3);
        break;
    }
    HeroMove.members[member].flags = HeroMove.members[member].flags | 1;
    heroMoveSetNeckMode(member, 1);
    remakeFormation();
    setDisp((HEROMOVE_MEMBER)member, true);
    return 1;
}

extern "C" s32 heroGetFollower() {
    tagPeopleWork* people;
    Hero* hero;
    hero = Hero::getHeroPtr();
    people = peopleGet(hero->getFollowerGrpID(), hero->getFollowerResID());
    if (people == 0) {
        return 0;
    }
    if (people->used == 0) {
        return 0;
    }
    if (people->visible == 0) {
        return 0;
    }
    if (people->object == 0) {
        return 0;
    }
    switch (hero->getFollowerResID()) {
    case 0x65:
        return HeroMove.members[1].flags & 1;
    case 0x68:
        return (HeroMove.members[2].flags & 1) ? 2 : 0;
    case 0x69:
        return (HeroMove.members[3].flags & 1) ? 3 : 0;
    default:
        return 0;
    }
}

extern "C" s32 heroMoveDismissMember(s32 member) {
    if (member < 0 || member >= 4) {
        return 0;
    }
    if (member == heroMoveGetLeader()) {
        return 0;
    }
    HeroMove.members[member].flags = HeroMove.members[member].flags & 0xFFFE;
    remakeFormation();
    return 1;
}

static void remakeFormation() {
    f32 d = 12.0f;
    s32 i;
    HeroMove.members[HeroMove.leader].dist = 0.0f;
    for (i = 0; i < 4; i++) {
        if ((HeroMove.members[i].flags & 1) && HeroMove.leader != i) {
            HeroMove.members[i].dist = d;
            d += 12.0f;
        }
    }
}

extern "C" bool heroMoveIsMember(s32 member) {
    if (member < 0 || member >= 4) {
        return false;
    }
    return HeroMove.members[member].flags & 1;
}

extern "C" s32 heroMoveSetNeckMode(s32 member, s32 mode) {
    unsigned long group;
    unsigned long res;
    if (mode < 0 || mode >= 2) {
        return 0;
    }
    if (!heroMoveIsMember(member)) {
        return 0;
    }
    getResID(&group, &res, (HEROMOVE_MEMBER)member);
    switch (HeroMove.members[member].neckMode) {
    case 1:
        peopleRemoveNeckTarget(group, res, 1.0f);
    }
    switch (mode) {
    case 1:
        peopleSetNeckTargetHero(group, res);
    }
    HeroMove.members[member].neckMode = mode;
    return 1;
}

extern "C" s32 heroMoveGetNeckMode(s32 member) {
    if (heroMoveIsMember(member)) {
        return HeroMove.members[member].neckMode;
    }
    return 2;
}

extern "C" bool heroMoveGetResID(unsigned long* group, unsigned long* res, HEROMOVE_MEMBER member) {
    return getResID(group, res, member);
}

extern "C" s32 heroMoveMain() {
    u32 handled = 0;
    int i;
    if (!HeroMove.state.started) {
        HeroMove.state.started = 1;
    }
    if (dbgMenuIsOpen()) {
        return 0;
    }
    if (menuIsCheck(0x23)) {
        return 0;
    }
    if (floorGetFloorState() == 2 || floorGetFloorState() == 6) {
        return 0;
    }
    if (cameraGetType() == 6) {
        return 0;
    }
    if (menuIsCheck(0xA)) {
        return 0;
    }
    if (HeroMove.state.lockFrame > 0) {
        HeroMove.state.lockFrame--;
        return 0;
    }
    HeroMove.state.frameCounter = pokecoloFrameCounter;
    unsigned long group;
    unsigned long id;
    heroMoveGetResID(&group, &id, (HEROMOVE_MEMBER)heroMoveGetLeader());
    if (peopleCheckFlag(group, id, 0x80000000)) {
        return 0;
    }
    u32 script = HeroMove.state.autoEvent[0];
    if (script != 0) {
        HeroMove.state.autoEvent[0] = 0;
        floorExecScriptInteger(script, HeroMove.state.autoEvent[1], HeroMove.state.autoEvent[2], HeroMove.state.autoEvent[3], HeroMove.state.autoEvent[4]);
        return 0;
    }
    if (heroMoveCallStepCallbackAll()) {
        return 0;
    }
    for (i = 0; i < HeroMove.state.eventCount3; i++) {
        handled += floorEventExecScript(3, HeroMove.state.events3[i].eventID);
    }
    for (i = 0; i < HeroMove.state.eventCount2; i++) {
        handled += floorEventExecScript(2, HeroMove.state.events2[i].eventID);
    }
    for (i = 0; i < HeroMove.state.eventCount1; i++) {
        handled += floorEventExecScript(1, HeroMove.state.events1[i].eventID);
    }
    HeroMove.state.eventCount1 = 0;
    HeroMove.state.eventCount2 = 0;
    HeroMove.state.eventCount3 = 0;
    if (HeroMove.state.autoEvent[0] != 0) {
        return 0;
    }
    if (!gimmickBoxIsGimmickMoving() && handled == 0 && !peopleCheckFlag(group, id, 0x80000000)) {
        if (GSinputButtonsPressed(1) & GSinputButtonsChanged(1) & 0x1C00) {
            FloorBgmMask* mask = floorSound_getBgmMaskObj();
            if (mask != 0) {
                mask->stopMask();
            }
            menuFieldMain(0);
            return 0;
        }
    }
    if ((u32)(pokecoloFrameCounter - HeroMove.state.frameCounter) > 5) {
        HeroMove.state.analog.init();
    }
    f32 moved = moveLeader((HEROMOVE_MEMBER)heroMoveGetLeader());
    procStep((HEROMOVE_MEMBER)heroMoveGetLeader());
    proc1Step(moved);
    return 0;
}

static f32 moveLeader(HEROMOVE_MEMBER member) {
    u32 changed = GSinputButtonsChanged(1);
    u32 pressed = GSinputButtonsPressed(1);
    if ((pressed & changed & 0x100) && updateChat(member) != 0) {
        return 0.0f;
    }
    return moveLeaderPosition(member);
}

static f32 moveLeaderPosition(HEROMOVE_MEMBER member) {
    f32 dist;
    GSvec prev;
    GSvec cur;
    GSvec delta;
    float move;
    unsigned long group;
    unsigned long res;
    f32 rateF = GSgfxVideoGetVsyncRate();
    f32 frameTime = (f32)timeGetLastFrameTime();
    f32 step = (30.0f * frameTime) / rateF;
    getPos(&prev, member);
    updateLeaderMovement(member, &move);
    getPos(&cur, member);
    PSVECSubtract(&cur, &prev, &delta);
    getResID(&group, &res, member);
    dist = PSVECMag(&delta);
    if (step == 0.0f) {
        updateMotion(member, 0.0f);
    } else {
        updateMotion(member, dist / step);
    }
    updateLeaderLog();
    return dist;
}

static void updateLeaderMovement(HEROMOVE_MEMBER member,float* movement) {
    unsigned long group,res;
    s8 x,y,rx,ry;
    GSresGetResource(0,2);
    getResID(&group,&res,member);
    getModel(member);
    _getStickData(x,y,rx,ry);
    if(!gimmickBoxIsGimmickMoving()) {
        if(x || y) {
            if(x>56)x=56;else if(x<-56)x=-56;
            if(y>56)y=56;else if(y<-56)y=-56;
            f32 mag,ax,ay;
            ax=(f32)(x>0?x:-x)/28.0f;
            ay=(f32)(y>0?y:-y)/28.0f;
            mag=ax*ax+ay*ay;
        if(mag>0.0f) {
            f64 guess=__frsqrte((f64)mag);
            guess=0.5*guess*(3.0-guess*guess*mag);
            guess=0.5*guess*(3.0-guess*guess*mag);
            guess=0.5*guess*(3.0-guess*guess*mag);
            mag=(f32)(mag*guess);
        } else if(mag<0.0)mag=__float_nan[0];
        else {
            s32 classification;
            f32 classifyValue=mag;
            switch(*(s32*)&classifyValue & 0x7F800000) {
            case 0x7F800000: if(*(s32*)&classifyValue & 0x7FFFFF)classification=1;else classification=2;break;
            case 0: if(*(s32*)&classifyValue & 0x7FFFFF)classification=5;else classification=3;break;
            default: classification=4;break;
            }
            if(classification==1)mag=__float_nan[0];
        }
            *movement=mag;
            if(*movement>2.0f)*movement=2.0f;
            if(rx<=-2 || rx>=2 || ry<=-2 || ry>=2) {
                f32 angle;
                if(ay<0.001f)angle=1.5707964f;
                else {
                    f32 ratio=ax/ay;
                    if(ratio>5.0f)ratio=5.0f;
                    angle=1.5707964f*(f32)sin(ratio/3.1830988f);
                }
                f32 rotation;
                if(y>=0)rotation=angle;else rotation=3.1415927f-angle;
                if(x<0) {
                    if(y>=0)rotation=3.1415927f+(3.1415927f-angle);
                    else rotation=3.1415927f+angle;
                }
                peopleRotateToAngle(group,res,rotation+cameraGetRotY(),*movement);
            }
            u8* people=(u8*)peopleSearchID(peopleGetHumanID(group,res));
            if(*movement<1.0f)*movement=*(f32*)(people+0x20)*peopleGetBlendFactor(*movement,0.0f,1.0f);
            else {
                f32 blend=peopleGetBlendFactor(*movement,1.0f,2.0f);
                *movement=(1.0f-blend)**(f32*)(people+0x20)+blend**(f32*)(people+0x24);
            }
            peopleMoveForward(group,res,*movement);
        } else {
            *movement=0.0f;
            peopleRotateStop(group,res);
        }
    }
}

extern "C" void heroMoveMoveParty() {
    s32 i = 0;
    do {
        if (heroMoveIsMember(i)) {
            if (i != heroMoveGetLeader()) {
                moveParty((HEROMOVE_MEMBER)i);
            }
        }
        i++;
    } while (i < 4);
}

static f32 moveParty(HEROMOVE_MEMBER member) {
    GSvec destination;
    GSvec direction;
    GSvec closeDirection;
    GSvec difference;
    GSvec added;
    s8 x,y,rx,ry;
    tagPeopleWork* current=_heroGetPeople(member);
    if (!current) return 0.0f;
    if (current->attachIndex>0) {
        HeroMove.leaderLog.count = 0;
        return 0.0f;
    }
    tagPeopleWork* leader=peopleGet(0,0x64);
    if (!leader) return 0.0f;
    Hero* hero=Hero::getHeroPtr();
    tagPeopleWork* follower=peopleGet(hero->getFollowerGrpID(),hero->getFollowerResID());
    if (!follower) return 0.0f;
    if (peopleBiosCheckFlag(follower,0x80000000)) return 0.0f;
    GSvec* leaderPosition = peopleBiosGetPosPtr(leader);
    GSvec* position = peopleBiosGetPosPtr(follower);
    s32 followerID=heroGetFollower();
    if (!followerID) return 0.0f;
    if (heroMoveChkHinderClear(followerID) && !follower->followerMotion) HeroMove.leaderLog.count = 0;
    if (!init$2458) { init$2458=1;radius_fix$2457=3.0f; }
    for(s32 i=0;i<HeroMove.leaderLog.count;i++) {
        if(PSVECDistance(position,&HeroMove.leaderLog.positions[i])<radius_fix$2457) {
            HeroMove.leaderLog.count = i + 1;
            break;
        }
    }
    if(current->followerMotion) return 0.0f;
    s32 count=HeroMove.leaderLog.count;
    if(count>0) {
        GSvec* point=&HeroMove.leaderLog.positions[count - 1];
        destination.param1=point->param1;destination.param2=point->param2;destination.param3=point->param3;
    }
    else {
        PSVECSubtract(position,leaderPosition,&difference);
        direction.param1=difference.param1;direction.param2=difference.param2;direction.param3=difference.param3;
        u8 zero;
        if(!(direction.param1<0.00001f) || !(direction.param1>-0.00001f) ||
           !(direction.param2<0.00001f) || !(direction.param2>-0.00001f) ||
           !(direction.param3<0.00001f) || !(direction.param3>-0.00001f)) zero=0;
        else zero=1;
        if(zero) {
            direction.param1=0.0f;direction.param2=0.0f;direction.param3=1.0f;
        }
        PSVECNormalize(&direction,&direction);
        PSVECScale(&direction,&direction,10.950001f);
        PSVECAdd(leaderPosition,&direction,&added);
        destination.param1=added.param1;destination.param2=added.param2;destination.param3=added.param3;
    }
    GSvecDistanceXZ(position,&destination);
    f32 distance=GSvecDistanceXZ(position,leaderPosition);
    _getStickData(x,y,rx,ry);
    if(!init$2475) { init$2475=1;len_fix$2474=0.5f; }
    if(distance<12.0f-len_fix$2474 && !x && !y && !rx && !ry) return 0.0f;
    follower->walkTarget.param1=destination.param1;
    follower->walkTarget.param2=destination.param2;
    follower->walkTarget.param3=destination.param3;
    f32 movementAngle=peopleVecCalcRotY(position,&follower->walkTarget,0.0f);
    f32 facingAngle=peopleVecCalcRotY(position,leaderPosition,0.0f);
    f32 speed;
    if(distance<=12.0f) {
        PSVECSubtract(position,leaderPosition,&closeDirection);
        if(distance<0.00001f && distance>-0.00001f) {
            closeDirection.param1=0.0f;closeDirection.param2=0.0f;closeDirection.param3=10.950001f;
        } else {
            closeDirection.param2=0.0f;
            PSVECNormalize(&closeDirection,&closeDirection);
            PSVECScale(&closeDirection,&closeDirection,10.950001f);
        }
        PSVECAdd(leaderPosition,&closeDirection,&follower->walkTarget);
        follower->walkTarget.param2=GScolsys2HumanGetWalkHeight(&follower->walkTarget);
        movementAngle=peopleVecCalcRotY(position,&follower->walkTarget,0.0f);
        if(distance<9.900001f) {
            if(distance<=9.0f) speed=leader->unknown2C;
            else speed=leader->unknown2C*peopleGetBlendFactor(distance,9.900001f,9.0f);
        } else speed=0.0f;
    } else if(distance<18.0f) {
        speed=leader->unknown24*peopleGetBlendFactor(distance,12.0f,18.0f);
    } else speed=leader->unknown24;
    peopleRotateToAngle(hero->getFollowerGrpID(),hero->getFollowerResID(),facingAngle,20.0f);
    peopleMoveAlongAngle(hero->getFollowerGrpID(),hero->getFollowerResID(),speed,movementAngle);
    return GSvecDistanceXZ(peopleBiosGetPosPtr(follower), peopleBiosGetPrevPosPtr(follower));
}

static void* getModel(HEROMOVE_MEMBER member) {
    unsigned long group;
    unsigned long res;
    getResID(&group, &res, member);
    return GSresGetResource(group, res);
}

static void setDisp(HEROMOVE_MEMBER member, bool disp) {
    unsigned long group;
    unsigned long res;
    getResID(&group, &res, member);
    peopleSetDisp(group, res, disp);
}

static void updateMotion(HEROMOVE_MEMBER member, f32 rate) {
    getModel(member);
    updateAnimation(rate, member);
}

extern "C" void heroMoveGetHeroPos(GSvec* pos) {
    getPos(pos, (HEROMOVE_MEMBER)heroMoveGetLeader());
}

extern "C" void heroMoveGetHeroRot(GSvec* rot) {
    getRot(rot, (HEROMOVE_MEMBER)heroMoveGetLeader());
}

static void getPos(GSvec* pos, HEROMOVE_MEMBER member) {
    void* model = getModel(member);
    if (model != 0) {
        GSmodelGetPosition(model, pos);
    }
}

static void setPos(HEROMOVE_MEMBER member, GSvec* pos) {
    unsigned long group;
    unsigned long res;
    getResID(&group, &res, member);
    peopleSetPos(group, res, pos);
}

static void getRot(GSvec* rot, HEROMOVE_MEMBER member) {
    GSmodelGetRotation(getModel(member), rot);
}

static void setRot(HEROMOVE_MEMBER member, GSvec* rot) {
    GSmodelSetRotation(getModel(member), rot);
}

static f32 getDiffAng(f32 target, f32 current) {
    f32 difference = target - current;
    if (difference < -3.1415927f) {
        difference += 6.2831855f;
    } else if (difference > 3.1415927f) {
        difference -= 6.2831855f;
    }
    return difference;
}

static void updateAnimation(f32 rate, HEROMOVE_MEMBER member) {
    unsigned long group;
    unsigned long res;
    void* people;
    getResID(&group, &res, member);
    people = peopleSearchID(peopleGetHumanID(group, res));
    if (people != 0) {
        *(f32*)((u8*)people + 0x28) = rate;
        peopleUpdateAnimation(people, 0);
    }
}

extern "C" s32 heroMoveCheckEvent(HeroMoveQueuedEvent* events) {
    unsigned long group;
    unsigned long res;
    s32 result;
    tagPeopleWork* people;
    getResID(&group, &res, (HEROMOVE_MEMBER)heroMoveGetLeader());
    people = peopleSearchID(peopleGetHumanID(group, res));
    if (people != 0) {
        GSvec* pos = peopleBiosGetPosPtr(people);
        GSvec* rot = peopleBiosGetRotPtr(people);
        GSvec start;
        GSvec dir;
        start.param1 = pos->param1;
        start.param2 = pos->param2;
        start.param3 = pos->param3;
        start.param2 += 5.0f;
        dir.param1 = 10.0f * (f32)sin(rot->param2);
        dir.param2 = 0.0f;
        dir.param3 = 10.0f * (f32)cos(rot->param2);
        PSVECAdd(&start, &dir, &dir);
        result = GScolsys2CheckGetEventID(&start, &dir, events);
    }
    return result;
}

static u8 updateChat(HEROMOVE_MEMBER member) {
    GSvec neck;
    unsigned long group,res;
    getResID(&group,&res,member);
    tagPeopleWork* person=peopleTalkCheck(group,res,0.3f,40.0f);
    s32 script;
    if(!person) {
        HeroMoveQueuedEvent events[4];
        s32 count;
        count=heroMoveCheckEvent(events);
        heroMoveSetEventList(3,events,count);
        if(count) {peopleRotateStop(0,100);return 1;}
        return 0;
    }
    GSinputResetLeftSmoothing(1,0,0);
    GSinputResetRightSmoothing(1,0,0);
    heroMoveInitEvent();
    peopleGetNeckPos(person->group,person->resource,&neck);
    peopleRotateToXYZ(group,res,neck.param1,neck.param2,neck.param3,1.0f);
    if(peopleCheckTresure(person->group,person->resource))floorEventCtrlTresure(person->group,person->resource,2);
    else {
        u8 moving=0;
        u8 type=person->getMoveType();
        if(type==2 || type==3)moving=1;
        peopleBlockMoveScript(peopleGetHumanID(person->group,person->resource));
        if(moving)peopleWalkPause(person->group,person->resource,1);
        script=peopleGetTalkSctID(person->group,person->resource);
        if(script) {
            peopleWalkPauseTalkMode(person->group,person->resource,1);
            floorExecScriptRes(script,person->group,person->resource);
            peopleWalkPauseTalkMode(person->group,person->resource,0);
            peopleTalkMsgEnd(person->group,person->resource);
        }
        if(moving && !peopleBiosCheckFlag(person,0x80000))peopleWalkPause(person->group,person->resource,0);
        peopleUnblockMoveScript(peopleGetHumanID(person->group,person->resource));
    }
    heroMoveTermEvent();
    GSinputResetLeftSmoothing(1,0,0);
    GSinputResetRightSmoothing(1,0,0);
    return 1;
}

static void initFootWork(FOOTWORK* w) {
    w->v[0] = 0.0f;
    w->v[1] = 0.0f;
    w->v[2] = 0.0f;
    w->v[3] = 0.0f;
}

static void getStep(FOOTSTEP* step, _GSmodel* model, int* parts, FOOTWORK* work) {
    void* part;
    f32 dt = GSgfxVideoGetLastRenderTime();
    GSvec modelPos;
    GSmodelGetPosition(model, &modelPos);
    GSvec t;
    f32 cur[4];
    for (int i = 0; i < 4; i++) {
        cur[i] = 0.0f;
        step->positions[i].param1 = 0.0f;
        step->positions[i].param2 = 0.0f;
        step->positions[i].param3 = 0.0f;
        if (parts[i] >= 0) {
            part = GSmodelGetPart(model, parts[i]);
            if (part != 0) {
                GSpartGetTransform(part, &t, 0, 0);
                GSpartFree(part);
                cur[i] = t.param2 - modelPos.param2;
                step->positions[i].param1 = t.param1;
                step->positions[i].param2 = t.param2;
                step->positions[i].param3 = t.param3;
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        f32 old = work->v[i];
        if (old >= 0.5f && cur[i] < 0.5f) {
            step->speed[i] = (old - cur[i]) / dt;
        } else {
            step->speed[i] = 0.0f;
        }
    }
    for (int i = 0; i < 4; i++) {
        work->v[i] = cur[i];
    }
}

static void procStep(HEROMOVE_MEMBER member) {
    int parts[2][4]={{0x35,0x30,-1,-1},{0x2E,0x29,-1,-1}};
    GSgfxVideoGetLastRenderTime();
    FOOTSTEP step;
    _GSmodel* model=(_GSmodel*)getModel(member);
    if (model) {
        getStep(&step, model, parts[member], &HeroMove.members[member].footWork);
    }
}

static void proc1Step(f32 dt) {
    Hero* hero = Hero::getHeroPtr();
    if (isStoryMode()) {
        unsigned long group;
        unsigned long res;
        heroMoveGetResID(&group, &res, (HEROMOVE_MEMBER)heroMoveGetLeader());
        if (peopleCheckFlag(group, res, 0x80000000) == 0) {
            f32* accum = &HeroMove.footsteps.distance;
            *accum = *accum + dt;
            while (*accum >= 7.0f) {
                hero->addFootStep(1);
                heroMoveCallStepCallback(FOOTSTEP_COUNTER_0, 1);
                *accum = *accum - 7.0f;
            }
        }
    }
}

extern "C" void heroMoveCallStepCallback(FootStepCounter counter, s32 amount) {
    s32 i;
    for (i = 0; i < 8; i++) {
        HeroMoveCallbackSlot* slot = &HeroMove.footsteps.callbacks[i];
        if (slot != 0) {
            HeroMoveStepCallback fn = slot->fn;
            if (fn != 0) {
                fn(slot->arg, counter, amount);
            }
        }
    }
}

extern "C" s32 heroMoveAddStepCallback(HeroMoveStepCallback fn, s32 arg) {
    s32 i = 0;
    for (; i < 8; i++) {
        if (HeroMove.footsteps.callbacks[i].fn == 0) {
            break;
        }
    }
    if (i >= 8) {
        return -1;
    }
    HeroMove.footsteps.callbacks[i].fn = fn;
    HeroMove.footsteps.callbacks[i].arg = arg;
    return i;
}

extern "C" void heroMovePoolCounter(s32 kind, s32 amount) {
    switch (kind) {
    case 0:
        HeroMove.state.stepPool[0] += amount;
        break;
    case 1:
        HeroMove.state.stepPool[1] += amount;
        break;
    case 2:
        HeroMove.state.stepPool[2] += amount;
        break;
    case 3:
        HeroMove.state.stepPool[3] += amount;
        break;
    }
}

extern "C" u8 heroMoveCallStepCallbackAll() {
    u8 called = 0;
    s32 count;
    count = HeroMove.state.stepPool[0];
    if (count != 0) {
        heroMoveCallStepCallback(FOOTSTEP_COUNTER_0, count);
        called = 1;
        HeroMove.state.stepPool[0] = 0;
    }
    count = HeroMove.state.stepPool[1];
    if (count != 0) {
        heroMoveCallStepCallback(FOOTSTEP_COUNTER_1, count);
        called = 1;
        HeroMove.state.stepPool[1] = 0;
    }
    count = HeroMove.state.stepPool[2];
    if (count != 0) {
        heroMoveCallStepCallback(FOOTSTEP_COUNTER_2, count);
        called = 1;
        HeroMove.state.stepPool[2] = 0;
    }
    count = HeroMove.state.stepPool[3];
    if (count != 0) {
        heroMoveCallStepCallback(FOOTSTEP_COUNTER_3, count);
        called = 1;
        HeroMove.state.stepPool[3] = 0;
    }
    return called;
}

extern "C" void heroMoveInitEvent() {
    unsigned long group;
    unsigned long res;
    s32 i = 0;
    do {
        if (heroMoveIsMember(i)) {
            getResID(&group, &res, (HEROMOVE_MEMBER)i);
            getModel((HEROMOVE_MEMBER)i);
            updateAnimation(0.0f, (HEROMOVE_MEMBER)i);
            peopleSetFlagOn(group, res, 0x80000008);
            peopleSetFlagOff(group, res, 0x100);
            peopleSetFlagOff(group, res, 0x400);
            peopleSetCollision(group, res, 0);
        }
        i++;
    } while (i < 4);
}

#pragma optimization_level 3
extern "C" void heroMoveTermEvent() {
    unsigned long group;
    unsigned long res;
    s32 i = 0;
    do {
        if (heroMoveIsMember(i)) {
            getResID(&group, &res, (HEROMOVE_MEMBER)i);
            peopleSetCollision(group, res, 1);
            peopleSetFlagOn(group, res, 0x700);
            peopleSetFlagOff(group, res, 0x80000008);
        }
        i++;
    } while (i < 4);
    HeroMove.state.analog.init();
    peopleRemoveNeckTarget(0, 0x64, 1.0f);
}
#pragma optimization_level reset

extern "C" void heroMoveSetColision(u8 enable) {
    unsigned long group;
    unsigned long res;
    s32 i = 0;
    do {
        if (heroMoveIsMember(i)) {
            getResID(&group, &res, (HEROMOVE_MEMBER)i);
            if (enable != 0) {
                peopleSetCollision(group, res, 1);
                peopleSetFlagOn(group, res, 0x700);
            } else {
                peopleSetFlagOff(group, res, 0x100);
                peopleSetFlagOff(group, res, 0x400);
                peopleSetCollision(group, res, 0);
            }
        }
        i++;
    } while (i < 4);
}

extern "C" void heroMoveSetEventList(u8 kind, HeroMoveQueuedEvent* list, s32 count) {
    switch (kind) {
    case 1:
        memcpy(HeroMove.state.events1, list, sizeof(HeroMove.state.events1));
        HeroMove.state.eventCount1 = count;
        break;
    case 2:
        memcpy(HeroMove.state.events2, list, sizeof(HeroMove.state.events2));
        HeroMove.state.eventCount2 = count;
        break;
    case 3:
        memcpy(HeroMove.state.events3, list, sizeof(HeroMove.state.events3));
        HeroMove.state.eventCount3 = count;
        break;
    }
}

extern "C" void heroMoveAddAutoEvent(s32 a, s32 b, s32 c, s32 d, s32 e) {
    HeroMove.state.autoEvent[0] = a;
    HeroMove.state.autoEvent[1] = b;
    HeroMove.state.autoEvent[2] = c;
    HeroMove.state.autoEvent[3] = d;
    HeroMove.state.autoEvent[4] = e;
}

extern "C" u8 heroMoveChkHinderClear(s32 member) {
    GSvec memberPosition,leaderPosition,direction,scaled;
    unsigned long group,res;
    if(!heroMoveIsMember(member))return 0;
    HEROMOVE_MEMBER leader=(HEROMOVE_MEMBER)heroMoveGetLeader();
    getPos(&memberPosition,(HEROMOVE_MEMBER)member);
    memberPosition.param2+=8.5f;
    getPos(&leaderPosition,leader);
    leaderPosition.param2+=8.5f;
    u32 object=getObjID((HEROMOVE_MEMBER)member);
    if(object==0xFFFFFFFF)return 0;
    void* info=peopleInfoBiosGetPtr(object);
    if(!info)return 0;
    f32 memberSize=peopleInfoBiosGetColBallSize(info);
    if((u8)GScolsys2HitCollision(&memberPosition,&leaderPosition,memberSize,0))return 0;
    object=getObjID(leader);
    if(object==0xFFFFFFFF)return 0;
    info=peopleInfoBiosGetPtr(object);
    if(!info)return 0;
    f32 leaderSize=peopleInfoBiosGetColBallSize(info);
    getResID(&group,&res,(HEROMOVE_MEMBER)member);
    u8* people=(u8*)peopleSearchID(peopleGetHumanID(group,res));
    if(!people)return 0;
    void* collision=*(void**)(people+0x50);
    getPos(&memberPosition,(HEROMOVE_MEMBER)member);
    getPos(&leaderPosition,leader);
    PSVECSubtract(&leaderPosition,&memberPosition,&direction);
    f32 x=memberPosition.param1-leaderPosition.param1;
    f32 z=memberPosition.param3-leaderPosition.param3;
    f32 mag,radius;
    radius=memberSize+leaderSize;
    f32 xs=x*x,zs=z*z;
    mag=xs+zs;
        if(mag>0.0f) {
            f64 guess=__frsqrte((f64)mag);
            guess=0.5*guess*(3.0-guess*guess*mag);
            guess=0.5*guess*(3.0-guess*guess*mag);
            guess=0.5*guess*(3.0-guess*guess*mag);
            mag=(f32)(mag*guess);
        } else if(mag<0.0)mag=__float_nan[0];
        else {
            s32 classification;
            f32 classifyValue=mag;
            switch(*(s32*)&classifyValue & 0x7F800000) {
            case 0x7F800000: if(*(s32*)&classifyValue & 0x7FFFFF)classification=1;else classification=2;break;
            case 0: if(*(s32*)&classifyValue & 0x7FFFFF)classification=5;else classification=3;break;
            default: classification=4;break;
            }
            if(classification==1)mag=__float_nan[0];
        }
    if(mag<=0.0f)return 1;
    if(mag<=radius)return 1;
    PSVECScale(&direction,&scaled,(mag-radius-0.010000001f)/mag);
    PSVECAdd(&memberPosition,&scaled,&leaderPosition);
    return GScolsys2HumanCollision(collision,&memberPosition,&leaderPosition,0)!=6;
}

extern "C" u8 heroMoveChkHinderClearPos(s32 member, GSvec* start, GSvec* target, f32 targetRadius) {
    GSvec memberPosition, leaderPosition, direction, scaled;
    unsigned long group, res;
    if (!heroMoveIsMember(member)) return 0;
    if (start) memberPosition = *start;
    else getPos(&memberPosition, (HEROMOVE_MEMBER)member);
    memberPosition.param2 += 8.5f;
    leaderPosition = *target;
    leaderPosition.param2 += 8.5f;

    u32 object = getObjID((HEROMOVE_MEMBER)member);
    if (object == 0xFFFFFFFF) return 0;
    void* info = peopleInfoBiosGetPtr(object);
    if (!info) return 0;
    f32 memberSize = 0.5f * peopleInfoBiosGetColBallSize(info);
    if (GScolsys2HitCollision(&memberPosition, &leaderPosition, memberSize, 0)) return 0;

    getResID(&group, &res, (HEROMOVE_MEMBER)member);
    u8* people = (u8*)peopleSearchID(peopleGetHumanID(group, res));
    if (!people) return 0;
    void* collision = *(void**)(people + 0x50);
    if (start) memberPosition = *start;
    else getPos(&memberPosition, (HEROMOVE_MEMBER)member);
    leaderPosition = *target;
    PSVECSubtract(&leaderPosition, &memberPosition, &direction);
    f32 x = memberPosition.param1 - leaderPosition.param1;
    f32 z = memberPosition.param3 - leaderPosition.param3;
    f32 radius = memberSize + targetRadius;
    f32 xSquared = x * x;
    f32 zSquared = z * z;
    f32 distance = hsdSqrt(xSquared + zSquared);
    if (distance <= 0.0f) return 1;
    if (distance <= radius) return 1;

    PSVECScale(&direction, &scaled, (distance - radius - 0.010000001f) / distance);
    PSVECAdd(&memberPosition, &scaled, &leaderPosition);
    return GScolsys2HumanCollision(collision, &memberPosition, &leaderPosition, 0) != 6;
}


extern "C" void heroMoveSetLockFrame(s32 frames) {
    if (frames >= 0) {
        HeroMove.state.lockFrame = frames;
        HeroMove.state.analog.init();
    }
}

extern "C" void heroMoveSlowStop() {
    _heroMoveSlowStopFactor(3.0f, false);
}

static void _heroMoveSlowStopFactor(float factor, bool moveFollowers) {
    s8 x, y, rawX, rawY;
    heroMoveGetLeader();
    _getStickData(x, y, rawX, rawY);
    f32 weight;
    f32 fx = x, fy = y, frx = rawX, fry = rawY;
    weight = 1.0f;
    while (weight >= 0.0f) {
        if (moveFollowers) {
            for (s32 i = 0; i < 4; ++i) {
                if (heroMoveIsMember(i) && i != heroMoveGetLeader()) {
                    updateMotion((HEROMOVE_MEMBER)i, moveParty((HEROMOVE_MEMBER)i));
                }
            }
        }
        fx *= weight;
        fy *= weight;
        frx *= weight;
        fry *= weight;
        _setStickData(fx, fy, frx, fry);
        moveLeaderPosition(HEROMOVE_MEMBER_0);
        if (moveFollowers) {
            moveLeaderPosition(HEROMOVE_MEMBER_1);
            moveLeaderPosition(HEROMOVE_MEMBER_2);
            moveLeaderPosition(HEROMOVE_MEMBER_3);
        }
        GSthreadSwitch();
        weight -= factor * timeGetLastFrameSec();
    }
    HeroMove.state.stickOverride = 0;
}

static void cbPoison(long, FootStepCounter counter, long) {
    s32* readFainted;
    s32 faintedCount;
    u8 poisoned;
    s32* nextFainted;
    s32 healthyCount;
    u32 hp;
    s32 j;
    u8 condition;
    Pokemon* fainter;
    DarkPokemon* dark;
    s32 k;
    s32 fainted[6];
    Pokemon* member;
    s32 i;
    Pokemon* pokemon;
    void* nickname;
    faintedCount = 0;
    poisoned = 0;
    if (counter == 0) {
        if (++HeroMove.footsteps.poisonSteps >= 4) {
            HeroMove.footsteps.poisonSteps = 0;
            healthyCount = 0;
            for (i = 0; i < 6; ++i) {
                pokemon = (Pokemon*)heroGetStatus(0, 3, i);
                if (pokemon && pokemonCheckValid(pokemon) && pokemon->getHp()) ++healthyCount;
            }
            readFainted = fainted;
            nextFainted = readFainted;
            for (j = 0; j < 6; ++j) {
                member = (Pokemon*)heroGetStatus(0, 3, j);
                if (member && pokemonCheckValid(member)) {
                    hp = getHp__7PokemonCFv(member);
                    if ((u16)hp) {
                        condition = member->getCondition();
                        if (condition == 3 || condition == 4) {
                            poisoned = 1;
                            if (healthyCount > 1 || (u16)hp > 1) {
                                member->setHp(hp - 1);
                                if ((u16)(hp - 1) == 0) {
                                    *nextFainted = j;
                                    --healthyCount;
                                    ++nextFainted;
                                    ++faintedCount;
                                    member->initCondition();
                                    dark = member->getDarkPokemon();
                                    if (dark) dark->setReversMode(false);
                                }
                            }
                        }
                    }
                }
            }
            if (poisoned) fadeEffectDokuStart();
            if (faintedCount > 0) {
                heroMoveInitEvent();
                for (k = 0; k < faintedCount; ++readFainted, ++k) {
                    fainter = (Pokemon*)heroGetStatus(0, 3, *readFainted);
                    nickname = pokemonBiosGetNicknamePtr(fainter);
                    msgctrlSetValue(0x32, nickname);
                    winMsgOpenField(0xC37E, 1, 0);
                    winMsgCloseField(1);
                    actionFriendSet(fainter, 7);
                }
                heroMoveTermEvent();
            }
        }
    }
}

static void cbTsureFriend(long, FootStepCounter counter, long amount) {
    if (counter != 1) {
        HeroMove.footsteps.friendshipSteps += amount;
        while (HeroMove.footsteps.friendshipSteps > 0x100) {
            s32 i = 0;
            for (; i < 6; i++) {
                Pokemon* p = (Pokemon*)heroGetStatus(0, 3, i);
                if (p != 0 && pokemonCheckValid(p)) {
                    actionFriendSet(p, 5);
                }
            }
            HeroMove.footsteps.friendshipSteps -= 0x100;
        }
    }
}

static void actionFriendSet(Pokemon* pokemon, u16 level) {
    u32 effect = getEquipItemEffect(pokemonBiosGetItemDataId(pokemon));
    pokemonGetFriendFormPokemonFriendFilterId(pokemon, effect, level);
}

static u32 getEquipItemEffect(u16 item) {
    u32 data = itemDataBiosGetPtr(item);
    if (data == 0) {
        return 0;
    }
    return itemDataBiosGetItemSoubiDataId(data);
}

static s8 abs(s8 v) {
    return (s8)__abs((int)v);
}

static void _getStickData(s8& x, s8& y, s8& rawX, s8& rawY) {
    s8 sx, sy, rx, ry;
    if (HeroMove.state.stickOverride) {
        sx = HeroMove.state.stickData[0];
        sy = HeroMove.state.stickData[1];
        rx = HeroMove.state.stickData[2];
        ry = HeroMove.state.stickData[3];
    } else {
        sx = GSinputGetLeftStickXData(1, 1);
        sy = GSinputGetLeftStickYData(1, 1);
        rx = GSinputGetLeftStickXData(1, 0);
        ry = GSinputGetLeftStickYData(1, 0);
        if (sx == 0 && sy == 0) {
            if (GSinputButtonsPressed(1) & 8) sy = -56;
            if (GSinputButtonsPressed(1) & 4) sy = 56;
            if (GSinputButtonsPressed(1) & 1) sx = -56;
            if (GSinputButtonsPressed(1) & 2) sx = 56;
            rx = sx;
            ry = sy;
        }
        if (cameraGetType() != 6 && cameraGetType() != 5 && sx == 0 && sy == 0 && rx == 0 && ry == 0) {
            sx = GSinputGetRightStickXData(1, 1);
            if ((sx < 0 ? -sx : sx) < 16) sx = 0;
            sy = GSinputGetRightStickYData(1, 1);
            if ((sy < 0 ? -sy : sy) < 16) sy = 0;
            rx = GSinputGetRightStickXData(1, 0);
            if ((rx < 0 ? -rx : rx) < 16) rx = 0;
            ry = GSinputGetRightStickYData(1, 0);
            if ((ry < 0 ? -ry : ry) < 16) ry = 0;
            sx = sx * 56 / 44;
            sy = sy * 56 / 44;
            rx = rx * 56 / 44;
            ry = ry * 56 / 44;
        }
    }
    x = sx; y = sy; rawX = rx; rawY = ry;
    HeroMove.state.analog.calculate(x, y, rawX, rawY);
    if (gimmickBoxIsGimmickMoving()) { x = 0; y = 0; rawX = 0; rawY = 0; }
}

static void _setStickData(s8 a, s8 b, s8 c, s8 d) {
    HeroMove.state.stickOverride = 1;
    HeroMove.state.stickData[0] = a;
    HeroMove.state.stickData[1] = b;
    HeroMove.state.stickData[2] = c;
    HeroMove.state.stickData[3] = d;
}

static u8 isStoryMode() {
    return GSflagGet(0x30D) == 0;
}

static tagPeopleWork* _heroGetPeople(HEROMOVE_MEMBER member) {
    unsigned long group;
    unsigned long res;
    getResID(&group, &res, member);
    return peopleGet(group, res);
}

static f32 GSvecDistanceXZ(GSvec* a, GSvec* b) {
    GSvec va;
    GSvec vb;
    va.param1 = a->param1;
    va.param2 = a->param2;
    va.param3 = a->param3;
    vb.param1 = b->param1;
    vb.param2 = b->param2;
    vb.param3 = b->param3;
    va.param2 = 0.0f;
    vb.param2 = 0.0f;
    return PSVECDistance(&va, &vb);
}

void AnalogStickEmu::init() {
    b0 = 0;
    b1 = 0;
    b2 = 0;
    b3 = 0;
    b4 = 0x14;
    b5 = 10;
}

void AnalogStickEmu::calculate(s8& x, s8& y, s8& cx, s8& cy) {
    if (b0 < x) {
        if (b0 < 0 && x > 0) {
            b0 = x;
        } else {
            if (abs(x) > abs(b0)) b0 += b4;
            else b0 += b5;
            if (b0 > x) b0 = x;
        }
    } else if (b0 > x) {
        if (b0 > 0 && x < 0) {
            b0 = x;
        } else {
            if (abs(x) > abs(b0)) b0 -= b4;
            else b0 -= b5;
            if (b0 < x) b0 = x;
        }
    }
    if (b1 < y) {
        if (b1 < 0 && y > 0) {
            b1 = y;
        } else {
            if (abs(y) > abs(b1)) b1 += b4;
            else b1 += b5;
            if (b1 > y) b1 = y;
        }
    } else if (b1 > y) {
        if (b1 > 0 && y < 0) {
            b1 = y;
        } else {
            if (abs(y) > abs(b1)) b1 -= b4;
            else b1 -= b5;
            if (b1 < y) b1 = y;
        }
    }
    if (b2 < cx) {
        if (b2 < 0 && cx > 0) {
            b2 = cx;
        } else {
            if (abs(cx) > abs(b2)) b2 += b4;
            else b2 += b5;
            if (b2 > cx) b2 = cx;
        }
    } else if (b2 > cx) {
        if (b2 > 0 && cx < 0) {
            b2 = cx;
        } else {
            if (abs(cx) > abs(b2)) b2 -= b4;
            else b2 -= b5;
            if (b2 < cx) b2 = cx;
        }
    }
    if (b3 < cy) {
        if (b3 < 0 && cy > 0) {
            b3 = cy;
        } else {
            if (abs(cy) > abs(b3)) b3 += b4;
            else b3 += b5;
            if (b3 > cy) b3 = cy;
        }
    } else if (b3 > cy) {
        if (b3 > 0 && cy < 0) {
            b3 = cy;
        } else {
            if (abs(cy) > abs(b3)) b3 -= b4;
            else b3 -= b5;
            if (b3 < cy) b3 = cy;
        }
    }
    x = b0;
    y = b1;
    cx = b2;
    cy = b3;
}

extern "C" void heroMoveSetSmoothFloorLink(u8 v) {
    HeroMove.state.smoothFloorLink = v;
}

extern "C" u8 heroMoveIsSmoothFloorLink() {
    return HeroMove.state.smoothFloorLink;
}

static void _heroMoveInitialize(unsigned int, FloorEnterMode mode) {
    HeroMove.state.started = 0;
    HeroMove.state.smoothFloorLink = 0;
    HeroMove.state.stickOverride = 0;
    if (mode == 3) {
        heroMoveSetLockFrame(4);
    }
}

static void _heroMoveFinalize(unsigned int floorId, FloorEnterMode) {
    HeroMove.state.started = 0;
    if (HeroMove.state.smoothFloorLink != 0) {
        if (floorDataBiosGetFloorKind(floorDataBiosGetPtr(floorId)) == 1) {
            floorCreateThread(0x80, 0, 1, _closeHeroThread);
        }
    }
}

static const char* _heroMoveGetModuleName() {
    return "hero";
}

static void _closeHeroThread() {
    _heroMoveSlowStopFactor(4.0f, true);
}
