#include <game/pxdvs/app/fade/fade.hpp>
#include <game/menuWorldMapMXLayout.hpp>
#include <game/pxdvs/GSAPI/GSgfxM/video.hpp>
#define POKEMON_HPP_NO_PROTOTYPES
#include <game/pxdvs/app/hero/hero.hpp>


extern "C" {
void menuCursorNormal(tagWINDOW_WORK *, s32);
void menuClose(s32);
void menuCloseSync(s32, s32);
void menuScriptSetOpenWorldMapFlag(s32);
void msgctrlSetValue(s32, u32);
void GSfloorPop(void);
s32 windowGetActiveID(void);
s32 menuOpenCustom(s32, s32, ...);
void* floorDataBiosGetPtr(s32);
s32 floorDataBiosGetFileGroupID(void *);
void GSfsysPreRead(s32);
void menuButtonNormal(tagWINDOW_WORK *);
void windowDrawSprite(s32, s32, tagWINDOW_WORK *, u16, s32, s32);
u32 charNameBiosGetNameID(u16);
void GSmsgPrint2(s32, s32, s32, u32, s32);
u8 menuScriptGetOpenWorldMapFlag(void);
f32 timeGetLastFrameSec(void);
void* GSresGetResourceAllGroup(u32);
void GSflagSet(void *, s32);
void cameraSetType(s32);
void cameraUpdate(void);
void* memcpy(void *, const void *, u32);
void windowGetKeyInfo(void);
u32 windowGetKeyRepeat(void);
s8 fadeCheck(s32);
void GSgfxLayerFindByID(u32);
void GScameraIsAnimating(u32);
void GScameraGetAnimFrame(u32);
void GSmodelSetRenderCamera(void *, u32);
void GSparticleGeneratorSetCamera(void *, u32);
void* GSresGetResource(u32, u32);
f32 (*GScameraGetMatrixPtr(void *))[4];
void GScameraGetPerspective(void *, f32 *, f32 *, f32 *, f32 *);
void GScameraSetPerspective(void *, f32, f32, f32, f32);
void GScameraLookAt(void *, void *, void *);
void PSMTXRotRad(f32 (*)[4], char, f32);
void PSMTXMultVec(f32 (*)[4], void *, void *);
void cameraSetPosition(void *);
void cameraSetTargetPos(void *);
void cameraSetRotation(void *);
void cameraSetFov(f32);
double atan2(double, double);
double sin(double);
void GSmodelSetPosition(void *, void *);
void GSfsysReadID(u32, u32);
struct Hero;
Hero* savedataGetStatus(s32, s32);
void GSmemFree(void *);
void GSthreadSwitch(void);
u8 GSfsysWait(u32);
void GSresFreeResource(u32, u32);
void GSresFreeResourceAllGroup(void *);
void GScameraSetAnimIndex(void *, u32);
void GScameraSetAnimType(void *, s32);
void GScameraSetAnimRate(void *, f32);
void GScameraSetAnimFrame(void *, f32);
void GScameraStartAnimation(void *);
u32 floorGetCurrentGroupID(void);
void GSmodelSetBoundCheck(void *, u8);
u32 GSflagGet(void *);
}

struct WorldMapData {
    s16 unk0;
    u8 pad2[2];
    void *flag;
    u32 pad8;
    u32 modelID;
    u32 unk10;
    u8 pad14[0x1C - 0x14];
    u32 floorId;
    u32 msgId;
};

struct WorldMapCamera {
    WorldMapCamera() { unk14=0.0f; blendT=0.0f; accel=0.0f; }
    s32 cur_;
    s32 prev_;
    f32 blendT;
    f32 accel;
    f32 speed;
    f32 unk14;
    GSvec cur;
    f32 c24;
    f32 c28;
    f32 c2C;
    f32 c30;
    f32 c34;
    f32 c38;
    f32 c3C;
    GSvec next;
    f32 n4C;
    f32 n50;
    f32 n54;
    f32 n58;
    f32 n5C;
    f32 n60;
    f32 n64;
};

struct WorldMapCameraData {
    GSvec pos;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
};

struct WorldMapIconSubWork;
struct WorldMapIconData {
    u32 model;
    s16 motion;
    u8 pad6[2];
    GSvec pos;
    s8 nbr[8];
    GSvec screen;
    WorldMapIconSubWork *subs;
};

struct WorldMapMsgData {
    s32 flagIndex;
    s32 msg[18];
};

struct WorldMapFlagEtc {
    u8 pad0[8];
    u32 value;
    u8 padC[0x20 - 0xC];
};

struct GSgfxLayerID {
    s32 id;
};

void *operator new(unsigned long);
void *operator new[](unsigned long);
void operator delete(void *);
void operator delete[](void *);

struct _GSparticleGen;

enum GSattachMode { AttachDummy };
class WorldMapModel {
public:
    u32 unk0;
    ~WorldMapModel() {
        if (unk0 != 0) {
            releaseOffscreenData();
        }
    }
    void releaseOffscreenData();
    void *SetModel(u32, u32, bool);
    void *GetModelPtr(u32);
    void renderOffscreenData(f32);
    void DetachModelPartPaticle(_GSparticleGen *, bool);
    s32 ModelDetach(u32);
    void UnloadModel(u32, u32);
    void SetLayerID(u32, long, GSgfxLayerID *);
    u8 CheckMotion(u32);
    void StopMotion(u32);
    void Visibility(u32,bool);
    void ObjectVisibility(u32,bool);
    void initializeOffscreenData();
    f32 GetAnimeFrameCount(u32,u32);
    f32 GetAnimeFrame(u32);
    s32 ModelAttach(u32,u32,long,GSattachMode);
    _GSparticleGen *SetModelPartPaticle(u32,u32,long,GSattachMode,bool,bool,bool);
    void SetMotion(u32, short, f32, bool);
};

class EffectBase { public: u8 reserved[8]; };
class GSeffect:public EffectBase {
public:
    virtual void a();virtual void b();virtual void c();virtual void d();virtual void e();virtual ~GSeffect();
    f32 glow;u8 width,blend,normalize,method,samples,pad[3];
    void Start();
};
class glowEffect:public GSeffect { public:glowEffect();~glowEffect(); };

struct MapScooterData {
    u32 id;
    u32 pad[4];
};

struct WorldMapState {
    u8 flag;
    u8 pad1[3];
    u32 savedCamera;
    f32 field8,fieldC,field10;
    u8 pad14[0x18];
    s32 field2c;
    s32 cursor;
    s32 floorId;
    f32 angle;
    f32 f3c;
    u32 *modelPair;
    u32 camId;
    u8 flag48;
    u8 pad49[3];
    u32 archive4C,model50;
    u32 model54;
    u32 model58;
    u32 model5C;
    s32 scooterType;
    void *res64;
    u32 model68;
    u32 modelA;
    u32 modelB;
    MapScooterData *resList;
    u32 ids78[3];
    _GSparticleGen *particles[3];
    u8 travelled;u8 pad91[3];
};

struct WorldMapIconSubWork {
    f32 a;
    f32 b;
    WorldMapIconSubWork(f32 x = 0.0f, f32 y = 0.0f) {
        a = x;
        b = y;
    }
};

struct WorldMapIconWork {
    u8 pad0[0x14];
    s8 slots[8];
    u8 pad1C[0xC];
    WorldMapIconSubWork *subs;
    WorldMapIconWork();
    ~WorldMapIconWork();
};

class WorldMap : public WorldMapModel {
public:
    glowEffect *unk4;
    WorldMapState *unk8;
    WorldMapIconData *icons;
    u32 cursorModel;
    s16 cursorState;
    u8 pad16[2];
    s32 cursorIndex;
    u8 flag1C;
    u8 pad1D[3];
    GSvec cursorBlend;
    GSvec cursorPos;
    f32 cursorT;
    f32 cursorBob;
    f32 cursorTime;
    WorldMapCamera *camera;

