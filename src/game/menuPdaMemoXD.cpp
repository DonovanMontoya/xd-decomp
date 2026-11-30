#include <dolphin/types.h>

struct CURSOR {
    s16 first, selected;
};

struct tagWINDOW_WORK {
    u8 reserved0;
    s8 phase, step;
    u8 reserved3;
    s32 menu;
    u8 reserved8[0x14];
    s32 layer;
    u8 reserved20[0x48];
    void *contents;
    u8 reserved6C[0x27];
    u8 alpha;
    u8 reserved94[0x10];
    u8 accepted, cancelled;
};

struct tagSPRITE_WORK {
    u8 reserved0[6];
    s16 id;
    u8 reserved8[0x5c];
    u8 col[3];
};

struct MEMO_CONTENTS {
    CURSOR *cursor;
    s32 reserved4;
};

struct MENU_ITEM {
    u8 reserved0[0xa];
    s16 x, y;
};

struct tagKEY {
    u32 reserved0;
    u16 triggers;
    u16 repeat;
};

extern "C" {
void *__nw__FUl(u32);
void __dl__FPv(void *);
void menuClose(long);
void menuCloseSync(long, bool);
u8 winSeqCheckMove(long);
void winSeqSetMenu(long, long);
void menuPdaSetSubres(long, long);
tagKEY *windowGetKeyInfo(void);
void menuPdaGetRes(void);
void menuPdaGetSubres(void);
void *menuPdaMemoListGetMenuModelWork(void);
void menuModelSetZoom(void *, f32);
void menuPdaMemoListLoadPokemon(long);
u8 menuPdaMemoListIsLoadHero(void);
void menuPdaMemoListSetHeroMotion(void);
void windowDrawSprite(long, long, tagWINDOW_WORK *, long, long, long);
long zokuseiGetPokemonSpriteID(long, u16);
long menuPdaMemoListGetPokemonID(long);
long pokemonDataBiosGetPtr(long);
void menuPdaMemoWave(long);
void menuPdaMemoWaveInit(void);
void menuPdaMemoListLoadHero(long);
void menuModelSetAngle(void *, f32 *);
void menuModelSetCameraRotation(void *, f32 *);
f32 menuPdaMemoListGetDefaultAngle(long);
u32 pokemonDataBiosGetTokuseiDataId(long, u16);
s8 GSinputGetRightStickXData(long, long);
MENU_ITEM *menuItemBiosGetPtr(long, s16);
long winSpriteGetLayerID(tagWINDOW_WORK *, tagSPRITE_WORK *);
u32 pokemonDataBiosGetWeight(long);
u32 pokemonDataBiosGetHeight(long);
void GSmsgPrintRight(long, long, long, long, long, u32, u32);
long pokecoloGetLanguage(void);
void GSmsgPrintRect(long, long, long, long, long, u32, u32);
s8 GSinputGetRightStickYData(long, long);
u32 GSinputButtonsPressed(long);
f32 *menuModelGetCameraRotation(void *);
void PSVECAdd(f32 *, f32 *, f32 *);
double atan2(double, double);
long pokemonTokuseiDataBiosGetPtr(long);
long pokemonTokuseiDataBiosGetName(long);
u32 pokemonDataBiosGetZokuseiDataId(long, u16);
u16 zokuseiGetWazaJoutai_PokemonId(u16, long);
u16 zokuseiGetWazaJoutaiAsDefenseZokuseiAry(u16, u16 *, long);
void *menuModelGetModelPtr(void *);
void GSmodelDestroyLinkedParticles(void *);
long menuOpenCustom(long, long, ...);
long windowGetActiveID(void);
void winSpriteSetDisp(tagSPRITE_WORK *, long);
void menuPdaMemoListDispPokemonModel(tagWINDOW_WORK *, tagSPRITE_WORK *, long);
u16 memoDataGetCount(long);
const u16 *menuPdaMemoListGetPokemonName(long);
const u16 *GSmsgGetGSchar(u32);
void msgctrlSetValue(long, const void *);
void GSmsgPrint2(long, long, long, u32, u32);
long menuPdaMemoListGetPokemonDataPointer(long);
const void *pokemonDataBiosGetTypeName(long);
}

class menuPdaMemoXD : public MEMO_CONTENTS {
public:
    s32 item;
    s32 itemPrev;
    s32 state;
    f32 f14, f18, f1c, f20;
    u8 reserved24[0xe8 - 0x24];

