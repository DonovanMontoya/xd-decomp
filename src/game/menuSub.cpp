#include <game/menuSubLayout.hpp>
#include <game/pxdvs/GSAPI/GSgfxM/vf.hpp>
#include <game/pxdvs/GSAPI/GSprim/GSprim.hpp>
#include <dolphin/gx/GXVert.h>
#include <libc/string.h>

enum GSgfxLayerID { GSGFX_LAYER_ID_DUMMY };
enum menuSubCursorBackColor { MENUSUB_CURSORBACK_COLOR_0, MENUSUB_CURSORBACK_COLOR_1 };

struct MenuSubSpriteVal {
    u8 reserved0[4];
    s16 width;
    s16 height;
};

struct MenuSubCursorAnimeWork {
    f32 x;
    f32 y;
    f32 fromX;
    f32 fromY;
    f32 toX;
    f32 toY;
    u32 color;
    s16 time;
    s16 duration;
    f32 sec;
    u8 cur[4];
    u8 from[4];
    u8 to[4];
};

class Pokemon;
class PokemonData;

extern "C" {
u32 GSinputButtonsChanged(s32);
u32 GSinputButtonsPressed(s32);
s32 GScharCmp(s32, s32);
s32 GSmsgGetGSchar(u32);
void GSthreadSwitch(void);
double cos(double);
s32 menuCB_GetDisconnectedGBA(void);
void menuClose(s32);
void menuCloseCustom(s32, s32, s32);
void menuCloseSync(s32, s32);
f32 menuGetTotalTime(void);
void* menuItemBiosGetPtr(s32, s32);
s32 menuOpenCustom(s32, s32, ...);
void menuSetPosition(s16, s16, s16);
s32 menuSpriteBiosGetPtr(u16);
MenuSubSpriteVal* menuSpriteBiosGetValPtr(s32);
u16 pokemonBiosGetPokemonDataId(s32);
u8 pokemonCheckValid(s32);
s32 pokemonDataBiosGetName(void*);
void* pokemonDataBiosGetPtr(u16);
s32 pokemonGetSex(s32);
s32 pokemonGetStatus(s32, s32, s32, s32);
f32 timeGetLastFrameSec(void);
s32 timeGetLastFrameTime(void);
void winSpriteSetDisp(tagSPRITE_WORK*, s32);
u8 windowCheckCursor(s32, s32);
s32 windowGetActiveID(void);
s32 windowGetValue(s32);
tagWINDOW_WORK* windowSearchID(s32);
void windowDrawSprite2(s16, s16, s16, s16, u32, void*, u32, s32, s32);
void menuSubCursorAnimeInit(void);
}

static s32 _animAlpha(void);
static void _menuSubDrawCursorBackSub(GSgfxLayerID layer, long x, long y, long w, long h, unsigned long color, unsigned char alpha, unsigned char kind, menuSubCursorBackColor col, bool anim);
static void menuSubCheckSelectSub(tagWINDOW_WORK* win, tagSPRITE_WORK* sprite, long value);
static u8 menuSubOpenNumberInputSub(unsigned long type, unsigned long* out, unsigned char mode, short x, short y, bool close, unsigned short* (*fn)(unsigned long));

extern "C" {
extern MenuSubCursorAnimeWork _cursorAnimeWork;
}
MenuSubCursorAnimeWork _cursorAnimeWork;
static f32 _cursorTimer;

static f32 _cursorSec = 0.5f;
static f32 _max_alpha = 255.0f;
static f32 _min_alpha = 128.0f;