    WorldMap();
    ~WorldMap();
    void Init();
    void InitModel(long);
    void moveDemo(long,long);
    void CheckPadIndex(bool);
    u32 readScooter();
    void setNullModel();
    void InitCamera(long);
    void RenderMoveDemoModel();
    s32 getScooterType();
    void Release();
    void InitModel2D(f32);
    s32 Ctrl(tagWINDOW_WORK *);
    void Button(tagWINDOW_WORK *);
    void Cursor(tagWINDOW_WORK *);
    void CallBackFunc(tagWINDOW_WORK *, tagSPRITE_WORK *);
    long GetNowCursor(tagWINDOW_WORK *);
    void Main();
    void MainSub();
    void MainSub2();
    u8 IsFloorPush();
    f32 GetLastTime();
    void InitRenderModule();
    long GetDataNum();
    WorldMapData *SearchData(long);
    long GetModelID(long);
    void *GetModelPointer(long);
    void SetFlagData(long);
    u32 GetFlagData(long);
    u16 GetNpcID(long);
    f32 GetAngle(long);
    static const f32 iconAngleStep;
    s16 GetStartIconAnimIndex(u32);
    u8 IsBlending();
    void SetCameraSpeed(f32);
    void SetCameraNextWork(GSvec *, f32, f32, f32, f32);
    void SetCameraWork(GSvec *, f32, f32, f32, f32);
    long Blendf(f32 *, f32, f32, f32);
    void GetCameraData(long, GSvec *, f32 *, f32 *, f32 *, f32 *);
    long SearchFloorID(u16);
    long SearchDataFloorID(unsigned int);
    long GetInfoMsgID(long);
    long GetInfoLevel();
    void CheckCursorAnime();
    void MainControl(long);
    void PreRead(long);
    void ControlCamera(long);
    void TargetDebug(long);
    void SetCamera();
    s8 GetPadIndex3(f32, long, f32);
    void SetCursorPosition(long, bool);
    void InitCursor(long, short);
    void SelectIcon(long);
    void SetSnap(long, tagWINDOW_WORK *, tagSPRITE_WORK *);
    void SetInfo(long, tagWINDOW_WORK *, tagSPRITE_WORK *);
    void CalcModel2D(f32, bool);
    void ControlCursor(long);
    void CheckIconAnime(long);
    void ControlPad(tagWINDOW_WORK *);
    void SetIconMotion(long, u32, short, f32, bool);
};

extern "C" {
extern s32 *worldmapXD_data_number;
extern s32 *worldmapXD_msgdata_number;
extern s32 *worldmap_cameradata_number;
extern WorldMapMsgData *worldmapXD_msgdata;
extern WorldMapCameraData *worldmap_cameradata;
extern WorldMapFlagEtc *flag_etc;



f32 GSlerpGetLinearInterpolationFloat(f32, f32, f32);
struct GSvec;
void PSVECAdd(const GSvec *, const GSvec *, GSvec *);
}


extern WorldMapData *worldmapXD_data;







static s16 _cursor_index[30];







void WorldMap::InitModel2D(f32 t);



void WorldMap::Button(tagWINDOW_WORK *win);

long WorldMap::GetNowCursor(tagWINDOW_WORK *win);

void WorldMap::Main();

u8 WorldMap::IsFloorPush();

f32 WorldMap::GetLastTime();

void WorldMap::InitRenderModule();

long WorldMap::GetDataNum();

WorldMapData* WorldMap::SearchData(long index);

long WorldMap::GetModelID(long index);

void* WorldMap::GetModelPointer(long index);

u16 WorldMap::GetNpcID(long index);

void WorldMap::SetFlagData(long index);

u32 WorldMap::GetFlagData(long index);

f32 WorldMap::GetAngle(long index);

s16 WorldMap::GetStartIconAnimIndex(u32 kind);

u8 WorldMap::IsBlending();

void WorldMap::Release();

s32 WorldMap::getScooterType();

s32 WorldMap::Ctrl(tagWINDOW_WORK *win);

void WorldMap::SetCamera();

void WorldMap::ControlCursor(long);

void WorldMap::RenderMoveDemoModel();

void WorldMap::ControlPad(tagWINDOW_WORK* window);

void WorldMap::CheckIconAnime(s32 sel);

void WorldMap::InitCamera(long);

void WorldMap::setNullModel();

void WorldMap::SetCameraSpeed(f32);

void WorldMap::SetCameraNextWork(GSvec *pos, f32 a, f32 b, f32 c, f32 d);

void WorldMap::SetCameraWork(GSvec *pos, f32 a, f32 b, f32 c, f32 d);

long WorldMap::Blendf(f32 *out, f32 from, f32 to, f32 t);

static inline void setVec(GSvec *v, f32 x, f32 y, f32 z) {
    v->param1 = x;
    v->param2 = y;
    v->param3 = z;
}

static u32 _animeTable_A[4][4]={
    {0x20C30400,0x20C31000,1,0x20BF1800},{0x20C40400,0x20C41000,1,0x20C01800},
    {0x20C50400,0x20C51000,1,0x20C11800},{0x20C60400,0x20C61000,1,0x20C21800}
};
static u32 _animeTable_B[4][4]={
    {0x20CB0400,0x20CB1000,1,0x20C71800},{0x20CC0400,0x20CC1000,1,0x20C81800},
    {0x20CD0400,0x20CD1000,1,0x20C91800},{0x20CE0400,0x20CE1000,1,0x20CA1800}
};
static MapScooterData _mapScooterData[7] = {
    { 0x206D0400, { 0x206D1000, 0x51, 0x55, 0 } },
    { 0x206E0400, { 0x206E1000, 0xA6, 0xAA, 0 } },
    { 0x206F0400, { 0x206F1000, 0x56, 0x5A, 0 } },
    { 0x20700400, { 0x20701000, 0xAA, 0xAE, 0 } },
    { 0x20710400, { 0x20711000, 0x50, 0x51, 0x52 } },
    { 0x20720400, { 0x20721000, 0x54, 0x55, 0x56 } },
    { 0x20730400, { 0x20731000, 0x57, 0x58, 0x59 } },
};
static u32 (*_animeTable[2])[4]={_animeTable_A,_animeTable_B};
static f32 CURSOR_DISTANCE_MAX=700.0f;
static f32 _waittime = 0.7f;
static f32 _a0 = 0.0001f;
static f32 _checkAngle=1.3089969f;
static f32 _checkAngleStart=0.3926991f;
static f32 _checkAngleAdd=0.08726646f;
static bool _testVisibility=true;
static f32 _testFadeTime=1.5f;
static bool _testExit=true;
static f32 _glowstrngth = 0.5f;
static u8 _glowwidth=20,_glownormalize=1,_glowsamples=1;
static u8 _release_flag = 1;
static WorldMap *pWorldmap;
static u8 _cameraDebug;
static u8 _mojiOn;
static u8 _DebugControl;
static s16 _cursor_index_num;
static f32 _v0;
static bool _AnimeLoop;
static u8 _glowblend,_glowmethod;

void WorldMap::GetCameraData(long index, GSvec *pos, f32 *a, f32 *b, f32 *c, f32 *d);

long WorldMap::SearchFloorID(u16 id);

long WorldMap::SearchDataFloorID(unsigned int floorId);

long WorldMap::GetInfoLevel();

long WorldMap::GetInfoMsgID(long index);

void WorldMap::CheckCursorAnime();

void WorldMap::SetIconMotion(long index, u32 model, short motion, f32 rate, bool loop);

void WorldMap::MainControl(long arg);

void WorldMap::Cursor(tagWINDOW_WORK *win);