    void PokemonTokuseiSetumei(tagWINDOW_WORK *, tagSPRITE_WORK *, MEMO_CONTENTS *, u16);
    void PokemonHeight(tagWINDOW_WORK *, tagSPRITE_WORK *, MEMO_CONTENTS *);
    void PokemonWeight(tagWINDOW_WORK *, tagSPRITE_WORK *, MEMO_CONTENTS *);
    void PokemonSyuzoku(tagWINDOW_WORK *, tagSPRITE_WORK *, MEMO_CONTENTS *);
    void PokemonName(tagWINDOW_WORK *, tagSPRITE_WORK *, MEMO_CONTENTS *);
    void PokemonAisyou(tagWINDOW_WORK *, tagSPRITE_WORK *, MEMO_CONTENTS *);
    void PokemonTokusei(tagWINDOW_WORK *, tagSPRITE_WORK *, MEMO_CONTENTS *, u16);
    void Button(tagWINDOW_WORK *);
    void Ctrl(tagWINDOW_WORK *);
    void Cursor(tagWINDOW_WORK *);
    void SetModelAngle(s16);
    void OokisaCameraControl();
    void CameraControl();
    void Release();
    void LoadPokemon(CURSOR *);
    void Init(CURSOR *);
    void _menuClose(long, bool);
    bool TaskCloseCheck();
    u16 GetAisyouIndex(u16);
    void SetJoutaiSprite(tagWINDOW_WORK *, u16);
    void PokemonType(tagWINDOW_WORK *, tagSPRITE_WORK *, MEMO_CONTENTS *, u16);
    CURSOR *Main(CURSOR *);
    s32 TaskOpen();
    void TaskClose(tagWINDOW_WORK *, bool);
};

void *operator new(unsigned long);
void operator delete(void *);

extern "C" s32 menuPdaMemoXDGetItem(void);
extern "C" void menuPdaMemoXDHeight(tagWINDOW_WORK *, tagSPRITE_WORK *);
extern "C" void menuPdaMemoXDWeight(tagWINDOW_WORK *, tagSPRITE_WORK *);
menuPdaMemoXD *pMemo;
static CURSOR _cursor;
static u8 _akagi;
static u16 _heightBuffer[12];

extern "C" { u8 menuPdaMemoListIsTermModel(); void GSsndPlayNow(u32); void menuPlaySe(s32,s32); }

extern "C" void menuPdaMemoWaveHook(tagWINDOW_WORK *, tagSPRITE_WORK *);

extern "C" {
u32 pokemonTokuseiDataBiosGetDoc(long);
u32 GSmsgGetCharLength(const u16 *);
u32 GSmsgGetRect(u32);
void *__nwa__FUl(u32);
void __dla__FPv(void *);
}
static inline s32 memoCopyWordPrefix(const u16 *text,u16 *line,const s32 &endWord) {
    u32 ch;
    u16 *dst;
    const u16 *src;
    s32 spaces;
    s32 copied;
    spaces = 0;
    copied = 0;
    src = text;
    dst = line;
    for (;;) {
        ch = *src;
        if (ch == 0x20 || ch == 0x3000) {
            if (spaces == endWord) break;
            *dst = ch;
            spaces++;
        } else {
            if (ch == 0) break;
            *dst = ch;
        }
        src++;
        dst++;
        copied++;
    }
    line[copied++] = 0;
    return copied;
}

static inline void memoTokuseiSplit(const u16 *text, u16 *buf1, u16 *buf2, s32 fitLine) {
    s32 spaceIdx = 0;
    s32 count1 = 0;
    s32 count2 = 0;
    u8 second = 0;
    u32 total = GSmsgGetCharLength(text);
    u32 ch;
    const u16 *src;
    u32 idx = 0;
    src = text;
    for (;; src++, idx++) {
        ch = *src;
        if (ch == 0xFFFF) {
            continue;
        }
        if (ch == 0x20 || ch == 0x3000) {
            if (spaceIdx == fitLine - 1) {
                second = 1;
            } else if (second != 0) {
                buf2[count2++] = ch;
            } else {
                buf1[count1++] = ch;
            }
            spaceIdx++;
            continue;
        }
        if (ch == 0) {
            if (total <= idx) {
                break;
            }
            continue;
        }
        if (second != 0) {
            buf2[count2++] = ch;
        } else {
            buf1[count1++] = ch;
        }
    }
    buf1[count1] = 0;
    buf2[count2] = 0;
}

void menuPdaMemoXD::_menuClose(long id, bool sync) {
    menuClose(id);
    menuCloseSync(id, sync);
}

#pragma opt_propagation off
bool menuPdaMemoXD::TaskCloseCheck() {
    s32 id = 0;
    s32 current = item;
    switch (current) {
    case 0:
        id = 0x7C;
        break;
    case 1:
        id = 0x7D;
        break;
    case 2:
        id = 0x7D;
        break;
    case 3:
        id = 0x7E;
        break;
    }
    u16 m = id;
    if (m == 0) {
        return true;
    }
    return winSeqCheckMove(m) == 0;
}
#pragma opt_propagation reset

void menuPdaMemoXD::TaskClose(tagWINDOW_WORK *win, bool sync) {
    s32 i = item;
    if (win) {
        win->accepted = 1;
    }
    void *model = menuModelGetModelPtr(menuPdaMemoListGetMenuModelWork());
    if (model) {
        GSmodelDestroyLinkedParticles(model);
    }
    switch (i) {
    case 0:
        if (winSeqCheckMove(0x7C) == 0) {
            _menuClose(0x7C, sync);
        }
        break;
    case 1:
        if (winSeqCheckMove(0x7D) == 0) {
            _menuClose(0x7D, sync);
            menuPdaMemoWaveInit();
        }
        break;
    case 2:
        if (winSeqCheckMove(0x7D) == 0) {
            _menuClose(0x7D, sync);
        }
        break;
    case 3:
        if (winSeqCheckMove(0x7E) == 0) {
            _menuClose(0x7E, sync);
        }
        break;
    }
}