extern "C" {

s32 menuSubGetKaiwaCloseWindowID(void) {
    return 0x3DF;
}

s32 menuSubGetKaiwaCsrID(void) {
    return 0xBA;
}


void menuSubDrawMsgWindow2(GSgfxLayerID layer, long x, long y, long w, long h, unsigned char alpha) {
    if (GSgfxLayerFindByID(layer) != 0) {
        short left;
        short right;
        short sideH;
        short bottom;
        MenuSubSpriteVal* corner;
        short top;
        u32 color;
        MenuSubSpriteVal* edge;
        MenuSubSpriteVal* side;
        short edgeW;

        corner = menuSpriteBiosGetValPtr(menuSpriteBiosGetPtr(0xB3));
        left = (x - corner->width / 2) - 15;
        right = ((x + w) - corner->width / 2) + 15;
        top = (y - corner->height / 2) - 10;
        bottom = ((y + h) - corner->height / 2) + 10;
        color = alpha | ~0xFF;
        windowDrawSprite2(left, top, corner->width, corner->height, color, 0, 0xB3, 0, layer);
        windowDrawSprite2(right, top, corner->width, corner->height, color, 0, 0xB3, 1, layer);
        windowDrawSprite2(left, bottom, corner->width, corner->height, color, 0, 0xB3, 2, layer);
        windowDrawSprite2(right, bottom, corner->width, corner->height, color, 0, 0xB3, 3, layer);
        edge = menuSpriteBiosGetValPtr(menuSpriteBiosGetPtr(0xB2));
        edgeW = (right - left) - corner->width;
        windowDrawSprite2(left + corner->width, top, edgeW, edge->height, color, 0, 0xB2, 0, layer);
        windowDrawSprite2(left + corner->width, bottom, edgeW, edge->height, color, 0, 0xB2, 2, layer);
        side = menuSpriteBiosGetValPtr(menuSpriteBiosGetPtr(0xB1));
        sideH = (bottom - top) - corner->height;
        windowDrawSprite2(left, top + corner->height, side->width, sideH, color, 0, 0xB1, 0, layer);
        windowDrawSprite2(right, top + corner->height, side->width, sideH, color, 0, 0xB1, 1, layer);
        menuSpriteBiosGetValPtr(menuSpriteBiosGetPtr(0xB0));
        windowDrawSprite2(left + corner->width, top + corner->height, edgeW, sideH, color, 0, 0xB0, 0, layer);
    }
}

void menuSubDrawNormalWindow2(GSgfxLayerID layer, long x, long y, long width, long height, unsigned char alpha) {
    if (GSgfxLayerFindByID(layer) == 0) {
        return;
    }

    const s32 margin = 10;
    MenuSubSpriteVal *topCorner =
        menuSpriteBiosGetValPtr(menuSpriteBiosGetPtr(0x69));
    s16 left = x - topCorner->width / 2 - margin;
    s16 right = x + width - topCorner->width / 2 + margin;
    MenuSubSpriteVal *bottomCorner =
        menuSpriteBiosGetValPtr(menuSpriteBiosGetPtr(0x67));
    s16 top = y - topCorner->height / 2 - margin;
    s32 bottom = (s16)(y + height - topCorner->height / 2 + margin);
    u32 color = alpha | 0xFFFFFF00;

    windowDrawSprite2(left, top, topCorner->width, topCorner->height, color, 0,
                      0x69, 0, layer);
    windowDrawSprite2(right, top, topCorner->width, topCorner->height, color, 0,
                      0x69, 1, layer);
    windowDrawSprite2(left, bottom, bottomCorner->width, bottomCorner->height, color, 0,
                      0x67, 0, layer);
    windowDrawSprite2(right, bottom, bottomCorner->width, bottomCorner->height, color, 0,
                      0x67, 1, layer);

    MenuSubSpriteVal *topEdge =
        menuSpriteBiosGetValPtr(menuSpriteBiosGetPtr(0x66));
    s16 spanX = right - left - topCorner->width;
    windowDrawSprite2(left + topCorner->width, top, spanX, topEdge->height, color, 0,
                      0x66, 0, layer);

    MenuSubSpriteVal *bottomEdge =
        menuSpriteBiosGetValPtr(menuSpriteBiosGetPtr(0x65));
    windowDrawSprite2(left + topCorner->width, bottom, spanX, bottomEdge->height, color, 0,
                      0x65, 0, layer);

    MenuSubSpriteVal *sideEdge =
        menuSpriteBiosGetValPtr(menuSpriteBiosGetPtr(0x68));
    s16 spanY = bottom - top - topCorner->height;
    windowDrawSprite2(left, top + topCorner->height, sideEdge->width, spanY, color, 0,
                      0x68, 0, layer);
    windowDrawSprite2(right, top + topCorner->height, sideEdge->width, spanY, color, 0,
                      0x68, 1, layer);

    menuSpriteBiosGetValPtr(menuSpriteBiosGetPtr(0x64));
    windowDrawSprite2(left + topCorner->width, top + topCorner->height, spanX, spanY, color, 0,
                      0x64, 0, layer);
}

void menuSubDrawCursorBack2(GSgfxLayerID layer, long x, long y, long w, long h, unsigned char alpha, unsigned char kind, menuSubCursorBackColor col) {
    _menuSubDrawCursorBackSub(layer, x, y, w, h, 0xFFFFFF00, alpha, kind, col, true);
}

void menuSubDrawCursorBackAnimeOnOffAuto(unsigned long id, GSgfxLayerID layer, long x, long y, long w, long h, unsigned char alpha, unsigned char kind) {
    if (id == (unsigned long)windowSearchID(windowGetActiveID())) {
        _menuSubDrawCursorBackSub(layer, x, y, w, h, 0xFFFFFF00, alpha, kind, (menuSubCursorBackColor)0, true);
    } else {
        _menuSubDrawCursorBackSub(layer, x, y, w, h, 0xFFFFFF00, alpha, kind, (menuSubCursorBackColor)0, false);
    }
}

void menuSubDrawCursorBackAnimeOnOff(GSgfxLayerID layer, long x, long y, long w, long h, unsigned char alpha, unsigned char kind, bool anim) {
    _menuSubDrawCursorBackSub(layer, x, y, w, h, 0xFFFFFF00, alpha, kind, (menuSubCursorBackColor)0, anim);
}

void menuSubDrawCursorBack(GSgfxLayerID layer, long x, long y, long w, long h, unsigned char alpha, unsigned char kind) {
    _menuSubDrawCursorBackSub(layer, x, y, w, h, 0xFFFFFF00, alpha, kind, (menuSubCursorBackColor)0, true);
}

}