void WorldMap::PreRead(long index);

void WorldMap::MainSub2();

void WorldMap::SetSnap(long index, tagWINDOW_WORK *win, tagSPRITE_WORK *);

void WorldMap::SetInfo(long index, tagWINDOW_WORK *win, tagSPRITE_WORK *sprite);

void WorldMap::TargetDebug(long index);

void WorldMap::ControlCamera(long);

s8 WorldMap::GetPadIndex3(f32 angle, long index, f32 range);

void WorldMap::SetCursorPosition(long index, bool reset);

void WorldMap::InitCursor(long index, short state);

#pragma opt_dead_assignments off
void WorldMap::SelectIcon(long index);
#pragma opt_dead_assignments reset

extern "C" s32 menuWorldMapMXCtrl(tagWINDOW_WORK *win);

extern "C" void menuWorldMapMXExit(void);

extern "C" void menuWorldMapMXMain(void);

extern "C" void menuWorldMapButton(tagWINDOW_WORK *win);

extern "C" void menuWorldMapCursor(tagWINDOW_WORK *win);

extern "C" s32 menuWorldMapMX(tagWINDOW_WORK *win, tagSPRITE_WORK *sprite);

extern "C" void menuWorldMapMXInit(void);

void* _cameraPlayAnime(u32 id, long frame, bool loop);
void* _cameraPlayAnime(u32 id, long frame, bool loop);

extern "C" void menuWorldMapMXDebug(void);

extern "C" {
void soundStopEnv(u32);
void* GSmemAlloc(u32);
void* memset(void *,s32,u32);
u32 GScameraGetActiveCamera();
void menuItemBiosSetSelectFlag(u32,u32,u8);
u16 menuScriptOpenWorldMapGetMapNumber();
u32 floorGetNextFloorID();
u32 floorGetPrevFloorID();
}
void WorldMap::Init();
extern "C" {
void GSmodelSetAnimIndex(void *,u32);
void GSmodelSetAnimFrame(void *,f32);
void GSmodelSetAnimRate(void *,f32);
void GSmodelStartAnimation(void *);
void GSmodelGetPosition(void *,void *);
}
void WorldMap::InitModel(long selected);
extern "C" void GSfsysFree(u32);
u32 WorldMap::readScooter();
extern "C" {
void* GScameraGetProjMatrixPtr(void *);
void PSMTXConcat(f32 (*)[4],f32 (*)[4],f32 (*)[4]);
f32 PSVECDistance(const GSvec *,const GSvec *);
}
extern "C" double tan(double);
void WorldMap::CalcModel2D(f32 fieldOfView, bool flag);




void WorldMap::CheckPadIndex(bool);
extern "C" {
u8 menuItemBiosGetSelectFlag(s32,s32);
void winSpriteSetDisp(tagSPRITE_WORK *,u8);
}
void WorldMap::CallBackFunc(tagWINDOW_WORK *win,tagSPRITE_WORK *sprite);
extern "C" {
void floorLink(u32,u32);
void floorSetFadeScript(u32,u32);
void heroMovePoolCounter(u32,s32);
void GSsndStopNow(u32);
}
void WorldMap::MainSub();






extern "C" {


u16 HSD_Rand();
void GSmodelSetShadowFlags(void *,u32);
void GSmodelSetShadowLight(void *,void *);
void GSmodelSetShadowSurface(void *,u32,void **);
void GSsndPlayNow(u32);
}
void WorldMap::moveDemo(long previous,long selected);


































































#pragma opt_dead_assignments off

#pragma opt_dead_assignments reset













































































// Retained layer records; qualified reads preserve their original loads.
static const GSgfxLayerID worldMapCursorLayer = {2};
static const GSgfxLayerID worldMapModelLayer = {2};

inline GSgfxLayerID worldMapNullLayers() { GSgfxLayerID selection = {0}; return selection; }
inline GSgfxLayerID worldMapScooterLayers() { GSgfxLayerID selection = {0}; return selection; }

#pragma force_active on

extern "C" void menuWorldMapMXDebug(void) {
    s32 off;
    s32 i;
    i = 0;
    off = 0;
    for (; i < *worldmapXD_data_number; i++) {
        if (*(void **)((u8 *)worldmapXD_data + off + 4) != 0) {
            GSflagSet(*(void **)((u8 *)worldmapXD_data + off + 4), 2);
        }
        off += 0x24;
    }
}

extern "C" s32 menuWorldMapMXCtrl(tagWINDOW_WORK *win) {
    if (pWorldmap != 0) {
        pWorldmap->Ctrl(win);
    }
    return 0;
}

extern "C" void menuWorldMapMXExit(void) {
    delete pWorldmap;
    pWorldmap = 0;
}

extern "C" void menuWorldMapMXMain(void) {
    pWorldmap->Main();
}

extern "C" void menuWorldMapMXInit(void) {
    pWorldmap = new WorldMap;
    pWorldmap->Init();
}

extern "C" void menuWorldMapButton(tagWINDOW_WORK *win) {
    if (pWorldmap != 0) {
        pWorldmap->Button(win);
    }
}

extern "C" void menuWorldMapCursor(tagWINDOW_WORK *win) {
    if (pWorldmap != 0) {
        pWorldmap->Cursor(win);
    }
}

extern "C" s32 menuWorldMapMX(tagWINDOW_WORK *win, tagSPRITE_WORK *sprite) {
    if (pWorldmap != 0) {
        pWorldmap->CallBackFunc(win, sprite);
    }
    return 0;
}

void WorldMap::CallBackFunc(tagWINDOW_WORK *win,tagSPRITE_WORK *sprite) {
    long item;
    long cursor=GetNowCursor(win);
    item=sprite->id;
    switch(item) {
    case 0x395:SetSnap(cursor,win,sprite);break;
    case 0x3A4:SetInfo(cursor,win,sprite);break;
    case 0x38F:case 0x390:case 0x391:case 0x392:case 0x393:case 0x394:case 0x3A5:case 0x3A6:
        if(unk8->flag!=0)winSpriteSetDisp(sprite,0);
        else winSpriteSetDisp(sprite,1);
        break;
    case 0x147:case 0x148:case 0x149:case 0x14A:case 0x14B:case 0x14C:case 0x14D:case 0x14E:
    case 0x14F:case 0x150:case 0x151:case 0x152:case 0x153:case 0x154:case 0x5E1:case 0x38C:case 0x38D:case 0x38E:
        if(_mojiOn!=0) {
            if(menuItemBiosGetSelectFlag(0x54,item)!=0) {
                u32 ids[18]={0x147,0x148,0x149,0x14A,0x14B,0x14C,0x14D,0x14E,0x14F,0x150,0x151,0x152,0x153,0x154,0x5E1,0x38C,0x38D,0x38E};
                long i;
                long found=-1;
                for(i=0;i<18;++i) {
                    if((u32)sprite->id==ids[i]) {
                        for(found=0;found<_cursor_index_num;++found) {
                            if(i==_cursor_index[found])break;
                        }
                        break;
                    }
                }
                if(cursor==found) {
                    sprite->color.channels.red=0x22;sprite->color.channels.green=0x44;sprite->color.channels.blue=0xEE;
                } else {
                    sprite->color.channels.red=255;sprite->color.channels.green=255;sprite->color.channels.blue=255;
                }
                winSpriteSetDisp(sprite,1);
            } else winSpriteSetDisp(sprite,0);
        } else winSpriteSetDisp(sprite,0);
        break;
    case 0x5C4:break;
    }
}