s32 menuPdaMemoXD::TaskOpen() {
    s32 r = -1;
    switch (item) {
    case 0:
        menuCloseSync(0x7C, true);
        r = menuOpenCustom(0x7C, windowGetActiveID(), 0, 0, 1, 1, this);
        break;
    case 1:
        r = menuOpenCustom(0x7D, windowGetActiveID(), 0, 0, 1, 1, this);
        break;
    case 2:
        r = menuOpenCustom(0x7D, windowGetActiveID(), 0, 0, 1, 1, this);
        break;
    case 3:
        menuCloseSync(0x7E, true);
        r = menuOpenCustom(0x7E, windowGetActiveID(), 0, 0, 1, 1, this);
        break;
    }
    return r;
}

void menuPdaMemoXD::Init(CURSOR *) {
    itemPrev = item;
    item = 0;
    itemPrev = 0;
    state = 0x7C;
    cursor = &_cursor;
    f1c = 0.0f;
    f18 = 0.0f;
    f14 = 0.0f;
    f20 = 0.75f;
    SetModelAngle(0);
    menuModelSetZoom(menuPdaMemoListGetMenuModelWork(), f20);
}

void menuPdaMemoXD::LoadPokemon(CURSOR *c) {
    menuPdaMemoListLoadPokemon(c->selected + c->first);
}

void menuPdaMemoXD::Release() {
}

void menuPdaMemoXD::CameraControl() {
    f32 delta[3];
    delta[0] = 0.0f;
    delta[1] = 0.0f;
    delta[2] = 0.0f;
    s8 stickX = GSinputGetRightStickXData(1, 1);
    s8 stickY = GSinputGetRightStickYData(1, 1);
    atan2((double)stickY, (double)stickX);
    delta[0] = 0.016666668f * (-3.1415927f * (f32)stickY / 128.0f);
    delta[1] = 0.016666668f * (3.1415927f * (f32)stickX / 128.0f);
    PSVECAdd(&f14, delta, &f14);
    if (f14 >= 1.5707964f) {
        f14 = 1.5707964f - delta[0];
    }
    if (f14 <= -1.5707964f) {
        f14 = -1.5707964f - delta[0];
    }
    if (GSinputButtonsPressed(1) & 0x20) {
        if (f20 <= 1.2f) {
            f20 += 0.016666668f;
        }
    } else if (GSinputButtonsPressed(1) & 0x40) {
        if (f20 > 0.3f) {
            f20 -= 0.016666668f;
        }
    }
    menuModelSetAngle(menuPdaMemoListGetMenuModelWork(), &f14);
    menuModelSetZoom(menuPdaMemoListGetMenuModelWork(), f20);
}

void menuPdaMemoXD::OokisaCameraControl() {
    f32 delta[3];
    delta[0] = 0.0f;
    delta[1] = 0.0f;
    delta[2] = 0.0f;
    s8 stickX = GSinputGetRightStickXData(1, 1);
    s8 stickY = GSinputGetRightStickYData(1, 1);
    f32 *rotation = menuModelGetCameraRotation(menuPdaMemoListGetMenuModelWork());
    atan2((double)stickY, (double)stickX);
    delta[0] = 0.016666668f * (-3.1415927f * (f32)stickY / 128.0f);
    delta[1] = 0.016666668f * (3.1415927f * (f32)stickX / 128.0f);
    PSVECAdd(rotation, delta, rotation);
    if (rotation[0] >= 0.7853982f) {
        rotation[0] = 0.7853982f;
    }
    if (rotation[0] <= -0.7853982f) {
        rotation[0] = -0.7853982f;
    }
    menuModelSetCameraRotation(menuPdaMemoListGetMenuModelWork(), rotation);
}

void menuPdaMemoXD::SetModelAngle(s16 mode) {
    switch (mode) {
    case 1:
        f14 = 0.0f;
        f18 = 0.0f;
        f1c = 0.0f;
        break;
    case 2:
        f14 = 0.0f;
        f18 = 0.0f;
        f1c = 0.0f;
        break;
    default: {
        f32 z = menuPdaMemoListGetDefaultAngle(2);
        f32 y = menuPdaMemoListGetDefaultAngle(1);
        f14 = menuPdaMemoListGetDefaultAngle(0);
        f18 = y;
        f1c = z;
        break;
    }
    }
    if (mode == 1) {
        f20 = 0.6f;
    } else {
        f20 = 1.0f;
    }
    menuModelSetAngle(menuPdaMemoListGetMenuModelWork(), &f14);
    menuModelSetZoom(menuPdaMemoListGetMenuModelWork(), f20);
    f32 rotation[3];
    rotation[0] = 0.0f;
    rotation[1] = 0.0f;
    rotation[2] = 0.0f;
    menuModelSetCameraRotation(menuPdaMemoListGetMenuModelWork(), rotation);
    if (mode == 2) {
        menuPdaMemoListLoadHero(1);
    } else {
        menuPdaMemoListLoadHero(0);
    }
}