static inline s32 getSpritePtr(u32 id) { return menuSpriteBiosGetPtr(id); }
static inline void _drawBack(GSgfxLayerID layer, long x, long y, long w, unsigned long color, menuSubCursorBackColor col, u8 scaled, long &midW) {
    u32 midId;
    s32 midPtr;
    u32 leftId;
    short px;
    s32 leftPtr;
    MenuSubSpriteVal* left;
    short py;
    MenuSubSpriteVal* mid;
    px = x;
    py = y;
    if (col == 0) {
        leftId = 0xBF;
        midId = 0xC0;
    } else {
        leftId = 0x1F6;
        midId = 0x1F7;
    }
    leftPtr = getSpritePtr(leftId);
    midPtr = getSpritePtr(midId);
    left = menuSpriteBiosGetValPtr(leftPtr);
    mid = menuSpriteBiosGetValPtr(midPtr);
    color |= scaled;
    midW = w - left->width - left->width;
    windowDrawSprite2(px, py, left->width, left->height, color, 0, leftId, 0, layer);
    px += left->width;
    windowDrawSprite2(px, py, midW, mid->height, color, 0, midId, 0, layer);
    px += midW;
    windowDrawSprite2(px, py, left->width, left->height, color, 0, leftId, 1, layer);
}
static void _menuSubDrawCursorBackSub(GSgfxLayerID layer, long x, long y, long w, long h, unsigned long color, unsigned char alpha, unsigned char kind, menuSubCursorBackColor col, bool anim) {
    long midW;
    s32 midPtr;
    u32 c;
    s32 leftPtr;
    MenuSubSpriteVal* left;
    MenuSubSpriteVal* mid;
    u8 scaled;
    short py;
    short px;
    u8 a;
    u32 prod;

    _animAlpha();
    a = anim ? _animAlpha() : 0xFF;
    prod = a;
    prod *= alpha;
    scaled = (u16)prod / 255;
    if (GSgfxLayerFindByID(layer) != 0) {
        if (kind == 0) {
            px = x;
            py = y;
            leftPtr = menuSpriteBiosGetPtr(0xBB);
            midPtr = menuSpriteBiosGetPtr(0xBC);
            left = menuSpriteBiosGetValPtr(leftPtr);
            mid = menuSpriteBiosGetValPtr(midPtr);
            c = color | scaled;
            midW = w - left->width - left->width;
            windowDrawSprite2(px, py, left->width, left->height, c, 0, 0xBB, 0, layer);
            px += left->width;
            windowDrawSprite2(px, py, midW, mid->height, c, 0, 0xBC, 0, layer);
            px += midW;
            windowDrawSprite2(px, py, left->width, left->height, c, 0, 0xBB, 1, layer);
            return;
        }
        _drawBack(layer, x, y, w, color, col, scaled, midW);
    }
}