s32 WorldMap::Ctrl(tagWINDOW_WORK *win) {
    long cursor = GetNowCursor(win);
    switch (win->phase) {
    case 0:
        if (unk8->flag == 0) {
            unk8->scooterType = getScooterType();
            unk8->resList = &_mapScooterData[unk8->scooterType];
            GSfsysReadID(0x9E6, unk8->resList->id);
        }
        break;
    case 2:
        MainControl(cursor);
        break;
    case 3:
        break;
    }
    return 0;
}

void WorldMap::MainControl(long arg) {
    ControlCamera(arg);
    TargetDebug(arg);
    SetCamera();
    CalcModel2D(camera->c3C, false);
    ControlCursor(arg);
    CheckIconAnime(arg);
    CheckCursorAnime();
}

long WorldMap::GetNowCursor(tagWINDOW_WORK *win) {
    if (_DebugControl) {
        return win->pos.selected;
    }
    return unk8->cursor;
}

void WorldMap::InitRenderModule() {
}

void WorldMap::Button(tagWINDOW_WORK *win) {
    if (flag1C != 1) {
        menuButtonNormal(win);
    }
}

void WorldMap::Cursor(tagWINDOW_WORK *win) {
    if (_DebugControl) {
        menuCursorNormal(win, 1);
        return;
    }
    if (unk8->flag == 0) {
        ControlPad(win);
    }
}

void WorldMap::ControlPad(tagWINDOW_WORK* window) {
    windowGetKeyInfo();
    u32 key = windowGetKeyRepeat();
    s32 dir = -1;
    unsigned int index = _cursor_index[unk8->cursor];

    if (((fadeCheck(0) == 0) && (flag1C != 1)) && (unk8->flag48 != 1)) {
        GetModelID(index);
        if (((u16)key) == 8) {
            dir = 0;
        } else if (((u16)key) == 10) {
            dir = 1;
        } else if (((u16)key) == 2) {
            dir = 2;
        } else if (((u16)key) == 6) {
            dir = 3;
        } else if (((u16)key) == 4) {
            dir = 4;
        } else if (((u16)key) == 5) {
            dir = 5;
        } else if (((u16)key) == 1) {
            dir = 6;
        } else if (((u16)key) == 9) {
            dir = 7;
        }
        WorldMapIconData* ic = &icons[index];
        if (dir >= 0) {
            s8 next = ic->nbr[dir];
            if (next >= 0) {
                s16 i;
                for (i = 0; i < _cursor_index_num; i++) {
                    if (next == _cursor_index[i]) {
                        unk8->cursor = i;
                        window->pos.selected = i;
                        SetCursorPosition(i, true);
                        return;
                    }
                }
            }
        }
    }
}

void WorldMap::Release() {
    s32 off;
    s32 i;
    if (unk8->model68 != 0) {
        i = 0;
        off = 0;
        for (; i < 3; i++) {
            _GSparticleGen *p = *(_GSparticleGen **)((u8 *)unk8 + off + 0x84);
            if (p != 0) {
                DetachModelPartPaticle(p, 1);
            }
            off += 4;
        }
        ModelDetach(unk8->model68);
        if (_release_flag != 0 && GSresGetResourceAllGroup(unk8->model68) != 0) {
            UnloadModel(0x9E6, unk8->resList->id);
            GSresFreeResourceAllGroup(unk8->res64);
        }
    } else if (unk8->flag == 0) {
        while (GSfsysWait(0x9E6) == 0) {
            GSthreadSwitch();
        }
        GSresFreeResource(0x9E6, unk8->resList->id);
    }
    if (unk8 != 0) {
        GSmemFree(unk8);
        unk8 = 0;
    }
    if (icons != 0) {
        delete[] (WorldMapIconWork *)icons;
    }
    if (camera != 0) {
        delete camera;
    }
}

WorldMapIconWork::~WorldMapIconWork() {
    delete[] subs;
}

void WorldMap::RenderMoveDemoModel() {
    if (pWorldmap != 0) {
        u32 cam = unk8->camId;
        s32 i;
        if (unk8->model54 == 0x1B4A1001) {
            if (unk4 != 0) {
                unk4->glow = _glowstrngth;
            }
        }
        renderOffscreenData(unk8->f3c);
        GSgfxLayerFindByID(0);
        GScameraIsAnimating(cam);
        GSmodelSetRenderCamera(GetModelPtr(unk8->model54), cam);
        GSmodelSetRenderCamera(GetModelPtr(unk8->model58), cam);
        GSmodelSetRenderCamera(GetModelPtr(unk8->model68), cam);
        GSmodelSetRenderCamera(GetModelPtr(unk8->modelB), cam);
        for (i = 0; i < 3; i++) {
            if (unk8->particles[i] != 0) {
                GSresGetResourceAllGroup(unk8->ids78[i]);
                GSparticleGeneratorSetCamera(unk8->particles[i], cam);
            }
        }
        GScameraGetAnimFrame(cam);
    }
}

void WorldMap::moveDemo(long previous,long selected) {
    u16 variant=HSD_Rand()%2;
    unk4=new glowEffect;
    GSgfxVideoSetLockFrameRate(1);
    WorldMapIconData *to=&icons[_cursor_index[selected]];
    WorldMapIconData *from=&icons[_cursor_index[previous]];
    f32 angle=(f32)atan2(to->screen.param2-from->screen.param2,to->screen.param1-from->screen.param1);
    if(angle<0.0f)angle=6.2831855f+angle;
    if(!(angle>=1.5707964f && angle<4.712389f))variant+=2;
    WorldMapData *data=SearchData(_cursor_index[previous]);
    unk8->archive4C=*(u32 *)((u8 *)data+0x14);
    if(*(u32 *)((u8 *)data+0x14)==0x1B4A0400) {
        unk8->model50=0x1B4A1000;unk8->model54=0x1B4A1001;unk8->model58=0x1B4A1002;unk8->model5C=0x1B4A1603;
        unk8->modelPair=_animeTable[0][variant];
    } else {
        unk8->model50=0x1FDA1000;unk8->model54=0x1FDA1001;unk8->model58=0x1FDA1002;unk8->model5C=0x1FDA1602;
        unk8->modelPair=_animeTable[1][variant];
    }
    setNullModel();readScooter();GSthreadSwitch();
    SetModel(floorGetCurrentGroupID(),unk8->archive4C,true);GSthreadSwitch();ObjectVisibility(unk8->archive4C,true);
    unk8->f3c=1.0f;initializeOffscreenData();
    if(unk8->model54==0x1B4A1001 && unk4!=0) {
        unk4->glow=0.0f;unk4->width=_glowwidth;unk4->blend=_glowblend;unk4->normalize=_glownormalize;unk4->method=_glowmethod;unk4->samples=_glowsamples;unk4->Start();
    }
    void *model=GSresGetResourceAllGroup(unk8->resList->pad[0]);
    void *surfaceResource=GSresGetResourceAllGroup(unk8->model58);
    void *light=GSresGetResourceAllGroup(unk8->model5C);
    void *surface=surfaceResource;
    GSmodelSetShadowFlags(model,1);GSmodelSetShadowLight(model,light);GSmodelSetShadowSurface(model,1,&surface);
    SetMotion(unk8->modelB,0,0.0f,_AnimeLoop);
    f32 frames=GetAnimeFrameCount(unk8->modelB,0);
    unk8->camId=(u32)_cameraPlayAnime(unk8->modelPair[3],0,_AnimeLoop);
    if(unk8->scooterType>=4)GSsndPlayNow(0x5DC);
    else GSsndPlayNow(0x5B2);
    for(;;) {
        f32 fade=GetLastTime()/_testFadeTime;
        MainControl(selected);RenderMoveDemoModel();
        if(unk8->f3c!=0.0f) {
            unk8->f3c-=fade;
            if(unk8->f3c<0.0f) {unk8->f3c=0.0f;ObjectVisibility(0x18530200,_testVisibility);}
        }
        if(_testExit!=0 && frames-60.0f<GetAnimeFrame(unk8->modelB))break;
        GSthreadSwitch();
    }
}