void menuPdaMemoXD::Cursor(tagWINDOW_WORK *window)
{
    s32 previous;
    tagKEY *key=windowGetKeyInfo();
    MEMO_CONTENTS *contents=(MEMO_CONTENTS *)window->contents;
    CURSOR *cursor=contents->cursor;
    s32 total=memoDataGetCount(0);
    u16 repeat=key->repeat;
    s32 visible=8;
    s16 current=item;
    if (menuPdaMemoListIsTermModel()!=1) {
        s16 oldSelected=cursor->selected;
        s16 oldFirst=cursor->first;
        previous=cursor->selected+cursor->first;
        if((s32)total<8)visible=total;
        s16 oldItem=item;
        if(repeat&1) {
            if(previous!=0)GSsndPlayNow(0x450);
            cursor->selected--;
            if(current==1 && cursor->selected+cursor->first>=0)SetModelAngle(1);
            if(current==2) {
                f32 *rotation=menuModelGetCameraRotation(menuPdaMemoListGetMenuModelWork());
                rotation[0]=0.0f;rotation[1]=0.0f;rotation[2]=0.0f;
            }
        } else if(repeat&2) {
            if(total-1!=oldSelected+oldFirst)GSsndPlayNow(0x450);
            cursor->selected++;
            if(current==1 && total!=cursor->selected+cursor->first)SetModelAngle(1);
            if(current==2) {
                f32 *rotation=menuModelGetCameraRotation(menuPdaMemoListGetMenuModelWork());
                rotation[0]=0.0f;rotation[1]=0.0f;rotation[2]=0.0f;
            }
        } else if(repeat&4) {
            if(TaskCloseCheck()) {
                if(current==1)menuPdaMemoWaveInit();
                if(current>0) {
                    GSsndPlayNow(0x453);TaskClose(window,false);current--;
                    itemPrev=item;item=current;
                }
                SetModelAngle(current);
            }
        } else if((repeat&8) && TaskCloseCheck()) {
            if(current==1)menuPdaMemoWaveInit();
            if(current<3) {
                GSsndPlayNow(0x453);TaskClose(window,false);current++;
                itemPrev=item;item=current;
            }
            SetModelAngle(current);
        }
        if((s16)item==1)CameraControl();
        else if((s16)item==2)OokisaCameraControl();
        if(cursor->selected<0) {
            cursor->first+=cursor->selected;cursor->selected=0;
            if(cursor->first<0) {cursor->first=0;cursor->selected=0;}
        } else if(cursor->selected>=visible) {
            cursor->first+=cursor->selected-(visible-1);cursor->selected=visible-1;
            if(cursor->first+cursor->selected>=total) {
                cursor->selected=visible-1;cursor->first=total-visible;
            }
        }
        if(previous!=cursor->selected+cursor->first) {
            LoadPokemon(cursor);menuPlaySe(window->menu,1);
        }
        if(oldItem!=item)menuPlaySe(window->menu,1);
    }
}

void menuPdaMemoXD::Ctrl(tagWINDOW_WORK *win) {
    switch (win->phase) {
    case 0:
        if (win->step == 0) {
            winSeqSetMenu(win->menu, 0x132);
            win->step = 1;
            menuPdaSetSubres(-1, 2);
        }
        break;
    case 2:
        if (item == 2 && menuPdaMemoListIsLoadHero() == 0) {
            menuPdaMemoListSetHeroMotion();
        }
        break;
    case 3:
        if (win->step == 0) {
            winSeqSetMenu(win->menu, 0x136);
            win->step = 1;
        }
        break;
    }
}

void menuPdaMemoXD::Button(tagWINDOW_WORK *win) {
    if (win) {
        u16 trig = windowGetKeyInfo()->triggers;
        menuPdaGetRes();
        menuPdaGetSubres();
        if (winSeqCheckMove(win->menu) == 0) {
            if (trig & 0x10) {
                s32 i = item;
                if (i == 1) {
                    itemPrev = i;
                    item = i;
                    win->accepted = 1;
                }
            }
            if (trig & 0x20) {
                win->accepted = 1;
                win->cancelled = 1;
            }
        }
    }
}

CURSOR *menuPdaMemoXD::Main(CURSOR *c) {
    _cursor.selected = c->selected;
    _cursor.first = c->first;
    while (1) {
        cursor = &_cursor;
        if (TaskOpen() == -1) {
            break;
        }
        s32 i = item;
        if (i == itemPrev && i == 1) {
            menuPdaMemoWave(_cursor.selected + _cursor.first);
        }
    }
    TaskClose(0, true);
    menuPdaSetSubres(-1, 1);
    menuPdaMemoListLoadHero(0);
    return &_cursor;
}