extern "C" {

void menuSubAnimAlpha(void) {
    _animAlpha();
}

}

static s32 _animAlpha(void) {
    f32 rate = 6.2831855f / _cursorSec;
    f32 t = menuGetTotalTime();
    t *= rate;
    f32 range = _max_alpha - _min_alpha;
    f32 v;
    f32 c;
    _cursorTimer = t;
    c = (f32)cos(t);
    v = (range * ((1.0f + c) / 2.0f));
    v += _min_alpha;
    if (v > 255.0f) {
        v = 255.0f;
    }
    return (s32)v;
}

extern "C" {

s32 menuSubCheckSelect(tagWINDOW_WORK* win, tagSPRITE_WORK* sprite) {
    switch (sprite->id) {
    case 0x39:
    case 0x4B:
        menuSubCheckSelectSub(win, sprite, 0);
        break;
    case 0x3A:
    case 0x4C:
        menuSubCheckSelectSub(win, sprite, 1);
        break;
    }
    return 0;
}

}

static void menuSubCheckSelectSub(tagWINDOW_WORK* win, tagSPRITE_WORK* sprite, long value) {
    if (win->pos.selected == value) {
        winSpriteSetDisp(sprite, 1);
    } else {
        winSpriteSetDisp(sprite, 0);
    }
}

extern "C" {

void menuSubSleep(f32 seconds) {
    f32 elapsed = 0.0f;
    while (elapsed < seconds) {
        GSthreadSwitch();
        elapsed += timeGetLastFrameSec();
    }
}

void menuSubKeyWait(void) {
    while (((GSinputButtonsPressed(1) & GSinputButtonsChanged(1)) & 0x300) == 0) {
        GSthreadSwitch();
    }
}

u32 menuSubCalcColor(u8* a, u8* b) {
    return (u8)((b[0x67] * a[0x93]) / 255) | (((u8)((b[0x66] * a[0x92]) / 255) << 8) | (((u8)((b[0x64] * a[0x90]) / 255) << 24) | ((u8)((b[0x65] * a[0x91]) / 255) << 16)));
}

}