u32 WorldMap::readScooter() {
    if(unk8->flag!=0)return 0;
    unk8->resList=&_mapScooterData[unk8->scooterType];
    u32 model=unk8->resList->pad[0];
    u32 archive=unk8->resList->id;
    while(GSfsysWait(0x9E6)==0)GSthreadSwitch();
    GSfsysFree(0x9E6);
    SetModel(0x9E6,archive,false);ObjectVisibility(archive,true);
    unk8->res64=(void *)archive;unk8->model68=model;
    SetMotion(model,8,0.0f,true);
    if(unk8->modelB!=0 && unk8->model68!=0)ModelAttach(unk8->model68,unk8->modelB,*(s16 *)((u8 *)unk8->modelPair+0xA),(GSattachMode)7);
    GSgfxLayerID layer = worldMapScooterLayers();
    SetLayerID(unk8->model68,1,&layer);
    if(unk8->scooterType>=4) {
        unk8->ids78[0]=0x213E1400;unk8->ids78[1]=0x213D1400;unk8->ids78[2]=0x213D1400;
        unk8->particles[0]=SetModelPartPaticle(unk8->model68,unk8->ids78[0],unk8->resList->pad[1],(GSattachMode)4,false,true,false);
        unk8->particles[1]=SetModelPartPaticle(unk8->model68,unk8->ids78[1],unk8->resList->pad[2],(GSattachMode)4,false,true,false);
        unk8->particles[2]=SetModelPartPaticle(unk8->model68,unk8->ids78[2],unk8->resList->pad[3],(GSattachMode)4,false,true,false);
    } else {
        unk8->ids78[0]=0x20D01400;unk8->ids78[1]=0x20CF1400;unk8->ids78[2]=0x20CF1400;
        unk8->particles[0]=SetModelPartPaticle(unk8->model68,unk8->ids78[0],unk8->resList->pad[1],(GSattachMode)4,false,true,false);
        unk8->particles[1]=SetModelPartPaticle(unk8->model68,unk8->ids78[1],unk8->resList->pad[2],(GSattachMode)4,false,true,false);
        unk8->particles[2]=0;
    }
    GSmodelSetBoundCheck(GSresGetResourceAllGroup(model),0);
    return model;
}

s32 WorldMap::getScooterType() {
    Hero *hero;
    s32 result;
    result = 0;
    hero = savedataGetStatus(0, 2);
    if (hero != 0) {
        u32 a;
        u8 follower;
        if (GSflagGet((void *)0x3C4) < flag_etc[0x44].value) {
            a = 0;
        } else {
            a = 1;
        }
        if (hero->getFollowerID() != 1) {
            follower = 0;
        } else {
            follower = 1;
        }
        switch (hero->getHeroStyle()) {
        case 0:
            if (a != 0) {
                result = 4;
            } else if (follower != 0) {
                result = 1;
            } else {
                result = 0;
            }
            break;
        case 2:
            if (a != 0) {
                result = 5;
            } else if (follower != 0) {
                result = 3;
            } else {
                result = 2;
            }
            break;
        case 1:
            if (a != 0) {
                result = 6;
            }
            break;
        }
    }
    return result;
}

void WorldMap::setNullModel() {
    u32 b = unk8->modelPair[1];
    u32 a = unk8->modelPair[0];
    u32 gid = floorGetCurrentGroupID();
    unk8->modelA = a;
    unk8->modelB = b;
    SetModel(gid, a, 0);
    GSgfxLayerID layer = worldMapNullLayers();
    SetLayerID(unk8->modelB, 1, &layer);
    GSmodelSetBoundCheck(GSresGetResourceAllGroup(unk8->modelB), 0);
}

void* _cameraPlayAnime(u32 id, long frame, bool loop) {
    void *cam = GSresGetResourceAllGroup(id);
    GScameraSetAnimIndex(cam, 0);
    if (loop) {
        GScameraSetAnimType(cam, 1);
    } else {
        GScameraSetAnimType(cam, 0);
    }
    GScameraSetAnimRate(cam, 0.5f);
    GScameraSetAnimFrame(cam, (f32)frame);
    GScameraStartAnimation(cam);
    return cam;
}

void WorldMap::Main() {
    if (unk8->flag != 0) {
        MainSub2();
    } else {
        MainSub();
    }
}

u8 WorldMap::IsFloorPush() {
    return menuScriptGetOpenWorldMapFlag();
}

void WorldMap::MainSub2() {
    menuOpenCustom(0x54, windowGetActiveID(), (u8 *)unk8 + 0x2C, 0, 1, 0);
    if (pWorldmap != 0) {
        PreRead(0);
        menuClose(0x54);
        menuCloseSync(0x54, 1);
        menuScriptSetOpenWorldMapFlag(0);
        msgctrlSetValue(0x59, 0x1772);
        GSfloorPop();
    }
}

void WorldMap::MainSub() {
    long *position=&unk8->field2c;
    long selected;
    long previous=*position;
    selected=menuOpenCustom(0x54,windowGetActiveID(),position,0,1,0);
    if(pWorldmap!=0) {
        if(selected<0)selected=previous;
        PreRead(selected);SelectIcon(selected);
        WorldMapData *data=SearchData(_cursor_index[selected]);
        menuClose(0x54);menuCloseSync(0x54,1);
        if(selected!=previous) {
            unk8->travelled=1;heroMovePoolCounter(2,40);moveDemo(previous,selected);
        }
        if(selected!=previous) {
            fadeSet(3,1.0f);
            do {RenderMoveDemoModel();GSthreadSwitch();}while(fadeCheck(0)!=0);
            if(unk8->scooterType>=4)GSsndStopNow(0x5DC);
            else GSsndStopNow(0x5B2);
            releaseOffscreenData();
        } else {
            do {MainControl(selected);GSthreadSwitch();}while(IsBlending()==0);
        }
        GSthreadSwitch();
        if(unk4!=0) {delete unk4;unk4=0;}
        if(data!=0) {
            floorLink(data->floorId,0);
            if(unk8->travelled!=0)floorSetFadeScript(0,0x05960008);
            SetFlagData(_cursor_index[selected]);
            return;
        }
        floorLink(unk8->floorId,0);
    }
}

void WorldMap::PreRead(long index) {
    WorldMapData *data = SearchData(_cursor_index[index]);
    WorldMapState *state = unk8;
    void *ptr;
    if (state->flag != 0) {
        ptr = floorDataBiosGetPtr(state->floorId);
    } else if (data != 0) {
        ptr = floorDataBiosGetPtr(data->floorId);
    } else {
        ptr = floorDataBiosGetPtr(state->floorId);
    }
    GSfsysPreRead(floorDataBiosGetFileGroupID(ptr));
}

void WorldMap::CheckPadIndex(bool) {
    f32 range=_checkAngleStart;
    f32 step=_checkAngleAdd;
    long i;
    for(i=0;i<GetDataNum();++i) {
        WorldMapIconData *icon=&icons[i];
        for(long k=0;k<8;++k)icon->nbr[k]=-1;
    }
    do {
        for(i=0;i<GetDataNum();++i) {
            s32 distances[8];
            s8 neighbors[8];
            memset(distances,0,0x20);
            for(long k=0;k<8;++k)neighbors[k]=-1;
            WorldMapIconData *icon=&icons[i];
            for(long j=0;j<GetDataNum();++j) {
                if(i!=j && GetFlagData(i)!=0 && GetFlagData(j)!=0) {
                    for(long direction=0;direction<8;++direction) {
                        s8 slot=GetPadIndex3(icon->subs[j].b,direction,range);
                        if(slot>=0 && icon->nbr[slot]<0) {
                            f32 distance=icon->subs[j].a;
                            if(distance<CURSOR_DISTANCE_MAX) {
                                s32 nearest=distances[slot];
                                if(nearest==0) {neighbors[slot]=j;distances[slot]=distance;}
                                else if(nearest>(s32)distance) {neighbors[slot]=j;distances[slot]=icon->subs[j].a;}
                            }
                        }
                    }
                }
            }
            for(long k=0;k<8;++k)if((f32)distances[k]!=0.0f)icon->nbr[k]=neighbors[k];
        }
        range+=step;
    }while(range<=_checkAngle);
}