void menuPdaMemoXD::PokemonName(tagWINDOW_WORK *win, tagSPRITE_WORK *spr, MEMO_CONTENTS *c) {
    CURSOR *cur = c->cursor;
    const u16 *name = menuPdaMemoListGetPokemonName(cur->selected + cur->first);
    if (name == 0) {
        name = GSmsgGetGSchar(1);
    }
    msgctrlSetValue(0x37, name);
    GSmsgPrint2(win->layer, 0, 0, win->alpha | 0xFFFFFF00, 0x4275);
}

void menuPdaMemoXD::PokemonType(tagWINDOW_WORK *win, tagSPRITE_WORK *spr, MEMO_CONTENTS *c, u16 idx) {
    CURSOR *cur = c->cursor;
    long data = pokemonDataBiosGetPtr(menuPdaMemoListGetPokemonID(cur->selected + cur->first));
    if (idx == 0) {
        windowDrawSprite(0, 0, win, zokuseiGetPokemonSpriteID(data, idx), 0, win->layer);
        return;
    }
    long first = zokuseiGetPokemonSpriteID(data, 0);
    long second = zokuseiGetPokemonSpriteID(data, idx);
    if ((u16)second != 0 && (u16)first != (u16)second) {
        windowDrawSprite(0, 0, win, second, 0, win->layer);
    }
}

void menuPdaMemoXD::PokemonTokusei(tagWINDOW_WORK *win, tagSPRITE_WORK *spr, MEMO_CONTENTS *c, u16 idx) {
    CURSOR *cur = c->cursor;
    long pokemon = pokemonDataBiosGetPtr(menuPdaMemoListGetPokemonID(cur->selected + cur->first));
    u8 first = pokemonDataBiosGetTokuseiDataId(pokemon, 0);
    u8 tokusei = pokemonDataBiosGetTokuseiDataId(pokemon, idx);
    if (idx == 0) {
        if (tokusei != 0) {
            const u16 *name = GSmsgGetGSchar(pokemonTokuseiDataBiosGetName(pokemonTokuseiDataBiosGetPtr(tokusei)));
            msgctrlSetValue(0x37, name);
            GSmsgPrint2(win->layer, 0, 0, win->alpha | 0xFFFFFF00, 0x4278);
        }
    } else if (tokusei != 0 && tokusei != first) {
        const u16 *name = GSmsgGetGSchar(pokemonTokuseiDataBiosGetName(pokemonTokuseiDataBiosGetPtr(tokusei)));
        msgctrlSetValue(0x37, name);
        GSmsgPrint2(win->layer, 0, 0, win->alpha | 0xFFFFFF00, 0x4278);
    }
}

void menuPdaMemoXD::PokemonTokuseiSetumei(tagWINDOW_WORK *window,tagSPRITE_WORK *sprite,MEMO_CONTENTS *contents,u16 index)
{
    CURSOR *cursor=contents->cursor;
    long data=pokemonDataBiosGetPtr(menuPdaMemoListGetPokemonID(cursor->selected+cursor->first));
    MENU_ITEM *item=menuItemBiosGetPtr(0x7E,sprite->id);
    GSmsgGetGSchar(0x3BBC);
    u8 first=pokemonDataBiosGetTokuseiDataId(data,0);
    u32 ability=(u8)pokemonDataBiosGetTokuseiDataId(data,index);
    if(index!=0 && ability==first)ability=0;
    if((u16)ability!=0) {
        u16 *line1;
        const u16 *text;
        s32 size;
        u16 *line2;
        s32 word;
        u32 length;
        s32 splitWord;
        u8 overflow;
        text=GSmsgGetGSchar(pokemonTokuseiDataBiosGetDoc(pokemonTokuseiDataBiosGetPtr(ability)));
        length=GSmsgGetCharLength(text);
        size=(length+2)*2;
        line1=(u16 *)__nwa__FUl(size);
        line2=(u16 *)__nwa__FUl(size);
        word=0;
        splitWord=0;
        overflow=0;
        for (;;) {
            s32 out=memoCopyWordPrefix(text,line1,word++);
            msgctrlSetValue(0x37,(const void *)(u32)line1);
            u32 rect=GSmsgGetRect(0x4276);
            if((rect>>16)<=(u32)item->x)splitWord=word;
            if(!((rect/65536)<=(u32)*(volatile s16 *)&item->x))overflow=1;
            if(!((u32)out<length))break;
        }
        if(overflow!=0) {
            memoTokuseiSplit(text,line1,line2,splitWord);
            msgctrlSetValue(0x37,(const void *)(u32)line1);
            GSmsgPrint2(window->layer,0,0,window->alpha|0xFFFFFF00,0x4276);
            msgctrlSetValue(0x37,line2);
            GSmsgPrint2(window->layer,0,18,window->alpha|0xFFFFFF00,0x4276);
        } else {
            msgctrlSetValue(0x37,text);
            GSmsgPrint2(window->layer,0,0,window->alpha|0xFFFFFF00,0x4276);
        }
        __dla__FPv(line1);__dla__FPv(line2);
    }
}

