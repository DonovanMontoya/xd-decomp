#include <dolphin/gx/GXVert.h>
#define POKEMON_HPP_NO_PROTOTYPES
#include <game/pxdvs/app/pokemon/pokemon.hpp>
#include <game/menuReliveMeter.h>
#include <game/pxdvs/GSAPI/GSprim/GSprim.hpp>
extern "C" double sin(double);
class GSgfxLayer;
static f32 meterCount;
static f32 max_alpha=255.0f;
extern "C" {f32 timeGetLastFrameSec();}
static void _menuDrawReliveMeterSubDpValue(long,long,long,long,long,long,u8,GSgfxLayer*);
static void _menuDrawReliveMeterSub(DarkPokemon *, long, long, long, long, u8, GSgfxLayer *);
extern "C" void menuDrawReliveMeter3(Pokemon *pokemon,s32 x,s32 y,s32 width,s32 height,u8 alpha,s32 layerID){GSgfxLayer *layer=GSgfxLayerFindByID(layerID);if(layer)_menuDrawReliveMeterSub(pokemon->getDarkPokemon(),x,y,width,height,alpha,layer);}
extern "C" void menuDrawReliveMeterByDarkPokemon(DarkPokemon *p,s32 x,s32 y,s32 width,s32 height,u8 alpha,s32 layerID){GSgfxLayer *layer=GSgfxLayerFindByID(layerID);if(layer)_menuDrawReliveMeterSub(p,x,y,width,height,alpha,layer);}
extern "C" void menuDrawReliveMeter(Pokemon *pokemon,s32 width,s32 height,s32 layerID){if(pokemon->isDarkPokemon()){GSgfxLayer *layer=GSgfxLayerFindByID(layerID);if(layer)_menuDrawReliveMeterSub(pokemon->getDarkPokemon(),0,0,width,height,255,layer);}}
extern "C" void menuDrawReliveUpdate(){meterCount+=timeGetLastFrameSec();}

static void _menuDrawReliveMeterSub(DarkPokemon *pokemon, long x, long y, long width, long height,
                                   u8 alpha, GSgfxLayer *layer) {
    s32 maximum = pokemon->getInitDarkPointDirect();
    s32 current = pokemon->getDarkPointDirect();
    _menuDrawReliveMeterSubDpValue(maximum, current, x, y, width, height, alpha, layer);
}

static inline void meterVertex(long x, long y, const GXColor& color) {
    GXWGFifo.s16 = x;
    GXWGFifo.s16 = y;
    GXWGFifo.u8 = color.r;
    GXWGFifo.u8 = color.g;
    GXWGFifo.u8 = color.b;
    GXWGFifo.u8 = color.a;
}

static inline void meterRect(long left, long top, long width, long height, GXColor color,
                             GSgfxLayer *layer)
{
    layer->primitive = GX_QUADS;
    layer->setLineWidth(6, 0);
    layer->setRenderStateAndSelect(GSgfxVFGetPredef(3));
    layer->beginSurface(4);
    meterVertex(left, top, color);
    meterVertex(left + width, top, color);
    meterVertex(left + width, top + height, color);
    meterVertex(left, top + height, color);
    layer->endSurface();
}

static inline void meterLine(long left, long top, long deltaX, long deltaY, GXColor color,
                             GSgfxLayer *layer)
{
    layer->primitive = GX_LINES;
    layer->setLineWidth(6, 0);
    layer->setRenderStateAndSelect(GSgfxVFGetPredef(3));
    layer->beginSurface(2);
    meterVertex(left, top, color);
    meterVertex(left + deltaX, top + deltaY, color);
    layer->endSurface();
}

static void _menuDrawReliveMeterSubDpValue(long initPoint, long darkPoint, long x, long y, long width, long height,
                                   u8 alpha, GSgfxLayer *layer)
{
    if (initPoint == 0) {
        return;
    }
    long widthPercent = width * 100 / 210;
    long segmentWidth = widthPercent * 40 / 100;
    long segmentHeight = (height * 100 / 16) * 14 / 100;
    long gap = 2;
    if (widthPercent < 50) {
        gap /= 2;
    }
    long segmentIndex;
    GXColor color;
    color.r = color.g = color.b = 0;
    color.a = alpha;
    meterRect(x, y, segmentWidth * 5 + gap * 4 + 2, segmentHeight + 2, color, layer);
    color.r = color.g = color.b = 117;
    color.a = alpha;
    for (segmentIndex = 0; segmentIndex < 5; segmentIndex++) {
        long backgroundOffset = segmentIndex * (segmentWidth + gap) + 1;
        meterRect(backgroundOffset + x, y + 1, segmentWidth, segmentHeight, color, layer);
    }
    if (darkPoint != 0) {
        long percent = darkPoint * 100 / initPoint;
        long count = percent / 20 + 1;
        if (count > 5) {
            count = 5;
        }
        color.r = 134;
        color.g = 0;
        color.b = 225;
        color.a = alpha;
        for (segmentIndex = 0; segmentIndex < count; segmentIndex++) {
            long bottom = segmentHeight + y;
            long segmentOffset = segmentIndex * (segmentWidth + gap) + 1;
            color.r = 134;
            color.g = 0;
            color.b = 225;
            color.a = alpha;
            if (count == segmentIndex + 1) {
                percent -= segmentIndex * 20;
                meterRect(segmentOffset + x, y + 1, segmentWidth * percent / 20,
                          segmentHeight, color, layer);
                color.r = 174;
                color.g = 54;
                color.b = 225;
                color.a = alpha;
                meterLine(segmentOffset + x, y + 2, segmentWidth * percent / 20, 0, color, layer);
                color.r = 108;
                color.g = 0;
                color.b = 181;
                color.a = alpha;
                meterLine(segmentOffset + x, bottom + 1, segmentWidth * percent / 20, 0, color, layer);
            } else {
                meterRect(segmentOffset + x, y + 1, segmentWidth,
                          segmentHeight, color, layer);
                color.r = 174;
                color.g = 54;
                color.b = 225;
                color.a = alpha;
                meterLine(segmentOffset + x, y + 2, segmentWidth, 0, color, layer);
                color.r = 108;
                color.g = 0;
                color.b = 181;
                color.a = alpha;
                meterLine(segmentOffset + x, bottom + 1, segmentWidth, 0, color, layer);
            }
        }
    } else {
        color.r = color.g = color.b = 255;
        f32 pulse = 6.2831855f * meterCount;
        pulse = 1.0f + (f32)sin(pulse);
        pulse = 150.0f * pulse;
        if (pulse >= max_alpha) {
            pulse = max_alpha;
        }
        u16 pulseAlpha = pulse;
        pulseAlpha = pulseAlpha * alpha / 255;
        for (segmentIndex = 0; segmentIndex < 5; segmentIndex++) {
            long bottom = segmentHeight + y;
            long segmentOffset = segmentIndex * (segmentWidth + gap) + 1;
            color.a = pulseAlpha;
            meterRect(segmentOffset + x, y + 1, segmentWidth, segmentHeight, color, layer);
            color.a = pulseAlpha * 75 / 100;
            meterLine(segmentOffset + x, y + 1, segmentWidth, 0, color, layer);
            meterLine(x + (segmentOffset + 1), y + 1, 0, segmentHeight, color, layer);
            meterLine(x + (segmentOffset + segmentWidth), y + 1, 0, segmentHeight, color, layer);
            meterLine(segmentOffset + x, bottom + 1, segmentWidth, 0, color, layer);
        }
    }
}