void WorldMap::CalcModel2D(f32 fieldOfView, bool flag)
{
    struct WorldMapMatrix { f32 a,b,c,d,e,f,g,h,i,j,k,l; };
    WorldMapIconData* icon;
    void* cam;
    f32 (*mtx)[4];
    WorldMapMatrix proj;
    WorldMapMatrix mvp;
    f32 xscale;

    f32 dist;
    s32 i;
    s32 j;

    cam = static_cast<void*>(GSresGetResource(0, 0));
    mtx = GScameraGetMatrixPtr(cam);
    proj = *(WorldMapMatrix*)GScameraGetProjMatrixPtr(cam);
    PSMTXConcat((f32 (*)[4])mtx, (f32 (*)[4])&proj, (f32 (*)[4])&mvp);

    f32 a = 0.017453292f * fieldOfView;

    f32 tangent = (f32)tan(a / 2.0f);
    xscale = -240.0f / tangent;
    for (i = 0; i < GetDataNum(); i++) {
        GSvec vec;
        f32 sx;

        icon = &icons[i];

        ((void (*)(const f32 (*)[4],const GSvec*,GSvec*))PSMTXMultVec)((f32 (*)[4])mtx, (const GSvec *)&icon->pos, (GSvec *)&vec);
        sx = xscale * vec.param1 / vec.param3;
        dist = -xscale * vec.param2 / vec.param3;
        icon->screen.param1 = 320.0f + sx;
        icon->screen.param2 = 240.0f + dist;
        icon->screen.param3 = 0.0f;
    }
    for (i = 0; i < GetDataNum(); i++) {
        icon = &icons[i];
        for (j = 0; j < GetDataNum(); j++) {
            WorldMapIconData* other = &icons[j];

            if (i != j) {
                f32 ang;

                if (GetFlagData(i) == 0 || GetFlagData(j) == 0) {
                    dist = 0.0f;
                    ang = dist;
                } else {
                    f32 d = PSVECDistance((const GSvec *)&icon->screen, (const GSvec *)&other->screen);
                    dist = d;
                    ang = (f32)atan2(other->screen.param2 - icon->screen.param2,
                                     other->screen.param1 - icon->screen.param1);
                    if (ang < 0.0f) {
                        ang = 6.2831855f + ang;
                    }
                }
                icon->subs[j].a = dist;
                icon->subs[j].b = ang;
            } else {
                icon->subs[j].a = 0.0f;
                icon->subs[j].b = 0.0f;
            }
        }
    }
    CheckPadIndex(flag);
}

s8 WorldMap::GetPadIndex3(f32 angle, long index, f32 range) {
    f32 upper = 6.2831855f - range;
    u8 hit = 0;
    s8 result = -1;
    f32 center;
    center = 3.1415927f * (f32)index / 4.0f;
    if ((f32)index == 0.0f) {
        if (angle >= upper || angle < range) {
            hit = 1;
        }
    } else if (angle >= center - range && angle < center + range) {
        hit = 1;
    }
    if (hit) {
        result = index;
    }
    return result;
}

void WorldMap::InitModel2D(f32 t) {
    long i;
    CalcModel2D(t, true);
    for (i = 0; i < GetDataNum(); i++) {
    }
}

void WorldMap::SetCameraSpeed(f32) {
    camera->blendT = 0.0f;
    camera->speed = _v0;
    camera->accel = _a0;
    camera->unk14 = 0.0f;
}

void WorldMap::InitCamera(long) {
    GSvec pos;
    f32 d;
    f32 a;
    f32 b;
    f32 c;
    f32 aspect;
    f32 near_;
    f32 far_;
    f32 saved;
    void *cam;
    cameraSetType(3);
    camera->blendT = 0.0f;
    camera->speed = 0.0f;
    if (_cameraDebug != 0) {
        GetCameraData(0x13, &pos, &a, &b, &c, &d);
    } else if (GetFlagData(5) != 0) {
        GetCameraData(0x13, &pos, &a, &b, &c, &d);
    } else {
        GetCameraData(0x12, &pos, &a, &b, &c, &d);
    }
    SetCameraNextWork(&pos, a, b, c, d);
    memcpy(&camera->cur, &camera->next, 0x28);
    SetCamera();
    cameraUpdate();
    saved = d;
    cam = GSresGetResource(0, 0);
    GScameraGetMatrixPtr(cam);
    GScameraGetPerspective(cam, &d, &aspect, &near_, &far_);
    GScameraSetPerspective(cam, saved, aspect, near_, far_);
    InitModel2D(d);
    if (unk8->flag == 0) {
        s16 cursor = _cursor_index[unk8->field2c];
        WorldMapData *data = SearchData(cursor);
        GetCameraData(data->unk0, &pos, &a, &b, &c, &d);
        SetCameraWork(&icons[cursor].pos, a, b, c, d);
        SetCameraSpeed(1.0f);
        SetCamera();
    }
}

void WorldMap::Init() {
    soundStopEnv(1000);
    unk8=(WorldMapState *)GSmemAlloc(0x94);
    memset(unk8,0,0x94);
    unk8->savedCamera=GScameraGetActiveCamera();
    icons=(WorldMapIconData *)new WorldMapIconWork[*worldmapXD_data_number];
    camera=new WorldMapCamera;
    unk8->flag=IsFloorPush();
    unk8->flag48=1;
    unk8->field8=0.0f;unk8->fieldC=1.0f;unk8->field10=0.0f;
    s16 count=0;
    for(s16 i=0;i<GetDataNum();++i) {
        WorldMapData *data=SearchData(i);
        if(data->flag==0) {
            menuItemBiosSetSelectFlag(0x54,data->pad8,1);
            _cursor_index[count++]=i;
        } else if(GSflagGet(data->flag)!=0) {
            menuItemBiosSetSelectFlag(0x54,data->pad8,1);
            _cursor_index[count++]=i;
        } else menuItemBiosSetSelectFlag(0x54,data->pad8,0);
    }
    _cursor_index_num=count;
    if(unk8->flag!=0) {
        u16 mapNumber=menuScriptOpenWorldMapGetMapNumber();
        unk8->floorId=SearchFloorID(mapNumber);
        unk8->field2c=SearchDataFloorID(unk8->floorId);
        unk8->cursor=unk8->field2c;
        unk8->angle=GetAngle(unk8->field2c);
        unk8->floorId=floorGetNextFloorID();
    } else {
        unk8->floorId=floorGetPrevFloorID();
        unk8->field2c=SearchDataFloorID(unk8->floorId);
        unk8->cursor=unk8->field2c;
        unk8->angle=GetAngle(unk8->field2c);
    }
    InitModel(unk8->field2c);InitCamera(unk8->field2c);InitRenderModule();
}

WorldMapIconWork::WorldMapIconWork() {
    long i;
    subs = new WorldMapIconSubWork[*worldmapXD_data_number];
    for (i = 0; i < 8; i++) {
        slots[i] = -1;
    }
}