u16 menuPdaMemoXD::GetAisyouIndex(u16 x) {
    u16 tbl[18] = {0, 1, 3, 4, 2, 6, 5, 7, 8, 10, 11, 13, 12, 15, 14, 16, 17, 9};
    if ((s32)x > 0x12) {
        return 0;
    }
    return tbl[x];
}

void menuPdaMemoXD::SetJoutaiSprite(tagWINDOW_WORK *win, u16 joutai) {
    u16 a[4] = {0x43, 0x42, 0x3F, 0x41};
    u16 b[4] = {0x16A, 0x16B, 0x16C, 0x16D};
    for (u16 i = 0; i < 4; i++) {
        if (joutai == a[i]) {
            windowDrawSprite(0, 0, win, b[i], 0, win->layer);
        }
    }
}

void menuPdaMemoXD::PokemonAisyou(tagWINDOW_WORK *win, tagSPRITE_WORK *spr, MEMO_CONTENTS *c) {
    s32 ids[17] = {0x144, 0x145, 0x146, 0x147, 0x148, 0x149, 0x14A, 0x14B, 0x14C, 0x14D, 0x14E, 0x14F, 0x150, 0x151, 0x152, 0x153, 0x154};
    u16 types[2];
    long index = c->cursor->selected + c->cursor->first;
    long data = menuPdaMemoListGetPokemonDataPointer(index);
    long pokemonId = menuPdaMemoListGetPokemonID(index);
    u16 i;
    for (i = 0; i < 0x11; i++) {
        if (spr->id == ids[i]) {
            break;
        }
    }
    u16 aisyou = GetAisyouIndex(i);
    types[0] = (u8)pokemonDataBiosGetZokuseiDataId(data, 0);
    long count = 1;
    types[1] = (u8)pokemonDataBiosGetZokuseiDataId(data, 1);
    if (types[1] != 0) {
        count = 2;
    }
    u16 joutai;
    if (_akagi != 0) {
        joutai = zokuseiGetWazaJoutai_PokemonId(aisyou, pokemonId);
    } else {
        joutai = zokuseiGetWazaJoutaiAsDefenseZokuseiAry(aisyou, types, count);
    }
    SetJoutaiSprite(win, joutai);
}

void menuPdaMemoXD::PokemonSyuzoku(tagWINDOW_WORK *win, tagSPRITE_WORK *spr, MEMO_CONTENTS *c) {
    CURSOR *cur = c->cursor;
    msgctrlSetValue(0x31, pokemonDataBiosGetTypeName(menuPdaMemoListGetPokemonDataPointer(cur->selected + cur->first)));
    GSmsgPrint2(win->layer, 0, 0, win->alpha | 0xFFFFFF00, 0x3B9B);
}

void menuPdaMemoXD::PokemonWeight(tagWINDOW_WORK *win, tagSPRITE_WORK *spr, MEMO_CONTENTS *c) {
    long data = menuPdaMemoListGetPokemonDataPointer(c->cursor->selected + c->cursor->first);
    MENU_ITEM *item = menuItemBiosGetPtr(0x7C, spr->id);
    long layer = winSpriteGetLayerID(win, spr);
    u32 weight = pokemonDataBiosGetWeight(data);
    if (pokecoloGetLanguage() == 2) {
        u32 pounds = (u32)(2.2045856f * (f32)(u16)weight + 0.5f);
        msgctrlSetValue(0x34, (const void *)(pounds / 10));
        msgctrlSetValue(0x35, (const void *)(pounds % 10));
        GSmsgPrintRect(layer, 0, 0, item->x, item->y, win->alpha | 0xFFFFFF00, 0x3BA1);
    } else {
        msgctrlSetValue(0x34, (const void *)((u16)weight / 10));
        msgctrlSetValue(0x35, (const void *)((u16)weight % 10));
        GSmsgPrintRect(layer, 0, 0, item->x, item->y, win->alpha | 0xFFFFFF00, 0x3BA1);
    }
}

void menuPdaMemoXD::PokemonHeight(tagWINDOW_WORK *win, tagSPRITE_WORK *spr, MEMO_CONTENTS *c) {
    long data = menuPdaMemoListGetPokemonDataPointer(c->cursor->selected + c->cursor->first);
    MENU_ITEM *item = menuItemBiosGetPtr(0x7C, spr->id);
    long layer = winSpriteGetLayerID(win, spr);
    u32 height = pokemonDataBiosGetHeight(data);
    s32 pos;
    u32 value;
    s32 count;
    u32 digit;
    if (pokecoloGetLanguage() == 2) {
        f32 meters = (f32)(u16)height / 10.0f;
        f32 scaled = 39.37f * meters;
        u32 inches = (u32)(0.5f + scaled);
        value = inches % 12 + inches / 12 * 100;
        count = 3;
        pos = 10;
        _heightBuffer[--pos] = 0;
        _heightBuffer[--pos] = 0x27;
        _heightBuffer[--pos] = 0x27;
        for (;;) {
            digit = value % 10;
            value /= 10;
            if (count <= 0) {
                if (digit == 0) break;
            } else {
                count--;
            }
            u16 ch = digit + 0x30;
            _heightBuffer[--pos] = ch;
            if (count == 1) {
                _heightBuffer[--pos] = 0x27;
            }
        }
        msgctrlSetValue(0x37, &_heightBuffer[pos]);
        GSmsgPrintRight(layer, 0, 0, item->x, item->y, win->alpha | 0xFFFFFF00, 0x4276);
    } else {
        msgctrlSetValue(0x34, (const void *)((u16)height / 10));
        msgctrlSetValue(0x35, (const void *)((u16)height % 10));
        GSmsgPrintRect(layer, 0, 0, item->x, item->y, win->alpha | 0xFFFFFF00, 0x3BA2);
    }
}