extern "C" {

s32 menuSubOpenSelect_gba(u8 mode, s32* items, s32 count, long x, long y, s32 arg5, s32 arg6, u8 arg7, u8 arg8) {
    s32 result;
    result = 0;
    menuSubCursorAnimeInit();
    menuOpenCustom(0xAE, windowGetActiveID(), &arg5, 0, 0, 6, mode, items, count, arg6, arg7, arg8);
    menuSetPosition(0xAE, x, y);
    do {
        GSthreadSwitch();
        if (menuCB_GetDisconnectedGBA() != 0) {
            result = -2;
            tagWINDOW_WORK* win = windowSearchID(0xAE);
            win->finished = 1;
            win->cancelled = 1;
        }
    } while (windowCheckCursor(0xAE, 0));
    if (result != -2) {
        result = windowGetValue(0xAE);
    }
    menuCloseCustom(0xAE, 0, 1);
    return result;
}

s32 menuSubOpenSelect3(u8 mode, s32* items, s32 count, long x, long y, s32 arg5, s32 arg6, u8 arg7, u8 arg8) {
    s32 result;
    menuSubCursorAnimeInit();
    menuOpenCustom(0xAE, windowGetActiveID(), &arg5, 0, 0, 6, mode, items, count, arg6, arg7, arg8);
    menuSetPosition(0xAE, x, y);
    windowCheckCursor(0xAE, 1);
    result = windowGetValue(0xAE);
    menuCloseCustom(0xAE, 0, 1);
    return result;
}

s32 menuSubOpenSelect2(u8 mode, s32* items, s32 count, long x, long y, s32 arg5, s32 arg6, u8 arg7) {
    s32 result;
    menuSubCursorAnimeInit();
    menuOpenCustom(0xAE, windowGetActiveID(), &arg5, 0, 0, 6, mode, items, count, arg6, arg7, 1);
    menuSetPosition(0xAE, x, y);
    windowCheckCursor(0xAE, 1);
    result = windowGetValue(0xAE);
    menuCloseCustom(0xAE, 0, 1);
    return result;
}

s32 menuSubOpenSelect(u8 mode, s32* items, s32 count, long x, long y, s32 arg5) {
    s32 result;
    menuSubCursorAnimeInit();
    menuOpenCustom(0x59, windowGetActiveID(), &arg5, 0, 0, 3, mode, items, count);
    menuSetPosition(0x59, x, y);
    windowCheckCursor(0x59, 1);
    result = windowGetValue(0x59);
    menuCloseCustom(0x59, 0, 1);
    return result;
}

void menuSubCursorAnimeValGet(f32* out, s32* color) {
    out[0] = _cursorAnimeWork.x;
    out[1] = _cursorAnimeWork.y;
    *color = _cursorAnimeWork.color;
}

#pragma opt_propagation off
void menuSubCursorAnimeMain(void) {
    MenuSubCursorAnimeWork *w = &_cursorAnimeWork;
    if (w->x != 0.0f) {
        s32 t = w->time + timeGetLastFrameTime();
        w->time=t;
        f32 fromX = w->fromX;
        f32 positionRatio = (f32)w->time * (f32)w->time / (f32)w->duration / (f32)w->duration;
        w->x = (f32)(s16)(positionRatio * (w->toX - fromX) + fromX);
        f32 ratio = (f32)(s16)t / (f32)w->duration;
        w->cur[0] = (u8)(ratio * (f32)(w->to[0] - w->from[0]) + (f32)w->from[0]);
        w->cur[1] = (u8)(ratio * (f32)(w->to[1] - w->from[1]) + (f32)w->from[1]);
        w->cur[2] = (u8)(ratio * (f32)(w->to[2] - w->from[2]) + (f32)w->from[2]);
        w->cur[3] = (u8)(ratio * (f32)(w->to[3] - w->from[3]) + (f32)w->from[3]);
        if (w->x > 0.0f) {
            w->x = 0.0f;
            w->cur[3] = 0xFF;
            w->cur[2] = 0xFF;
            w->cur[1] = 0xFF;
            w->cur[0] = 0xFF;
        }
        w->color = (w->cur[0] << 24) | (w->cur[1] << 16) | (w->cur[2] << 8) | w->cur[3];
    }
    f32 delta=timeGetLastFrameSec();
    _cursorAnimeWork.sec = _cursorAnimeWork.sec + delta;
}

#pragma opt_propagation reset
void menuSubCursorAnimeStart(void) {
    _cursorAnimeWork.x = -8.0f;
    _cursorAnimeWork.y = 0.0f;
    _cursorAnimeWork.toX = 0.0f;
    _cursorAnimeWork.toY = 0.0f;
    _cursorAnimeWork.fromX = -8.0f;
    _cursorAnimeWork.fromY = 0.0f;
    _cursorAnimeWork.color = -0x100;
    _cursorAnimeWork.to[0] = 0xFF;
    _cursorAnimeWork.to[1] = 0xFF;
    _cursorAnimeWork.to[2] = 0xFF;
    _cursorAnimeWork.to[3] = 0xFF;
    _cursorAnimeWork.from[0] = 0xFF;
    _cursorAnimeWork.from[1] = 0xFF;
    _cursorAnimeWork.from[2] = 0xFF;
    _cursorAnimeWork.from[3] = 0;
    _cursorAnimeWork.cur[0] = 0xFF;
    _cursorAnimeWork.cur[1] = 0xFF;
    _cursorAnimeWork.cur[2] = 0xFF;
    _cursorAnimeWork.cur[3] = 0;
    _cursorAnimeWork.sec = 0.0f;
    _cursorAnimeWork.time = 0;
    _cursorAnimeWork.duration = 5;
}

void menuSubCursorAnimeInit(void) {
    memset(&_cursorAnimeWork, 0, 0x30);
    _cursorAnimeWork.color = -1;
    _cursorAnimeWork.x = 0.0f;
    _cursorAnimeWork.y = 0.0f;
}

s32 menuSubGetPokemonSexForFightDisp(s32 pokemon) {
    s32 name;
    u16 id;
    if (!pokemonCheckValid(pokemon)) {
        return 0xFF;
    }
    id = pokemonBiosGetPokemonDataId(pokemon);
    if (id == 0x1D || id == 0x20) {
        void* data = pokemonDataBiosGetPtr(pokemonGetStatus(pokemon, 0, 0x6E, 0));
        if (data != 0) {
            name = GSmsgGetGSchar(pokemonDataBiosGetName(data));
            if (GScharCmp(pokemonGetStatus(pokemon, 0, 0x77, 0), name) == 0) {
                return 2;
            }
        }
    }
    return pokemonGetSex(pokemon);
}

s32 menuSubGetPokemonSexForDisp(s32 pokemon) {
    u16 id;
    if (!pokemonCheckValid(pokemon)) {
        return 0xFF;
    }
    id = pokemonBiosGetPokemonDataId(pokemon);
    if (id == 0x1D || id == 0x20) {
        return 2;
    }
    return pokemonGetSex(pokemon);
}

void menuSubOpenColosseumEnter(void) {
    s32 items[3];
    items[0] = *(s32*)((u8*)menuItemBiosGetPtr(0x13, 0x34) + 0x10);
    items[1] = *(s32*)((u8*)menuItemBiosGetPtr(0x13, 0x35) + 0x10);
    items[2] = *(s32*)((u8*)menuItemBiosGetPtr(0x13, 0x36) + 0x10);
    menuSubOpenSelect2(0, items, 3, 0x32, 0x32, 0, 3, 1);
}

s8 menuSubOpenYesNo(u8 type, s16 x, s16 y, s32 initial) {
    s16 menuID;
    s8 result;
    s32 id;

    if (initial != 0) {
        initial = 1;
    }
    switch (type) {
    case 0:
        id = 0x35;
        break;
    case 1:
        id = 0x35;
        break;
    default:
    case 0x7F:
        id = 0x55;
        break;
    }
    menuOpenCustom(menuID = id, windowGetActiveID(), &initial, 0, 0, 0);
    if (x >= 0 && y >= 0) {
        menuSetPosition(menuID, x, y);
    }
    windowCheckCursor(menuID, 1);
    result = windowGetValue(menuID);
    menuCloseCustom(menuID, 0, 1);
    return result;
}

void menuSubOpenYesNoField(void) {
    menuSubOpenYesNo(1, -1, -1, 0);
}

void menuSubCloseNumberInputWait(void) {
    menuCloseSync(2, 1);
}

void menuSubCloseNumberInput(void) {
    menuClose(2);
}

}