void WorldMap::SetCamera() {
    GSvec rot;
    GSvec tmp;
    GSvec out;
    f32 mtx[3][4];
    f32 aspect, near_, far_, fov;
    void *cam;
    f32 *cp;
    rot.param1 = 0.0f;
    rot.param2 = 0.0f;
    rot.param3 = 0.0f;
    timeGetLastFrameSec();
    cp = &camera->cur.param1;
    cam = GSresGetResource(0, 0);
    GScameraGetMatrixPtr(cam);
    GScameraGetPerspective(cam, &fov, &aspect, &near_, &far_);
    GScameraSetPerspective(cam, cp[9], aspect, near_, far_);
    {
        f32 a = cp[6];
        f32 b = cp[7];
        tmp.param2 = b;
        tmp.param1 = 0.0f;
        tmp.param3 = a;
    }
    PSMTXRotRad(mtx, 0x59, cp[8]);
    PSMTXMultVec(mtx, &tmp, &tmp);
    PSVECAdd((GSvec *)cp, &tmp, &out);
    rot.param2 = cp[8];
    {
        f32 r = (f32)atan2(cp[7], cp[6]);
        rot.param3 = 0.0f;
        rot.param1 = -r;
    }
    GScameraLookAt(cam, cp + 3, cp);
    cameraSetPosition(&out);
    cameraSetTargetPos(cp);
    cameraSetRotation(&rot);
    cameraSetFov(cp[9]);
}

#pragma opt_dead_assignments off
void WorldMap::SelectIcon(long index) {
    GSvec pos;
    GSvec out;
    f32 a;
    f32 d;
    f32 c;
    f32 b;
    u32 model;
    s16 cursor;
    cursor = _cursor_index[index];
    WorldMapData *data = SearchData(cursor);
    GetCameraData(data->unk0, &pos, &a, &b, &c, &d);
    PSVECAdd(&icons[cursor].pos, &pos, &out);
    SetCameraNextWork(&out, a, b, c, d);
    SetCameraSpeed(1.0f);
    {
        model = *(u32 *)&icons[cursor];
        if (GetFlagData(cursor) == 1) {
            SetIconMotion(cursor, model, 9, 0.0f, false);
        } else {
            SetIconMotion(cursor, model, 5, 0.0f, false);
        }
    }
    InitCursor(index, 2);
}
#pragma opt_dead_assignments reset

const f32 WorldMap::iconAngleStep = 3.1415927f / 8.0f;

void WorldMap::TargetDebug(long index) {
    WorldMapCamera *cam = camera;
    s16 cursor = _cursor_index[index];
    cam->prev_ = cam->cur_;
    camera->cur_ = cursor;
    if (_cameraDebug) {
        cam = camera;
        if (cam->prev_ != cam->cur_) {
            SetCameraNextWork(&icons[cursor].pos, 51.75f, 35.31f, 0.0f, 50.0f);
            SetCameraSpeed(1.0f);
        }
    }
}

void WorldMap::ControlCamera(long) {
    f32 dt = timeGetLastFrameSec();
    WorldMapCamera *cam;
    f32 *cur;
    camera->unk14 = camera->unk14 + dt;
    camera->speed = camera->accel * dt + camera->speed;
    if (camera->speed <= 0.01f) {
        camera->speed = 0.01f;
    }
    camera->blendT = camera->blendT + camera->speed;
    if (camera->blendT > 1.0f) {
        camera->blendT = 1.0f;
    }
    cam = camera;
    cur = &cam->cur.param1;
    Blendf(cur, *cur, cam->next.param1, cam->blendT);
    Blendf(cur + 1, cur[1], cam->next.param2, camera->blendT);
    Blendf(cur + 2, cur[2], cam->next.param3, camera->blendT);
    Blendf(cur + 6, cur[6], cam->n58, camera->blendT);
    Blendf(cur + 7, cur[7], cam->n5C, camera->blendT);
    Blendf(cur + 9, cur[9], cam->n64, camera->blendT);
}

u8 WorldMap::IsBlending() {
    WorldMapCamera *cam = camera;
    u8 result = 0;
    if (cam->blendT >= 1.0f) {
        result = 1;
    }
    return result;
}

void WorldMap::SetCameraNextWork(GSvec *pos, f32 a, f32 b, f32 c, f32 d) {
    WorldMapCamera *cam = camera;
    if (pos != 0) {
        cam->next.param1 = pos->param1;
        cam->next.param2 = pos->param2;
        cam->next.param3 = pos->param3;
    }
    if (a) {
        cam->n58 = a;
    }
    cam->n5C = b;
    cam->n60 = c;
    cam->n64 = d;
    cam->n4C = 0.0f;
    cam->n50 = 1.0f;
    cam->n54 = 0.0f;
}

void WorldMap::SetCameraWork(GSvec *pos, f32 a, f32 b, f32 c, f32 d) {
    WorldMapCamera *cam = camera;
    if (pos != 0) {
        cam->cur.param1 = pos->param1;
        cam->cur.param2 = pos->param2;
        cam->cur.param3 = pos->param3;
    }
    if (a) {
        cam->c30 = a;
    }
    cam->c34 = b;
    cam->c38 = c;
    cam->c3C = d;
    cam->c24 = 0.0f;
    cam->c28 = 1.0f;
    cam->c2C = 0.0f;
}

long WorldMap::Blendf(f32 *out, f32 from, f32 to, f32 t) {
    *out = GSlerpGetLinearInterpolationFloat(from, to, t);
    return 1;
}

void WorldMap::InitModel(long selected) {
    void *ptr;
    long i;
    u32 model;
    GSgfxLayerID layer; layer.id = *(const volatile s32*)&worldMapModelLayer;
    void *cursor=GSresGetResourceAllGroup(0x18531000);
    GSmodelSetAnimIndex(cursor,0);GSmodelSetAnimFrame(cursor,0.0f);GSmodelSetAnimRate(cursor,0.5f);GSmodelStartAnimation(cursor);
    SetLayerID(0x18531000,1,&layer);
    for(i=0;i<GetDataNum();++i) {
        model=GetModelID(i);
        u32 flag=GetFlagData(i);
        ptr=GetModelPointer(i);
        icons[i].model=model;
        if(unk8->flag!=0) {
            if(i==_cursor_index[selected]) {
                if(flag==2)icons[i].motion=3;
                else icons[i].motion=7;
            } else icons[i].motion=GetStartIconAnimIndex(flag);
        } else if(i==_cursor_index[selected])icons[i].motion=4;
        else icons[i].motion=GetStartIconAnimIndex(flag);
        SetLayerID(model,1,&layer);
        switch(icons[i].motion) {
        case 0:Visibility(model,false);break;
        case 3:case 4:SetMotion(model,icons[i].motion,0.0f,true);break;
        default:SetMotion(model,icons[i].motion,0.0f,false);break;
        }
        GSmodelGetPosition(ptr,&icons[i].pos);
    }
    InitCursor(selected,1);
}

void WorldMap::SetCursorPosition(long index, bool reset) {
    WorldMapIconData *icon;
    SearchData(_cursor_index[index]);
    icon = (WorldMapIconData *)((u8 *)icons + _cursor_index[index] * 0x2C);
    cursorPos.param1 = icon->pos.param1;
    cursorPos.param2 = icon->pos.param2;
    cursorPos.param3 = icon->pos.param3;
    cursorIndex = index;
    if (reset) {
        flag1C = 1;
        cursorT = 0.0f;
    }
}

void WorldMap::InitCursor(long index, short state) {
    GSgfxLayerID layer; layer.id = *(const volatile s32*)&worldMapCursorLayer;
    cursorTime = 0.0f;
    cursorBob = 0.0f;
    cursorModel = 0x18531013;
    cursorState = state;
    cursorT = 0.0f;
    flag1C = 1;
    switch (state) {
    case 2:
        SetMotion(cursorModel, cursorState, 0.0f, 0);
        break;
    default:
        SetMotion(cursorModel, cursorState, 0.0f, 1);
        break;
    }
    SetLayerID(cursorModel, 1, &layer);
    SetCursorPosition(index, false);
    cursorBlend.param1 = cursorPos.param1;
    cursorBlend.param2 = cursorPos.param2;
    cursorBlend.param3 = cursorPos.param3;
}