extern "C" s32 menuPdaMemoXDCtrl(tagWINDOW_WORK *win) {
    if (pMemo == 0) {
        return 0;
    }
    pMemo->Ctrl(win);
    return 0;
}

extern "C" s32 menuPdaMemoXDCursor(tagWINDOW_WORK *win) {
    if (pMemo == 0) {
        return 0;
    }
    pMemo->Cursor(win);
    return 0;
}

extern "C" void menuPdaMemoXDButton(tagWINDOW_WORK *win) {
    if (pMemo) {
        pMemo->Button(win);
    }
}

extern "C" CURSOR *menuPdaMemoXDMain(CURSOR *c) {
    menuPdaMemoXD *p = new menuPdaMemoXD;
    if (p) {
        p->Init(c);
    }
    pMemo = p;
    p->Main(c);
    p = pMemo;
    if (p) {
        p->Release();
        delete p;
    }
    pMemo = 0;
    return &_cursor;
}

extern "C" s32 menuPdaMemoXDHook(tagWINDOW_WORK *arg0, tagSPRITE_WORK *arg1) {
    s16 temp_r0;
    s32 temp_r30;
    u8 temp_r29;
    u16 var_r0;
    CURSOR *temp_r4;
    MEMO_CONTENTS *contents;

    if (pMemo == 0) {
        return 0;
    }
    temp_r0 = arg1->id;
    contents = (MEMO_CONTENTS *)arg0->contents;
    switch (temp_r0) {                              /* irregular */
    case 0xFD:
        pMemo->PokemonType(arg0,arg1,contents,0);
        break;
    case 0xFE:
        pMemo->PokemonType(arg0,arg1,contents,1);
        break;
    case 0x103:
        pMemo->PokemonTokusei(arg0,arg1,contents,0);
        break;
    case 0x102:
        pMemo->PokemonTokusei(arg0,arg1,contents,1);
        break;
    case 0x105:
        pMemo->PokemonSyuzoku(arg0,arg1,contents);
        break;
    case 0x106:
        pMemo->PokemonName(arg0,arg1,contents);
        break;
    case 0x100:
        arg1->col[0] = 0xD5;
        arg1->col[1] = 0xAA;
        arg1->col[2] = 0x33;
        pMemo->PokemonWeight(arg0,arg1,contents);
        break;
    case 0x101:
        arg1->col[0] = 0xD5;
        arg1->col[1] = 0xAA;
        arg1->col[2] = 0x33;
        pMemo->PokemonHeight(arg0,arg1,contents);
        break;
    case 0x104:
        arg1->col[0] = 0xD5;
        arg1->col[1] = 0xAA;
        arg1->col[2] = 0x33;
        break;
    case 0x10B:
        menuPdaMemoWaveHook(arg0, arg1);
        break;
    case 0x144: case 0x145: case 0x146: case 0x147: case 0x148: case 0x149: case 0x14A: case 0x14B: case 0x14C: case 0x14D: case 0x14E: case 0x14F: case 0x150: case 0x151: case 0x152: case 0x153: case 0x154:
        pMemo->PokemonAisyou(arg0,arg1,contents);
        break;
    case 0x15A:
        pMemo->PokemonTokuseiSetumei(arg0,arg1,contents,0);
        break;
    case 0x15B:
        pMemo->PokemonTokusei(arg0,arg1,contents,0);
        break;
    case 0x157:
        pMemo->PokemonTokuseiSetumei(arg0,arg1,contents,1);
        break;
    case 0x158:
        pMemo->PokemonTokusei(arg0,arg1,contents,1);
        break;
    case 0x15D:
        pMemo->PokemonSyuzoku(arg0,arg1,contents);
        break;
    case 0x15E:
        pMemo->PokemonName(arg0,arg1,contents);
        break;
    case 0x155:
        pMemo->PokemonType(arg0,arg1,contents,0);
        break;
    case 0x156:
        pMemo->PokemonType(arg0,arg1,contents,1);
        break;
    case 0x15C:
        {
        const u16 *a0 = GSmsgGetGSchar(0x3B68);
        msgctrlSetValue(0x4D, a0);
        const u16 *a1 = GSmsgGetGSchar(0x3B69);
        msgctrlSetValue(0x37, a1);
        }
        GSmsgPrint2(arg0->layer, 0, 0, arg0->alpha | ~0xFF, 0x4278);
        break;
    case 0x159:
        temp_r4 = contents->cursor;
        temp_r30 = pokemonDataBiosGetPtr(menuPdaMemoListGetPokemonID(temp_r4->selected + temp_r4->first));
        temp_r29 = pokemonDataBiosGetTokuseiDataId(temp_r30,0);
        var_r0 = (u8)pokemonDataBiosGetTokuseiDataId(temp_r30, 1);
        if ((u32)var_r0 == temp_r29) {
            var_r0 = 0;
        }
        if ((u16) var_r0 != 0) {
            const u16 *a0 = GSmsgGetGSchar(0x3B68);
            msgctrlSetValue(0x4D, a0);
            const u16 *a1 = GSmsgGetGSchar(0x3B6A);
            msgctrlSetValue(0x37, a1);
            GSmsgPrint2(arg0->layer, 0, 0, arg0->alpha | ~0xFF, 0x4278);
        }
        break;
    }
    return 0;
}