static u8 menuSubOpenNumberInputSub(unsigned long type, unsigned long* out, unsigned char mode, short x, short y, bool close, unsigned short* (*fn)(unsigned long)) {
    u8 result = 0;
    tagWINDOW_WORK* win;
    menuOpenCustom(2, windowGetActiveID(), 0, 0, 0, 3, type, mode, fn);
    menuSetPosition(2, x, y);
    windowCheckCursor(2, 1);
    windowGetValue(2);
    win = windowSearchID(2);
    if (win != 0) {
        if (out != 0) {
            *out = win->value;
        }
        if (win->cancelled == 0) {
            result = 1;
        }
        if (close) {
            menuSubCloseNumberInput();
        }
    }
    return result;
}

extern "C" {

u8 menuSubOpenNumberInput(unsigned long type, unsigned long* out, unsigned char mode, short x, short y, bool close) {
    return menuSubOpenNumberInputSub(type, out, mode, x, y, close, 0);
}

u8 menuSubOpenNumberInputID(unsigned long type, unsigned long* out, unsigned short* (*fn)(unsigned long)) {
    return menuSubOpenNumberInputSub(type, out, 1, 0x32, 0x3C, true, fn);
}

u8 menuSubOpenNumberInputDigit(unsigned long type, unsigned long* out) {
    return menuSubOpenNumberInputSub(type, out, 1, 0x32, 0x3C, true, 0);
}

void menuSubDrawTriangle(GSgfxLayerID layer, long x0, long y0, long x1, long y1, long x2, long y2) {
    GSgfxLayer* l = GSgfxLayerFindByID(layer);
    if (l != 0) {
        l->primitive = 0x90;
        l->setRenderStateAndSelect(GSgfxVFBuildTemp(0, 3, 0, 0, 1, 5, 0, 0, 0));
        l->beginSurface(3);
        GXPosition2s16(x0, y0);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXPosition2s16(x1, y1);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXPosition2s16(x2, y2);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        l->endSurface();
    }
}

void menuSubDrawTile(GSgfxLayerID layer, long x, long y, long w, long h, GXColor color) {
    GSgfxLayer* l = GSgfxLayerFindByID(layer);
    if (l != 0) {
        l->primitive = 0x98;
        l->setRenderStateAndSelect(GSgfxVFBuildTemp(0, 3, 0, 0, 1, 5, 0, 0, 0));
        w += x;
        h += y;
        l->beginSurface(4);
        GXPosition2s16(x, y);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXPosition2s16(w, y);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXPosition2s16(x, h);
        GXColor4u8(color.r, color.g, color.b, color.a);
        GXPosition2s16(w, h);
        GXColor4u8(color.r, color.g, color.b, color.a);
        l->endSurface();
    }
}

void menuSubDrawSimpleWindow(GSgfxLayerID layer, long x, long y, long w, long h) {
    GSgfxLayer* l = GSgfxLayerFindByID(layer);
    if (l != 0) {
        long y0;
        long x0;
        long y2;
        long x2;
        l->primitive = 0x98;
        l->setRenderStateAndSelect(GSgfxVFBuildTemp(0, 3, 0, 0, 1, 5, 0, 0, 0));
        l->beginSurface(4);
        x0 = x - 10;
        y0 = y - 10;
        GXPosition2s16(x0, y0);
        GXParam1s32(0xC0);
        w = w + 10u;
        w = x + w;
        h = h + 10u;
        h = y + h;
        GXPosition2s16(w, y0);
        GXParam1s32(0xC0);
        GXPosition2s16(x0, h);
        GXParam1s32(0xC0);
        GXPosition2s16(w, h);
        GXParam1s32(0xC0);
        l->endSurface();
        l->setLineWidth(6, 0);
        l->primitive = 0xB0;
        l->beginSurface(5);
        x2 = x - 10;
        y2 = y - 10;
        GXPosition2s16(x2, y2);
        GXParam1s32(-1);
        GXPosition2s16(w, y2);
        GXParam1s32(-1);
        GXPosition2s16(w, h);
        GXParam1s32(-1);
        GXPosition2s16(x2, h);
        GXParam1s32(-1);
        GXPosition2s16(x2, y2);
        GXParam1s32(-1);
        l->endSurface();
    }
}

}