long WorldMap::GetModelID(long index) {
    return SearchData(index)->modelID;
}

void WorldMap::SetSnap(long index, tagWINDOW_WORK *win, tagSPRITE_WORK *) {
    WorldMapData *data = SearchData(_cursor_index[index]);
    long state = GetFlagData(_cursor_index[index]);
    switch (state) {
    case 0:
        break;
    case 1:
        windowDrawSprite(0, 0, 0, 0x33F, 0, win->layer);
        return;
    case 2:
        windowDrawSprite(0, 0, 0, (u16)data->unk10, 0, win->layer);
        return;
    }
}

void WorldMap::SetInfo(long index, tagWINDOW_WORK *win, tagSPRITE_WORK *sprite) {
    SearchData(_cursor_index[index]);
    if (unk8->flag != 0) {
        u32 name = charNameBiosGetNameID(GetNpcID(index));
        if (name == 0) {
            name = 0x1772;
        }
        msgctrlSetValue(0x59, name);
    }
    GSmsgPrint2(win->layer, 0, -4, sprite->color.channels.alpha | ~0xFF, GetInfoMsgID(index));
}

u16 WorldMap::GetNpcID(long index) {
    return *(u16 *)((u8 *)SearchData(_cursor_index[index]) + 2);
}

long WorldMap::GetInfoMsgID(long index) {
    s16 cursor = _cursor_index[index];
    if (unk8->flag != 0) {
        return SearchData(cursor)->msgId;
    }
    return worldmapXD_msgdata[GetInfoLevel()].msg[cursor];
}

void* WorldMap::GetModelPointer(long index) {
    return GSresGetResourceAllGroup(GetModelID(index));
}

long WorldMap::GetInfoLevel() {
    WorldMapMsgData *msg = worldmapXD_msgdata;
    long level = 0;
    s16 i = 0;
    while (i < *worldmapXD_msgdata_number) {
        if (msg->flagIndex != 0) {
            u32 need = flag_etc[msg->flagIndex].value;
            if (GSflagGet((void *)0x3C4) >= need) {
                level++;
            }
        }
        msg = (WorldMapMsgData *)((u8 *)msg + 0x4C);
        i++;
    }
    return level - 1;
}

f32 WorldMap::GetAngle(long index) {
    return *(const volatile f32*)&iconAngleStep * (f32)index;
}

void WorldMap::SetFlagData(long index) {
    void *flag = SearchData(index)->flag;
    if (flag != 0) {
        GSflagSet(flag, 2);
    }
}

u32 WorldMap::GetFlagData(long index) {
    void *flag = SearchData(index)->flag;
    if (flag == 0) {
        return 2;
    }
    return GSflagGet(flag);
}

long WorldMap::SearchFloorID(u16 id) {
    WorldMapData *data = SearchData(id);
    u32 flag = GSflagGet(data->flag);
    if (data->flag == 0 || flag != 0) {
        return data->floorId;
    }
    return SearchData(6)->floorId;
}

long WorldMap::SearchDataFloorID(unsigned int floorId) {
    long off;
    long i;
    long found;
    found = 0;
    i = 0;
    off = 0;
    while (i < GetDataNum()) {
        WorldMapData *data = SearchData(i);
        u32 flag = GSflagGet(data->flag);
        if (data->flag == 0 || flag != 0) {
            found++;
            if (floorId == *(u32 *)((u8 *)worldmapXD_data + off + 0x1C)) {
                return found - 1;
            }
        }
        off += 0x24;
        i++;
    }
    return 0;
}

WorldMapData* WorldMap::SearchData(long index) {
    if (index >= GetDataNum()) {
        return 0;
    }
    return &worldmapXD_data[index];
}

long WorldMap::GetDataNum() {
    return *worldmapXD_data_number;
}

WorldMap::~WorldMap() {
    Release();
}

WorldMap::WorldMap() {
    unk0 = 0;
    unk8 = 0;
    unk4 = 0;
}

// The compiler emits the unused base destructor at this boundary.
// This referenced method stays linked while the unused helper may be stripped.
#pragma force_active off
s16 WorldMap::GetStartIconAnimIndex(u32 kind) {
    switch (kind) {
    case 0:
        return 0;
    case 1:
        return 6;
    case 2:
        return 1;
    default:
        return 0;
    }
}
#pragma force_active on

void WorldMap::ControlCursor(long) {
    void *model = GSresGetResourceAllGroup(cursorModel);
    f32 dt = GetLastTime();
    if (flag1C != 0) {
        cursorT += 2.0f * dt;
        if (cursorT >= _waittime) {
            cursorT = 1.0f;
            flag1C = 0;
        }
        Blendf(&cursorBlend.param1, cursorBlend.param1, cursorPos.param1, cursorT);
        Blendf(&cursorBlend.param2, cursorBlend.param2, cursorPos.param2, cursorT);
        Blendf(&cursorBlend.param3, cursorBlend.param3, cursorPos.param3, cursorT);
    }
    if (unk8->flag != 0) {
        cursorTime += dt;
        cursorBob = 5.0f * (f32)sin(6.2831855f * cursorTime) + 5.0f;
        cursorBlend.param2 = cursorBob;
    }
    GSmodelSetPosition(model, &cursorBlend);
}

f32 WorldMap::GetLastTime() {
    return timeGetLastFrameSec();
}

void WorldMap::CheckIconAnime(s32 sel) {
    s16 selIdx = _cursor_index[sel];
    s32 i = 0;
    unk8->flag48 = 0;
    while (i < GetDataNum()) {
        u32 model = icons[i].model;
        switch (icons[i].motion) {
        case 1:
            if (!CheckMotion(model)) {
                SetIconMotion(i, model, 2, 0.0f, true);
            } else {
                unk8->flag48 = 1;
            }
            break;
        case 6:
            if (!CheckMotion(model)) {
                SetIconMotion(i, model, 7, 0.0f, true);
            }
            break;
        case 2:
            if (selIdx == i) {
                SetIconMotion(i, model, 4, 0.0f, true);
            }
            break;
        case 7:
            if (selIdx == i) {
                SetIconMotion(i, model, 8, 0.0f, true);
            }
            break;
        case 4:
            if (selIdx != i) {
                SetIconMotion(i, model, 2, 0.0f, true);
            }
            break;
        case 8:
            if (selIdx != i) {
                SetIconMotion(i, model, 7, 0.0f, true);
            }
            break;
        case 5:
            if (!CheckMotion(model)) {
                StopMotion(model);
            }
            break;
        case 9:
            if (!CheckMotion(model)) {
                StopMotion(model);
            }
            break;
        }
        i++;
    }
}

void WorldMap::CheckCursorAnime() {
    u32 model = cursorModel;
    switch (cursorState) {
    case 2:
        if (!CheckMotion(model)) {
            StopMotion(model);
        }
        break;
    }
}

void WorldMap::SetIconMotion(long index, u32 model, short motion, f32 rate, bool loop) {
    icons[index].motion = motion;
    SetMotion(model, motion, rate, loop);
}

void WorldMap::GetCameraData(long index, GSvec *pos, f32 *a, f32 *b, f32 *c, f32 *d) {
    if ((u32)index < (u32)*worldmap_cameradata_number) {
        WorldMapCameraData *data = &worldmap_cameradata[index];
        setVec(pos, data->pos.param1, data->pos.param2, data->pos.param3);
        *a = data->a;
        *b = data->b;
        *c = data->c;
        *d = data->d;
    }
}

#pragma force_active off