extern "C" s32 menuPdaMemoXDGetItem(void) {
    if (pMemo == 0) {
        return 0;
    }
    return pMemo->item;
}

extern "C" void menuPdaMemoXDWeight(tagWINDOW_WORK *win, tagSPRITE_WORK *spr) {
    if (pMemo) {
        spr->col[0] = 0xD5;
        spr->col[1] = 0xAA;
        spr->col[2] = 0x33;
        pMemo->PokemonWeight(win, spr, pMemo);
    }
}

extern "C" void menuPdaMemoXDHeight(tagWINDOW_WORK *win, tagSPRITE_WORK *spr) {
    if (pMemo) {
        spr->col[0] = 0xD5;
        spr->col[1] = 0xAA;
        spr->col[2] = 0x33;
        pMemo->PokemonHeight(win, spr, pMemo);
    }
}

extern "C" void menuPdaMemoBackHook(tagWINDOW_WORK *win, tagSPRITE_WORK *spr) {
    menuPdaGetRes();
    menuPdaGetSubres();
    switch (spr->id) {
    case 0xB5:
    case 0xB6:
    case 0xB7:
    case 0xB8:
        if (menuPdaMemoXDGetItem() == 3) {
            winSpriteSetDisp(spr, 1);
        } else {
            winSpriteSetDisp(spr, 0);
        }
        break;
    case 0xB1:
    case 0xB2:
    case 0xB3:
    case 0xB4:
        if (menuPdaMemoXDGetItem() == 0) {
            winSpriteSetDisp(spr, 1);
        } else {
            winSpriteSetDisp(spr, 0);
        }
        break;
    case 0xAD:
    case 0xAE:
    case 0xAF:
    case 0xB0:
        if (menuPdaMemoXDGetItem() == 1 || menuPdaMemoXDGetItem() == 2) {
            winSpriteSetDisp(spr, 1);
        } else {
            winSpriteSetDisp(spr, 0);
        }
        break;
    case 0xBC:
    case 0xBD:
    case 0xBE:
    case 0xBF:
    case 0xC0:
    case 0xC1:
    case 0xC2:
    case 0xC3:
        if (menuPdaMemoXDGetItem() == 1) {
            winSpriteSetDisp(spr, 1);
        } else {
            winSpriteSetDisp(spr, 0);
        }
        break;
    case 0xC4:
        if (menuPdaMemoXDGetItem() == 0) {
            winSpriteSetDisp(spr, 1);
            msgctrlSetValue(0x34, (const void *)memoDataGetCount(0));
        } else {
            winSpriteSetDisp(spr, 0);
        }
        break;
    case 0xBA:
        if (menuPdaMemoXDGetItem() == 1) {
            menuPdaMemoListDispPokemonModel(win, spr, 2);
        }
        break;
    case 0x1C7:
        if (menuPdaMemoXDGetItem() == 2) {
            menuPdaMemoListDispPokemonModel(win, spr, 3);
        }
        break;
    case 0xB9:
        if (menuPdaMemoXDGetItem() == 3) {
            menuPdaMemoListDispPokemonModel(win, spr, 0);
        }
        break;
    case 0xBB:
        if (menuPdaMemoXDGetItem() == 0) {
            menuPdaMemoListDispPokemonModel(win, spr, 1);
        }
        break;
    case 0x16A:
        if (menuPdaMemoXDGetItem() == 2) {
            winSpriteSetDisp(spr, 1);
            menuPdaMemoXDWeight(win, spr);
        } else {
            winSpriteSetDisp(spr, 0);
        }
        break;
    case 0x16B:
        if (menuPdaMemoXDGetItem() == 2) {
            winSpriteSetDisp(spr, 1);
            menuPdaMemoXDHeight(win, spr);
        } else {
            winSpriteSetDisp(spr, 0);
        }
        break;
    }
}
