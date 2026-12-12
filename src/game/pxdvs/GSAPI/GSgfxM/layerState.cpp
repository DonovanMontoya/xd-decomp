#include "layer_private.h"
#include <game/pxdvs/GSAPI/GSgfxM/vfPrivate.hpp>
#include <dolphin/os/OSFastCast.h>
#include <game/pxdvs/GSAPI/GSgfxM/layerStatePrivate.hpp>
struct LayerPassView;
extern "C" {
u8 GSgfxRenderModuleIsRendering__Fv();
u8 GSgfxVFGetColorCount(void*); u8 GSgfxVFGetTextureCount(void*); u8 GSgfxVFHasElement(void*,s32);
void SetupRenderState__10GSgfxLayerFv(LayerPassView*); void SetupGPUState__10GSgfxLayerFv(void*);
void GSgfxLayerUpdateActiveFifoStats__Fv();
void setRenderState__10GSgfxLayerFP7GSgfxVF(void*,void*);
void setRenderState__10GSgfxLayerFbUcb(void*,u8,u8,u8);
void renderState_NL_NVC_NT__10GSgfxLayerFv(void*);
void renderState_NL_NVC_T__10GSgfxLayerFUc(void*,u8);
void renderState_NL_VC_T__10GSgfxLayerFUc(void*,u8);
void tgenFunc__10GSgfxLayerFUc13GSgfxTgenFunc12GSgfxTgenSrcP5GSmtxbP5GSmtx(void*,u8,s32,s32,void*,bool,void*);
void tunitFunc__10GSgfxLayerFUc14GSgfxTunitFunc(void*,u8,u32);
void cunitChannelGen__10GSgfxLayerFUc15GSgfxCunitAlpha13GSgfxCunitSrc13GSgfxCunitSrcUlPP10GSgfxLight14GSgfxLightType16GSgfxDiffuseFunc(void*,u8,s32,s32,s32,u32,void**,s32,s32);
void FlushState__10GSgfxLayerFv(void *arg0) {
    SetupFifo__10GSgfxLayerFv(arg0);
    SetupRenderState__10GSgfxLayerFv(static_cast<LayerPassView*>(arg0));
    GSgfxLayerUpdateActiveFifoStats__Fv();
}

void InvalidateState__10GSgfxLayerFv(void *arg0) {
    if (GSgfxRenderModuleIsRendering__Fv() == 1) {
        GXFlush();
    }
    memset(static_cast<u8*>(arg0) + 0x16A8, 0, 0xB8);
    memset(static_cast<u8*>(arg0) + 0x1760, 0, 0xB8);
    layerField<u32>(arg0, 0x4) = (s32) (layerField<u32>(arg0, 0x4) | 0x80000000);
}

void setRenderStateAndSelect__10GSgfxLayerFP7GSgfxVF(void *arg0, void* arg1) {
    setRenderState__10GSgfxLayerFP7GSgfxVF(arg0, arg1);
    layerField<void*>(arg0, 0x199C) = arg1;
}

struct LayerRenderStageView {
    u8 reserved[0x1420];
    struct Stage { u32 mode; u32 reserved[8]; } stages[8];
    u8 reserved1540[0x44];
    struct TextureUnit { u32 first, second; } textureUnits[8];
};
ABI_OFF(LayerRenderStageView, stages, 0x1420);
ABI_OFF(LayerRenderStageView, textureUnits, 0x1584);
static inline void layerRenderMark(void* layer, u32 groups, u32 offset, u32 bit) {
    layerField<u32>(layer, offset) |= bit;
    layerField<u32>(layer, 0x16a8) |= groups;
    layerField<u32>(layer, offset + 0xb8) |= bit;
    layerField<u32>(layer, 0x1760) |= groups;
}
static inline void layerRenderMarkCommon(void* layer, u8 vc, u8 tex, u8 mode) {
    (void)mode;
    layerField<u8>(layer, 0xc70) = tex;
    layerRenderMark(layer, 1, 0x16ac, 1);
    layerField<u8>(layer, 0xeac) = vc;
    layerRenderMark(layer, 8, 0x16cc, 1);
    layerField<u8>(layer, 0x14b0) = 0;
    layerRenderMark(layer, 0x80, 0x16ec, 1);
}
static inline void layerRenderMarkStage(void* layer, u32 i, u32 a, u32 b, u32 c) {
    u32 bit = 1 << i;
    ((LayerRenderStageView*)layer)->stages[i].mode = 0;
    layerField<u32>(layer, 0x16e8) |= bit;
    layerField<u32>(layer, 0x16a8) |= 8;
    layerField<u32>(layer, 0x17a0) |= bit;
    layerField<u32>(layer, 0x1760) |= 8;
    u32* t = (u32*)((u8*)layer + i * 12);
    t[0xeb0 / 4] = a;
    t[0xeb4 / 4] = b;
    t[0xeb8 / 4] = c;
}

void setRenderState__10GSgfxLayerFP7GSgfxVF(void *arg0, void *arg1) {
    u8 temp_r30;
    u8 temp_r31;
    u8 var_r29;

    temp_r31 = GSgfxVFGetColorCount(arg1);
    temp_r30 = GSgfxVFGetTextureCount(arg1);
    var_r29 = 0;
    if ((GSgfxVFHasElement(arg1, 0xA) != 0) || (GSgfxVFHasElement(arg1, 0x19) != 0)) {
        var_r29 = 1;
    }
    if (temp_r31 == 0) {
        setRenderState__10GSgfxLayerFbUcb(arg0, 0U, temp_r30, var_r29);
        return;
    }
    setRenderState__10GSgfxLayerFbUcb(arg0, 1U, temp_r30, var_r29);
}

void setRenderState__10GSgfxLayerFbUcb(void *arg0, u8 arg1, u8 arg2, u8 arg3) {
    s32 sp8;

    if (arg3 == 0) {
        if (arg1 == 0) {
            if (arg2 == 0) {
                renderState_NL_NVC_NT__10GSgfxLayerFv(arg0);
                return;
            }
            renderState_NL_NVC_T__10GSgfxLayerFUc(arg0,arg2);
            return;
        }
        if (arg2 == 0) {
            layerField<u8>(arg0, 0xDB8) = 1;
            layerField<u32>(arg0, 0x16BC) = (s32) (layerField<u32>(arg0, 0x16BC) | 1);
            layerField<u32>(arg0, 0x16A8) = (s32) (layerField<u32>(arg0, 0x16A8) | 4);
            layerField<u32>(arg0, 0x1774) = (s32) (layerField<u32>(arg0, 0x1774) | 1);
            layerField<u32>(arg0, 0x1760) = (s32) (layerField<u32>(arg0, 0x1760) | 4);
            layerField<u8>(arg0, 0xC70) = 0;
            layerField<u32>(arg0, 0x16AC) = (s32) (layerField<u32>(arg0, 0x16AC) | 1);
            layerField<u32>(arg0, 0x16A8) = (s32) (layerField<u32>(arg0, 0x16A8) | 1);
            layerField<u32>(arg0, 0x1764) = (s32) (layerField<u32>(arg0, 0x1764) | 1);
            layerField<u32>(arg0, 0x1760) = (s32) (layerField<u32>(arg0, 0x1760) | 1);
            layerField<u8>(arg0, 0xEAC) = 1;
            layerField<u32>(arg0, 0x16CC) = (s32) (layerField<u32>(arg0, 0x16CC) | 1);
            layerField<u32>(arg0, 0x16A8) = (s32) (layerField<u32>(arg0, 0x16A8) | 8);
            layerField<u32>(arg0, 0x1784) = (s32) (layerField<u32>(arg0, 0x1784) | 1);
            layerField<u32>(arg0, 0x1760) = (s32) (layerField<u32>(arg0, 0x1760) | 8);
            layerField<u8>(arg0, 0x14B0) = 0;
            layerField<u32>(arg0, 0x16EC) = (s32) (layerField<u32>(arg0, 0x16EC) | 1);
            layerField<u32>(arg0, 0x16A8) = (s32) (layerField<u32>(arg0, 0x16A8) | 0x80);
            layerField<u32>(arg0, 0x17A4) = (s32) (layerField<u32>(arg0, 0x17A4) | 1);
            layerField<u32>(arg0, 0x1760) = (s32) (layerField<u32>(arg0, 0x1760) | 0x80);
            sp8 = 0;
            cunitChannelGen__10GSgfxLayerFUc15GSgfxCunitAlpha13GSgfxCunitSrc13GSgfxCunitSrcUlPP10GSgfxLight14GSgfxLightType16GSgfxDiffuseFunc(arg0,0,2,0,1,0,0,2,0);
            layerField<u32>(arg0, 0xEB0) = 0xFF;
            layerField<u32>(arg0, 0xEB4) = 0xFF;
            layerField<u32>(arg0, 0xEB8) = 4;
            layerField<u32>(arg0, 0x16D0) = (s32) (layerField<u32>(arg0, 0x16D0) | 1);
            layerField<u32>(arg0, 0x16A8) = (s32) (layerField<u32>(arg0, 0x16A8) | 8);
            layerField<u32>(arg0, 0x1788) = (s32) (layerField<u32>(arg0, 0x1788) | 1);
            layerField<u32>(arg0, 0x1760) = (s32) (layerField<u32>(arg0, 0x1760) | 8);
            tunitFunc__10GSgfxLayerFUc14GSgfxTunitFunc(arg0, 0U, 4);
            layerField<u32>(arg0, 0x1584) = 0;
            layerField<u32>(arg0, 0x1588) = 0;
            layerField<u32>(arg0, 0x1704) = (s32) (layerField<u32>(arg0, 0x1704) | 1);
            layerField<u32>(arg0, 0x16A8) = (s32) (layerField<u32>(arg0, 0x16A8) | 0x20);
            layerField<u32>(arg0, 0x17BC) = (s32) (layerField<u32>(arg0, 0x17BC) | 1);
            layerField<u32>(arg0, 0x1760) = (s32) (layerField<u32>(arg0, 0x1760) | 0x20);
            return;
        }
        renderState_NL_VC_T__10GSgfxLayerFUc(arg0,arg2);
    }
}

void ResetVertexFormat__10GSgfxLayerFP7GSgfxVF(void *arg0, u32 arg1) {
    LayerPassVertexFormats *pass = reinterpret_cast<LayerPassVertexFormats *>(static_cast<u8 *>(arg0) + 0x16A8);
    if (arg1 == layerField<u32>(arg0, 0x199C)) {
        layerField<u32>(arg0, 0x199C) = 0;
    }
    for (s32 i = 0; i < 2; i++, pass++) {
        if (pass->format == arg1) {
            pass->format = 0;
        }
        for (s32 j = 0; j < 8; j++) {
            if (pass->formats[j] == arg1) {
                pass->formats[j] = 0;
            }
        }
    }
}

}

extern "C" {
void* _layerStateLastHWState;
s32 _foo;
void GSgfx_GCInvalidateState();
void PPCSync();
void Load__10GSgfxLightFUc(void*,u8);
void GSgfx_GCWriteLoadTlut(void*,s32); void GSgfx_GCWriteLoadTexObj(void*,s32);
void GSgfx_GCWriteVtxDesc(void*);
void GSgfx_GCWriteArray(s32,void*,u8);
struct LayerHWView { u8 pad[0x30]; u8 hw[0xc40]; };

}
ABI_SIZE(VFArray, 0x10);
struct LayerMatrixIndex { u8 reserved:2, index:6; };
ABI_SIZE(LayerMatrixIndex,1);
struct LayerRenderLights { u8 textureCount; u8 reserved01[0x123]; u8 count; void* lights[8]; };
struct LayerRenderPass {
    u32 flags;
    u8 reserved04[0x10];
    u32 lightFlags;
    u8 reserved18[0x50];
    GSgfxVF* formats[8];
    GSgfxVF* descriptor;
    GSgfxMatrixStack::Entry* matrix;
    u8 fixedMatrix;
    u32 textureState;
    u8* textures[8];
};
ABI_OFF(LayerRenderLights,lights,0x128);
ABI_OFF(LayerRenderPass, textures, 0x98);
ABI_SIZE(LayerRenderPass, 0xb8);
struct LayerPassView {
    LayerNode* next;
    u32 flags;
    u8 reserved08[0x28];
    u8 savedHardware[0xc40];
    LayerRenderLights render;
    u8 reservedAfterLights[0x16a8 - 0xc70 - sizeof(LayerRenderLights)];
    LayerRenderPass passes[2];
    u8 reserved1818[0x1994 - 0x1818];
    s32 currentPass;
    u32 primitive;
    GSgfxVF* vertexFormat;
    GSgfxMatrixStack* matrixStack;
};
ABI_OFF(LayerPassView, passes, 0x16a8);
ABI_OFF(LayerPassView, matrixStack, 0x19a0);
static inline void loadLayerMatrix(LayerPassView* layer) {
    GSgfxMatrixStack::Entry* entry=layer->matrixStack->current;
    LayerRenderPass& pass = layer->passes[layer->currentPass];
    if ((entry->flags&1) || entry!=pass.matrix) {
        GXLoadPosMtxImm(entry->matrix,0x1b);
        GSgfxMatrixStack* stack=layer->matrixStack;
        entry=stack->current;
        if (entry->flags&1) {
            PSMTXInvXpose(entry->matrix,entry->inverse);
            stack->current->flags&=~1;
        }
        GXLoadNrmMtxImm(stack->current->inverse,0x1b);
        pass.matrix=layer->matrixStack->current;
    }
    if (pass.fixedMatrix==0) {
        layerField<LayerMatrixIndex>(gsgfxState,0x1f3).index=0x1b;
        gsgfxState->dirty|=0x40; pass.fixedMatrix=1;
    }
}
union LayerBPCommand { u32 value; struct { u32 address:8, payload:24; } fields; };
ABI_SIZE(LayerBPCommand,4);
static inline void loadPassLights(LayerPassView* layer) {
    LayerRenderLights& state = layer->render;
    LayerRenderPass& pass = layer->passes[layer->currentPass];
    if ((pass.flags&4) && (pass.lightFlags&0x10)) {
        const u8 count = state.count;
        for (u8 i=0;i<count;i++) Load__10GSgfxLightFUc(state.lights[i],i);
        pass.lightFlags&=~0x10;
    }
}

static inline void loadPassTextures(LayerPassView* layer) {
    LayerRenderPass& pass = layer->passes[layer->currentPass];
    if (pass.textureState && layer->render.textureCount) {
        u8* tex;
        for (int i=0;i<8;i++) if (pass.textureState&(1U << i)) {
            tex=pass.textures[i];
            if (!layerField<u16>(tex,0) || !layerField<u16>(tex,2)) ++_foo;
            if (layerField<void*>(tex,0x48)) {
                GXInitTexObjTlut(reinterpret_cast<GXTexObj*>(tex+0x54),i);
                GSgfx_GCWriteLoadTlut(tex+0x74,i);
            }
            GSgfx_GCWriteLoadTexObj(tex+0x54,i); layerField<u8>(tex,7)=0;
        }
        pass.textureState=0;
    }
}

#define LAYER_STATE_FIELD(type, base, offset) (*reinterpret_cast<type*>(reinterpret_cast<u8*>(base) + (offset)))
struct LayerBlendCache { u8 reserved[0xBB4]; s32 mode; s32 source; s32 destination; s32 operation; };
struct LayerSwapTableCache { u8 reserved[0xB24]; s32 red; s32 green; s32 blue; s32 alpha; };
struct LayerIndScaleCache { u8 reserved[0xB94]; s32 s; s32 t; };
struct LayerIndOrderCache { u8 reserved[0xB74]; s32 coordinate; s32 map; };
struct LayerTevAlphaInputCache { u8 reserved[0x690]; s32 a; s32 b; s32 c; s32 d; };
struct LayerTevColorInputCache { u8 reserved[0x590]; s32 a; s32 b; s32 c; s32 d; };
struct LayerTevAlphaOperationCache { u8 reserved[0x8D0]; s32 operation; s32 bias; s32 scale; u8 clamp; u8 padding[3]; s32 output; };
struct LayerTevColorOperationCache { u8 reserved[0x790]; s32 operation; s32 bias; s32 scale; u8 clamp; u8 padding[3]; s32 output; };
struct LayerTevOrderCache { u8 reserved[0x4CC]; s32 coordinate; s32 map; s32 color; };
struct LayerScissorCache { u8 reserved[0x444]; u16 x; u16 y; u16 width; u16 height; s32 offsetX; s32 offsetY; };
struct LayerAlphaCompareCache { u8 reserved[0xbc8]; s32 compare0,operation,compare1; u8 reference0,reference1; };
ABI_OFF(LayerAlphaCompareCache,reference0,0xbd4);
// Cached hardware setters recovered from layerState's weak assembly bodies.
extern "C" {
void GSgfx_GCWriteTexCoordGen(u32 coord, s32 type, u32 source, s32 matrix, u8 normalize, s32 postMatrix);
void GSgfx_GCWriteFog(u32 type, f32 start, f32 end, f32 nearPlane, f32 farPlane);
void GSgfx_GCWriteTevIndBumpST(s32 stage, s32 indirectStage, s32 matrix);
void GSgfx_GCWriteTevIndTile(u32 stage, u8 indirectStage, u16 sizeS, u16 sizeT, u16 spaceS, u16 spaceT,
                             u32 format, s32 matrix, u32 bias, u32 alpha);
void* GSgfxVideoGetViewport();
void GSgfxVideoSetViewport__Fffffb(float,float,float,float,bool);
__declspec(weak) void GSgfx_GCSetFogRangeAdj(u8 arg0, u16 arg1, u8 *arg2);
__declspec(weak) void GSgfx_GCSetAlphaCompare(s32 arg0, u8 arg1, s32 arg2, s32 arg3, u8 arg4);
__declspec(weak) void GSgfx_GCSetBlendMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
__declspec(weak) void GSgfx_GCSetTevSwapModeTable(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
__declspec(weak) void GSgfx_GCSetTevKColor(s32 arg0, GXColor arg1);
__declspec(weak) void GSgfx_GCSetIndTexCoordScale(s32 arg0, s32 arg1, s32 arg2);
__declspec(weak) void GSgfx_GCSetIndTexOrder(s32 arg0, s32 arg1, s32 arg2);
__declspec(weak) void GSgfx_GCSetTevIndRepeat(s32 arg0);
__declspec(weak) void GSgfx_GCSetTevIndBumpXYZ(s32 arg0, s32 arg1, s32 arg2);
__declspec(weak) void GSgfx_GCSetTevIndWarp(s32 arg0, s32 arg1, u8 arg2, u8 arg3, s32 arg4);
__declspec(weak) void GSgfx_GCSetTevIndirect(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg_sp8, s32 arg_spC);
__declspec(weak) void GSgfx_GCSetTevDirect(s32 arg0);
__declspec(weak) void GSgfx_GCSetTevAlphaOp(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
__declspec(weak) void GSgfx_GCSetTevColorOp(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
__declspec(weak) void GSgfx_GCSetTevAlphaIn(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
__declspec(weak) void GSgfx_GCSetTevColorIn(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
__declspec(weak) void GSgfx_GCSetTevOrder(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
__declspec(weak) void GSgfx_GCSetMatColor(s32 arg0, GXColor arg1);
__declspec(weak) void GSgfx_GCSetAmbColor(s32 arg0, GXColor arg1);
__declspec(weak) void GSgfx_GCSetChanCtrl(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
__declspec(weak) void GSgfx_GCSetScissor(u16 arg0, u16 arg1, u16 arg2, u16 arg3, s32 arg4, s32 arg5);
__declspec(weak) void GSgfx_GCSetProjection(s32 arg0, u8 *arg1);

struct GCGenModeRegister { u32 address:8, reserved20:4, coplanar:1, indirectStages:3, cullMode:2, tevStages:4, reserved6:4, channels:2, texGens:4; };
struct GCDstAlphaRegister { u32 address:8, reserved:15, enable:1, alpha:8; };
struct GCLineSizeRegister { u32 address:8, reserved22:2, pointOffset:3, lineOffset:3, pointSize:8, lineWidth:8; };
struct GCTexCoordSizeFlags { u8 reserved:4, pointOffset:1, lineOffset:1, cylindricalWrap:1, bias:1; };
struct LayerTevColorComponents { u32 address:8, bank:1, high:11, reserved:1, low:11; };
struct LayerTevRegularColorRegisters { u8 reserved[0x2A4]; LayerTevColorComponents ra[4], bg[4]; };
ABI_SIZE(LayerTevColorComponents, 4);
ABI_OFF(LayerTevRegularColorRegisters, ra, 0x2A4);
ABI_OFF(LayerTevRegularColorRegisters, bg, 0x2B4);

inline void GSgfx_GCWriteCullMode(GXCullMode mode) {
    static u8 cm2hw[] = {0, 2, 1, 3};
    LAYER_STATE_FIELD(GCGenModeRegister, gsgfxState, 0x30).cullMode = cm2hw[mode];
    gsgfxState->dirty |= 1;
}

static inline void setLayerCullMode(GXCullMode cullMode) {
    if (LAYER_STATE_FIELD(GXCullMode, gsgfxState, 0x43C) != cullMode) {
        GSgfx_GCWriteCullMode(cullMode);
        LAYER_STATE_FIELD(GXCullMode, gsgfxState, 0x43C) = cullMode;
    }
}

struct LayerTextureOffsets { u8 line, point; };
struct LayerTextureOffsetCache { u8 reserved[0x40C]; LayerTextureOffsets coords[8]; };
ABI_OFF(LayerTextureOffsetCache, coords, 0x40C);

static inline void setLayerLineSize(u8 width, s32 offset) {
    if (LAYER_STATE_FIELD(u8, gsgfxState, 0x3FC) != width ||
        LAYER_STATE_FIELD(s32, gsgfxState, 0x400) != offset) {
        LAYER_STATE_FIELD(u8, gsgfxState, 0x1EF) = width;
        LAYER_STATE_FIELD(GCLineSizeRegister, gsgfxState, 0x1EC).lineOffset = offset;
        gsgfxState->dirty |= 0x400;
        LAYER_STATE_FIELD(u8, gsgfxState, 0x3FC) = width;
        LAYER_STATE_FIELD(s32, gsgfxState, 0x400) = offset;
    }
}

static inline void setLayerPointSize(u8 size, s32 offset) {
    if (LAYER_STATE_FIELD(u8, gsgfxState, 0x404) != size ||
        LAYER_STATE_FIELD(s32, gsgfxState, 0x408) != offset) {
        LAYER_STATE_FIELD(u8, gsgfxState, 0x1EE) = size;
        LAYER_STATE_FIELD(GCLineSizeRegister, gsgfxState, 0x1EC).pointOffset = offset;
        gsgfxState->dirty |= 0x400;
        LAYER_STATE_FIELD(u8, gsgfxState, 0x404) = size;
        LAYER_STATE_FIELD(s32, gsgfxState, 0x408) = offset;
    }
}

static inline void setLayerDepthMode(u32 enabled, s32 compare, u8 update) {
    if (LAYER_STATE_FIELD(u8, gsgfxState, 0xBE4) != enabled ||
        LAYER_STATE_FIELD(s32, gsgfxState, 0xBE8) != compare ||
        LAYER_STATE_FIELD(u8, gsgfxState, 0xBEC) != update) {
        LAYER_STATE_FIELD(LayerZMode, gsgfxState, 0x37).enabled = enabled;
        LAYER_STATE_FIELD(LayerZMode, gsgfxState, 0x37).compare = compare;
        LAYER_STATE_FIELD(LayerZMode, gsgfxState, 0x37).update = update;
        gsgfxState->dirty |= 2;
        LAYER_STATE_FIELD(u8, gsgfxState, 0xBE4) = enabled;
        LAYER_STATE_FIELD(s32, gsgfxState, 0xBE8) = compare;
        LAYER_STATE_FIELD(u8, gsgfxState, 0xBEC) = update;
    }
}

static inline void setLayerTexOffsets(u32 coord, u8 line, u8 point) {
    if (reinterpret_cast<LayerTextureOffsetCache*>(gsgfxState)->coords[coord].line != line ||
        reinterpret_cast<LayerTextureOffsetCache*>(gsgfxState)->coords[coord].point != point) {
        LAYER_STATE_FIELD(GCTexCoordSizeFlags, &gsgfxState->textureSizeS[coord], 1).lineOffset = line;
        LAYER_STATE_FIELD(GCTexCoordSizeFlags, &gsgfxState->textureSizeS[coord], 1).pointOffset = point;
        gsgfxState->dirtyGroups[2] |= 1U << coord;
        reinterpret_cast<LayerTextureOffsetCache*>(gsgfxState)->coords[coord].line = line;
        reinterpret_cast<LayerTextureOffsetCache*>(gsgfxState)->coords[coord].point = point;
    }
}

struct LayerKonstSelectorCache {
    u8 reserved[0xA24];
    s32 color[16];
    s32 alpha[16];
};
ABI_OFF(LayerKonstSelectorCache, color, 0xA24);
ABI_OFF(LayerKonstSelectorCache, alpha, 0xA64);

struct LayerKonstRegister { s32 index; };

static inline void setLayerKonstColorSelector(u32 stage, s32 selector) {
    if (reinterpret_cast<LayerKonstSelectorCache*>(gsgfxState)->color[stage] != selector) {
        LayerKonstRegister bp;
        bp.index = static_cast<s32>(stage) >> 1;
        if (stage & 1) {
            LAYER_TEV_KSEL_STATE->ksel[bp.index].fields.kcsel1 = selector;
        } else {
            LAYER_TEV_KSEL_STATE->ksel[bp.index].fields.kcsel0 = selector;
        }
        gsgfxState->dirtyGroups[5] |= 1U << bp.index;
        reinterpret_cast<LayerKonstSelectorCache*>(gsgfxState)->color[stage] = selector;
    }
}

static inline void setLayerKonstAlphaSelector(u32 stage, s32 selector) {
    if (reinterpret_cast<LayerKonstSelectorCache*>(gsgfxState)->alpha[stage] != selector) {
        LayerKonstRegister bp;
        bp.index = static_cast<s32>(stage) >> 1;
        if (stage & 1) {
            LAYER_TEV_KSEL_STATE->ksel[bp.index].fields.kasel1 = selector;
        } else {
            LAYER_TEV_KSEL_STATE->ksel[bp.index].fields.kasel0 = selector;
        }
        gsgfxState->dirtyGroups[5] |= 1U << bp.index;
        reinterpret_cast<LayerKonstSelectorCache*>(gsgfxState)->alpha[stage] = selector;
    }
}

static inline void setLayerTevSwapMode(u32 stage, s32 raster, s32 texture) {
    if (gsgfxState->stageSwaps[stage].raster != raster || gsgfxState->stageSwaps[stage].texture != texture) {
        LAYER_TEV_STATE->alpha[stage].fields.rasSwap = raster;
        LAYER_TEV_STATE->alpha[stage].fields.texSwap = texture;
        gsgfxState->dirtyGroups[7] |= 1U << stage;
        gsgfxState->stageSwaps[stage].raster = raster;
        gsgfxState->stageSwaps[stage].texture = texture;
    }
}

static inline void setLayerTexCoordGen(s32 coord, s32 type, s32 source, u32 matrix, u8 normalize, u32 postMatrix) {
    u32 index = coord;
    if (gsgfxState->textureGenerators[index].type != type ||
        static_cast<s32>(gsgfxState->textureGenerators[index].source) != source ||
        static_cast<u32>(gsgfxState->textureGenerators[index].matrix) != matrix ||
        gsgfxState->textureGenerators[index].normalize != normalize ||
        static_cast<u32>(gsgfxState->textureGenerators[index].postMatrix) != postMatrix) {
        GSgfx_GCWriteTexCoordGen((s32)coord, type, source, matrix, normalize, postMatrix);
    }
}

static inline void setLayerFog(s32 type, f32 start, f32 end, f32 nearPlane, f32 farPlane) {
    if (LAYER_STATE_FIELD(s32, gsgfxState, 0xBF4) != type ||
        LAYER_STATE_FIELD(f32, gsgfxState, 0xBF8) != start ||
        LAYER_STATE_FIELD(f32, gsgfxState, 0xBFC) != end ||
        LAYER_STATE_FIELD(f32, gsgfxState, 0xC00) != nearPlane ||
        LAYER_STATE_FIELD(f32, gsgfxState, 0xC04) != farPlane) {
        GSgfx_GCWriteFog(type, start, end, nearPlane, farPlane);
    }
}

static inline void setLayerTevColor(u32 id, const GXColor& input) {
    GXColor color = input;
    reinterpret_cast<LayerTevRegularColorRegisters*>(gsgfxState)->ra[id].low = color.r;
    reinterpret_cast<LayerTevRegularColorRegisters*>(gsgfxState)->ra[id].high = color.a;
    reinterpret_cast<LayerTevRegularColorRegisters*>(gsgfxState)->bg[id].low = color.b;
    reinterpret_cast<LayerTevRegularColorRegisters*>(gsgfxState)->bg[id].high = color.g;
    LAYER_STATE_FIELD(u32, gsgfxState, 0x24) |= 1 << id;
}

static inline void setLayerTevColorS10(u32 id, GXColorS10 color) {
    reinterpret_cast<LayerTevRegularColorRegisters*>(gsgfxState)->ra[id].low = color.r & 0x7FF;
    reinterpret_cast<LayerTevRegularColorRegisters*>(gsgfxState)->ra[id].high = color.a & 0x7FF;
    reinterpret_cast<LayerTevRegularColorRegisters*>(gsgfxState)->bg[id].low = color.b & 0x7FF;
    reinterpret_cast<LayerTevRegularColorRegisters*>(gsgfxState)->bg[id].high = color.g & 0x7FF;
    LAYER_STATE_FIELD(u32, gsgfxState, 0x24) |= 1 << id;
}
static inline void writeLayerFogColor(GXColor color) {
    LAYER_STATE_FIELD(u8, gsgfxState, 0x2F5) = color.r;
    LAYER_STATE_FIELD(u8, gsgfxState, 0x2F6) = color.g;
    LAYER_STATE_FIELD(u8, gsgfxState, 0x2F7) = color.b;
    LAYER_STATE_FIELD(u32, gsgfxState, 0) |= 0x20000;
    LAYER_STATE_FIELD(u32, gsgfxState, 0xC09) = *reinterpret_cast<u32*>(&color);
    LAYER_STATE_FIELD(u8, gsgfxState, 0xC08) = 0;
}

static inline void setLayerFogColor(GXColor color) {
    if (LAYER_STATE_FIELD(u32, gsgfxState, 0xC09) != *reinterpret_cast<u32*>(&color) ||
        LAYER_STATE_FIELD(u8, gsgfxState, 0xC08) == 1) {
        writeLayerFogColor(color);
    }
}

struct LayerFogRangeRegister { u32 address:8, reserved:13, enable:1, center:10; };
struct LayerFogRangeKRegister { u32 address:8, high:12, low:12; };
struct LayerFogRangeRegisters { u8 reserved[0x2f8]; LayerFogRangeRegister range; LayerFogRangeKRegister k[5]; };
struct LayerFogRangeTable { u32 v[5]; };
struct LayerFogRangeCache { u8 reserved[0xc0d]; u8 enable; u16 center; LayerFogRangeTable table; };
#define LAYER_FOG_RANGE (reinterpret_cast<LayerFogRangeRegisters*>(gsgfxState))
#define LAYER_FOG_RANGE_CACHE (reinterpret_cast<LayerFogRangeCache*>(gsgfxState))
inline void GSgfx_GCWriteFogRangeAdj(u8 enable, u16 center, GXFogAdjTable *table) {
    LAYER_FOG_RANGE->range.enable = enable;
    LAYER_FOG_RANGE->range.center = (u16)(center + 342);
    layerField<s32>(gsgfxState, 0x0) |= 0x40000;
    LAYER_FOG_RANGE_CACHE->enable = enable;
    LAYER_FOG_RANGE_CACHE->center = center;
    if (enable == 1) {
        LAYER_FOG_RANGE->k[0].low = table->r[0];
        LAYER_FOG_RANGE->k[0].high = table->r[1];
        LAYER_FOG_RANGE->k[1].low = table->r[2];
        LAYER_FOG_RANGE->k[1].high = table->r[3];
        LAYER_FOG_RANGE->k[2].low = table->r[4];
        LAYER_FOG_RANGE->k[2].high = table->r[5];
        LAYER_FOG_RANGE->k[3].low = table->r[6];
        LAYER_FOG_RANGE->k[3].high = table->r[7];
        LAYER_FOG_RANGE->k[4].low = table->r[8];
        LAYER_FOG_RANGE->k[4].high = table->r[9];
        layerField<s32>(gsgfxState, 0x0) |= 0x80000;
        LayerFogRangeTable *c = &LAYER_FOG_RANGE_CACHE->table;
        LayerFogRangeTable *t = reinterpret_cast<LayerFogRangeTable*>(table);
        c->v[0] = t->v[0]; c->v[1] = t->v[1]; c->v[2] = t->v[2]; c->v[3] = t->v[3]; c->v[4] = t->v[4];
    }
}

struct LayerColor4 { u8 r, g, b, a; };
struct LayerChanColorCache { u8 dirty; LayerColor4 color; };
#define LAYER_AMB_CACHE (reinterpret_cast<LayerChanColorCache*>(reinterpret_cast<u8*>(gsgfxState) + 0x4b8))
#define LAYER_MAT_CACHE (reinterpret_cast<LayerChanColorCache*>(reinterpret_cast<u8*>(gsgfxState) + 0x4c2))
#define LAYER_GC_FIELD(type, offset) (*reinterpret_cast<type*>(reinterpret_cast<u8*>(gsgfxState) + offset))
#define LAYER_KCOLOR_CACHE (reinterpret_cast<LayerChanColorCache*>(reinterpret_cast<u8*>(gsgfxState) + 0xa10))
struct LayerTevKColorRegisters { u8 reserved[0x2c4]; LayerTevColorComponents ra[4]; LayerTevColorComponents bg[4]; };
inline void GSgfx_GCWriteTevKColor(s32 id, LayerColor4 color) {
    reinterpret_cast<LayerTevKColorRegisters*>(gsgfxState)->ra[id].low = color.r;
    reinterpret_cast<LayerTevKColorRegisters*>(gsgfxState)->ra[id].high = color.a;
    reinterpret_cast<LayerTevKColorRegisters*>(gsgfxState)->bg[id].low = color.b;
    reinterpret_cast<LayerTevKColorRegisters*>(gsgfxState)->bg[id].high = color.g;
    layerField<s32>(gsgfxState, 0x28) |= 1 << id;
    LAYER_GC_FIELD(u32, (u32)id * 5 + 0xa11) = *(u32*)&color;
    LAYER_KCOLOR_CACHE[(u32)id].dirty = 0;
}

inline void GSgfx_GCWriteIndTexCoordScale(s32 stage, s32 scaleS, s32 scaleT) {
    s32 reg = stage >> 1;
    if (stage & 1) {
        LAYER_IND_STATE->scale[reg].fields.s1 = scaleS;
        LAYER_IND_STATE->scale[reg].fields.t1 = scaleT;
    } else {
        LAYER_IND_STATE->scale[reg].fields.s0 = scaleS;
        LAYER_IND_STATE->scale[reg].fields.t1 = scaleT;
    }
    layerField<s32>(gsgfxState, 0x8) |= 1 << reg;
    layerIndScaleCache()[(u32)stage].s = scaleS;
    layerIndScaleCache()[(u32)stage].t = scaleT;
}

struct LayerTevStatusView { u8 pad[0xB64]; u8 status[16]; };
inline u8 *layerTevIndirectMode() { return reinterpret_cast<LayerTevStatusView*>(gsgfxState)->status; }
#define TEVST(i) (layerTevIndirectMode()[i])

static inline void layerSetTevIndirect(s32 stage, s32 indStage, GXIndTexFormat format, GXIndTexBiasSel bias, GXIndTexMtxID matrix, GXIndTexWrap wrapS, GXIndTexWrap wrapT, u8 addPrevious, u8 useOriginalLod, s32 alpha) {
    LAYER_INDIRECT_STATE->indirect[stage].fields.stage = indStage;
    LAYER_INDIRECT_STATE->indirect[stage].fields.format = format;
    LAYER_INDIRECT_STATE->indirect[stage].fields.bias = bias;
    LAYER_INDIRECT_STATE->indirect[stage].fields.alpha = alpha;
    LAYER_INDIRECT_STATE->indirect[stage].fields.matrix = matrix;
    LAYER_INDIRECT_STATE->indirect[stage].fields.wrapS = wrapS;
    LAYER_INDIRECT_STATE->indirect[stage].fields.wrapT = wrapT;
    LAYER_INDIRECT_STATE->indirect[stage].fields.useOriginalLod = useOriginalLod;
    LAYER_INDIRECT_STATE->indirect[stage].fields.addPrevious = addPrevious;
    layerField<s32>(gsgfxState, 0x2C) |= 1 << stage;
    TEVST(stage) = 2;
}

struct LayerTevOrderRegister { u32 address:8, reserved1:2, channel1:3, enabled1:1, coordinate1:3, texture1:3, reserved0:2, channel0:3, enabled0:1, coordinate0:3, texture0:3; };
struct LayerTevOrderRegisters { u8 reserved[0x58]; LayerTevOrderRegister order[8]; };
struct LayerTevOrderArgs { s32 coordinate, map, color; };
#define LAYER_TEV_ORDER (reinterpret_cast<LayerTevOrderRegisters*>(gsgfxState))
struct LayerTevOrderArgCache { u8 reserved[0x4cc]; LayerTevOrderArgs stage[16]; };
#define LAYER_TEV_ORDER_CACHE (reinterpret_cast<LayerTevOrderArgCache*>(gsgfxState))
#define LAYER_TEV_ORDER_ARGS (reinterpret_cast<LayerTevOrderArgs*>(reinterpret_cast<u8*>(gsgfxState) + 0x4cc))
inline void GSgfx_GCWriteTevOrder(s32 stage, s32 coord, s32 map, s32 color) {
    static u8 c2r[16] = {0, 1, 0, 1, 0, 1, 7, 5, 6, 0, 0, 0, 0, 0, 0, 7};
    s32 reg = stage >> 1;
    if (stage & 1) {
        LAYER_TEV_ORDER->order[reg].texture1 = map & 7;
        LAYER_TEV_ORDER->order[reg].coordinate1 = coord & 7;
        LAYER_TEV_ORDER->order[reg].enabled1 = map != 255 && !(map & 0x100);
        LAYER_TEV_ORDER->order[reg].channel1 = c2r[color & 15];
    } else {
        LAYER_TEV_ORDER->order[reg].texture0 = map & 7;
        LAYER_TEV_ORDER->order[reg].coordinate0 = coord & 7;
        LAYER_TEV_ORDER->order[reg].enabled0 = map != 255 && !(map & 0x100);
        LAYER_TEV_ORDER->order[reg].channel0 = c2r[color & 15];
    }
    layerField<s32>(gsgfxState, 0x4) |= 1 << reg;
    if (coord != 255) layerField<s32>(gsgfxState, 0xC) |= 1 << coord;
    LAYER_TEV_ORDER_ARGS[(u32)stage].coordinate = coord;
    LAYER_TEV_ORDER_ARGS[(u32)stage].map = map;
    LAYER_TEV_ORDER_ARGS[(u32)stage].color = color;
}

inline void GSgfx_GCWriteMatColor(s32 chan, LayerColor4 color) {
    s32 idx = chan - 4;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u16 = 0;
    GXWGFifo.u16 = 0x100c + (chan & 1);
    GXWGFifo.u32 = (color.r << 24) | (color.g << 16) | (color.b << 8) | color.a;
    LAYER_GC_FIELD(u32, idx * 5 + 0x4c3) = *(u32*)&color;
    LAYER_MAT_CACHE[idx].dirty = 0;
}
inline void GSgfx_GCWriteAmbColor(s32 chan, LayerColor4 color) {
    s32 idx = chan - 4;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u16 = 0;
    GXWGFifo.u16 = 0x100a + (chan & 1);
    GXWGFifo.u32 = (color.r << 24) | (color.g << 16) | (color.b << 8) | color.a;
    LAYER_GC_FIELD(u32, idx * 5 + 0x4b9) = *(u32*)&color;
    LAYER_AMB_CACHE[idx].dirty = 0;
}

struct LayerChanCtrlArgs { u8 enable; u8 pad[3]; s32 ambient, material, lights, diffuse, attenuation; };
struct LayerChanCtrlCache { u8 reserved[0x458]; LayerChanCtrlArgs chan[4]; };
#define LAYER_CHAN_CTRL_CACHE (reinterpret_cast<LayerChanCtrlCache*>(gsgfxState))
#define LAYER_CHAN_CTRL_ARGS (reinterpret_cast<LayerChanCtrlArgs*>(reinterpret_cast<u8*>(gsgfxState) + 0x458))
inline void GSgfx_GCWriteChanCtrl(s32 chan, u8 enable, s32 ambient, s32 material, s32 lights, s32 diffuse, s32 attenuation) {
    s32 diffuseFunction = diffuse;
    if (attenuation == 0) diffuseFunction = 0;
    GXWGFifo.u8 = 0x10; GXWGFifo.u16 = 0; GXWGFifo.u16 = 0x100e + (chan & 3);
    u32 colorSourceBits = ((ambient << 6) | (((lights * 4) & 0x3c) | (material | ((enable * 2) & 0x1fe))));
    GXWGFifo.u32 = ((lights << 7) & 0x7800) | ((((u32)(-attenuation | attenuation) >> 21) & 0x400) |
        ((((u32)((2 - attenuation) | (attenuation - 2)) >> 22) & 0x200) |
        (colorSourceBits | (diffuseFunction << 7))));
    LAYER_CHAN_CTRL_ARGS[(u32)chan].enable = enable;
    LAYER_CHAN_CTRL_ARGS[(u32)chan].ambient = ambient;
    LAYER_CHAN_CTRL_ARGS[(u32)chan].material = material;
    LAYER_CHAN_CTRL_ARGS[(u32)chan].lights = lights;
    LAYER_CHAN_CTRL_ARGS[(u32)chan].diffuse = diffuse;
    LAYER_CHAN_CTRL_ARGS[(u32)chan].attenuation = attenuation;
}

struct LayerScissorRegister { u32 address:8, x:12, y:12; };
#define LAYER_SC(off) (*reinterpret_cast<LayerScissorRegister*>(reinterpret_cast<u8*>(gsgfxState) + (off)))
inline void GSgfx_GCWriteScissor(u32 left, u32 top, u32 wd, u32 ht) {
    LAYER_SC(0x4C).x = left;
    LAYER_SC(0x4C).y = top;
    LAYER_SC(0x50).x = LAYER_SC(0x4C).x + wd - 1;
    LAYER_SC(0x50).y = LAYER_SC(0x4C).y + ht - 1;
    layerField<s32>(gsgfxState, 0x0) |= 0x4000;
}

struct ProjArgs { u32 v[6]; };
struct ProjCache { s32 type; ProjArgs args; };
#define PROJ_CACHE (*reinterpret_cast<ProjCache*>(reinterpret_cast<u8*>(gsgfxState) + 0x41C))

// MWCC emits these methods in reverse definition order.
#pragma defer_codegen on
#pragma opt_dead_assignments off
#pragma opt_propagation off
void renderState_NL_NVC_NT__10GSgfxLayerFv(void *arg0) {
    LayerColor neutralColor = {0x80808080};
    LayerColor secondColor;
    LayerColor firstColor;
    s32 sp8;
    u32 lightCount = 0;
    s32 attenuation = 2;

    layerField<u8>(arg0, 0xDB8) = 1;
    layerField<u32>(arg0, 0x16BC) = (s32) (layerField<u32>(arg0, 0x16BC) | 1);
    firstColor = neutralColor;
    layerField<u32>(arg0, 0x16A8) = (s32) (layerField<u32>(arg0, 0x16A8) | 4);
    secondColor = neutralColor;
    layerField<u32>(arg0, 0x1774) = (s32) (layerField<u32>(arg0, 0x1774) | 1);
    layerField<u32>(arg0, 0x1760) = (s32) (layerField<u32>(arg0, 0x1760) | 4);
    layerField<u8>(arg0, 0xC70) = 0;
    layerField<u32>(arg0, 0x16AC) = (s32) (layerField<u32>(arg0, 0x16AC) | 1);
    layerField<u32>(arg0, 0x16A8) = (s32) (layerField<u32>(arg0, 0x16A8) | 1);
    layerField<u32>(arg0, 0x1764) = (s32) (layerField<u32>(arg0, 0x1764) | 1);
    layerField<u32>(arg0, 0x1760) = (s32) (layerField<u32>(arg0, 0x1760) | 1);
    layerField<u8>(arg0, 0xEAC) = 1;
    layerField<u32>(arg0, 0x16CC) = (s32) (layerField<u32>(arg0, 0x16CC) | 1);
    layerField<u32>(arg0, 0x16A8) = (s32) (layerField<u32>(arg0, 0x16A8) | 8);
    layerField<u32>(arg0, 0x1784) = (s32) (layerField<u32>(arg0, 0x1784) | 1);
    layerField<u32>(arg0, 0x1760) = (s32) (layerField<u32>(arg0, 0x1760) | 8);
    layerField<u8>(arg0, 0x14B0) = 0;
    layerField<u32>(arg0, 0x16EC) = (s32) (layerField<u32>(arg0, 0x16EC) | 1);
    layerField<u32>(arg0, 0x16A8) = (s32) (layerField<u32>(arg0, 0x16A8) | 0x80);
    layerField<u32>(arg0, 0x17A4) = (s32) (layerField<u32>(arg0, 0x17A4) | 1);
    layerField<u32>(arg0, 0x1760) = (s32) (layerField<u32>(arg0, 0x1760) | 0x80);
    layerField<LayerColor>(arg0, 0xE9C) = firstColor;
    layerField<LayerColor>(arg0, 0xEA4) = secondColor;
    layerField<u32>(arg0, 0x16C4) = (s32) (layerField<u32>(arg0, 0x16C4) | 1);
    layerField<u32>(arg0, 0x16C8) = (s32) (layerField<u32>(arg0, 0x16C8) | 1);
    layerField<u32>(arg0, 0x16A8) = (s32) (layerField<u32>(arg0, 0x16A8) | 4);
    layerField<u32>(arg0, 0x177C) = (s32) (layerField<u32>(arg0, 0x177C) | 1);
    layerField<u32>(arg0, 0x1780) = (s32) (layerField<u32>(arg0, 0x1780) | 1);
    layerField<u32>(arg0, 0x1760) = (s32) (layerField<u32>(arg0, 0x1760) | 4);
    sp8 = 0;
    cunitChannelGen__10GSgfxLayerFUc15GSgfxCunitAlpha13GSgfxCunitSrc13GSgfxCunitSrcUlPP10GSgfxLight14GSgfxLightType16GSgfxDiffuseFunc(arg0, 0, 2, 0, 0, lightCount, 0, attenuation, 0);
    layerField<u32>(arg0, 0xEB0) = 0xFF;
    layerField<u32>(arg0, 0xEB4) = 0xFF;
    layerField<u32>(arg0, 0xEB8) = 4;
    layerField<u32>(arg0, 0x16D0) = (s32) (layerField<u32>(arg0, 0x16D0) | 1);
    layerField<u32>(arg0, 0x16A8) = (s32) (layerField<u32>(arg0, 0x16A8) | 8);
    layerField<u32>(arg0, 0x1788) = (s32) (layerField<u32>(arg0, 0x1788) | 1);
    layerField<u32>(arg0, 0x1760) = (s32) (layerField<u32>(arg0, 0x1760) | 8);
    tunitFunc__10GSgfxLayerFUc14GSgfxTunitFunc(arg0, 0U, 4);
    layerField<u32>(arg0, 0x1584) = 0;
    layerField<u32>(arg0, 0x1588) = 0;
    layerField<u32>(arg0, 0x1704) = (s32) (layerField<u32>(arg0, 0x1704) | 1);
    layerField<u32>(arg0, 0x16A8) = (s32) (layerField<u32>(arg0, 0x16A8) | 0x20);
    layerField<u32>(arg0, 0x17BC) = (s32) (layerField<u32>(arg0, 0x17BC) | 1);
    layerField<u32>(arg0, 0x1760) = (s32) (layerField<u32>(arg0, 0x1760) | 0x20);
}
#pragma opt_propagation reset
#pragma opt_dead_assignments reset

void renderState_NL_NVC_T__10GSgfxLayerFUc(void* layer, u8 n) {
    layerField<u8>(layer, 0xdb8) = 0;
    layerRenderMark(layer, 4, 0x16bc, 1);
    layerRenderMarkCommon(layer, n, n, 0);
    u8 i;
    for (i = 0; i < n; i++) {
        tgenFunc__10GSgfxLayerFUc13GSgfxTgenFunc12GSgfxTgenSrcP5GSmtxbP5GSmtx(layer, i, 1, (i + 4), 0, 0, 0);
    }
    for (i = 0; i < n; i++) {
        layerRenderMarkStage(layer, i, i, i, 0xff);
        layerRenderMark(layer, 8, 0x16d0, 1 << i);
        if (i == 0) {
            tunitFunc__10GSgfxLayerFUc14GSgfxTunitFunc(layer, i, 3);
        } else {
            tunitFunc__10GSgfxLayerFUc14GSgfxTunitFunc(layer, i, 5);
        }
        ((LayerRenderStageView*)layer)->textureUnits[i].first = 0;
        ((LayerRenderStageView*)layer)->textureUnits[i].second = 0;
        layerRenderMark(layer, 0x20, 0x1704, 1 << i);
    }
}

void renderState_NL_VC_T__10GSgfxLayerFUc(void* layer, u8 n) {
    layerField<u8>(layer, 0xdb8) = 1;
    layerRenderMark(layer, 4, 0x16bc, 1);
    layerRenderMarkCommon(layer, n, n, 0);
    cunitChannelGen__10GSgfxLayerFUc15GSgfxCunitAlpha13GSgfxCunitSrc13GSgfxCunitSrcUlPP10GSgfxLight14GSgfxLightType16GSgfxDiffuseFunc(layer, 0, 2, 0, 1, 0, 0, 2, 0);
    for (u8 i = 0; i < n; i++) {
        tgenFunc__10GSgfxLayerFUc13GSgfxTgenFunc12GSgfxTgenSrcP5GSmtxbP5GSmtx(layer, i, 1, (i + 4), 0, 0, 0);
    }
    for (u8 i = 0; i < n; i++) {
        layerRenderMarkStage(layer, i, i, i, 4);
        layerRenderMark(layer, 8, 0x16d0, 1 << i);
        if (i == 0) {
            tunitFunc__10GSgfxLayerFUc14GSgfxTunitFunc(layer, i, 0);
        } else {
            tunitFunc__10GSgfxLayerFUc14GSgfxTunitFunc(layer, i, 7);
        }
        ((LayerRenderStageView*)layer)->textureUnits[i].first = 0;
        ((LayerRenderStageView*)layer)->textureUnits[i].second = 0;
        layerRenderMark(layer, 0x20, 0x1704, 1 << i);
    }
}

void LoadHWState__10GSgfxLayerFv(void* layer) {
    LayerHWView* view=static_cast<LayerHWView*>(layer);
    if (_layerStateLastHWState!=view->hw) {
        if (_layerStateLastHWState) memcpy(_layerStateLastHWState,gsgfxState,0xc40);
        memcpy(gsgfxState,view->hw,0xc40); _layerStateLastHWState=view->hw;
    }
}

void SetupRenderState__10GSgfxLayerFv(LayerPassView* layer) {
    if (_layerStateLastHWState != layer->savedHardware) {
        if (_layerStateLastHWState) memcpy(_layerStateLastHWState, gsgfxState, sizeof(layer->savedHardware));
        memcpy(gsgfxState, layer->savedHardware, sizeof(layer->savedHardware));
        _layerStateLastHWState = layer->savedHardware;
    }
    if (layer->flags &0x80000000) { GSgfx_GCInvalidateState(); layer->flags &=~0x80000000; }
    if (layer->flags &0x20000000) { gsgfxState->dirty|=0x10; layer->flags &=~0x20000000; }
    if (layer->flags &0x08000000) { *(volatile u8*)0xcc008000=0x48; layer->flags &=~0x08000000; }
    if (layer->flags &0x10000000) {
        LayerBPCommand invalidate;
        LayerBPCommand indirect;
        indirect.value=0;
        invalidate.value=0;
        indirect.fields.address=0x0f;
        *(volatile u8*)0xcc008000=0x61; *(volatile u32*)0xcc008000=indirect.value;
        invalidate.fields.address=0x66;
        invalidate.fields.payload=0x1000;
        *(volatile u8*)0xcc008000=0x61; *(volatile u32*)0xcc008000=invalidate.value;
        invalidate.fields.payload=0x1100;
        *(volatile u8*)0xcc008000=0x61; *(volatile u32*)0xcc008000=invalidate.value;
        gsgfxState->dirty|=0x800; layer->flags &=~0x10000000;
    }
    if (layer->flags &0x40000000) {
        LayerBPCommand invalidate;
        invalidate.fields.address=0x63;
        invalidate.fields.payload=0;
        *(volatile u8*)0xcc008000=0x61; *(volatile u32*)0xcc008000=invalidate.value;
        layer->flags &=~0x40000000;
    }
    loadPassLights(layer);
    SetupGPUState__10GSgfxLayerFv(layer);
    loadPassTextures(layer);
    GSgfxVF* format = layer->vertexFormat;
    if (format) {
        LayerRenderPass& pass = layer->passes[layer->currentPass];
        if (pass.descriptor!=format || (format->flags&4)) {
            GSgfx_GCWriteVtxDesc(format->descriptors);
            for (VFArray* a = format->arrays;a->attribute!=255;a++)
                GSgfx_GCWriteArray(a->attribute,a->data,a->stride);
            pass.descriptor=format;
        }
        if (pass.formats[format->index]!=format || (format->flags&2)) {
            GSgfx_GCWriteVtxAttrFmt(layerField<GXVtxFmt>(format, 4), reinterpret_cast<const GXVtxAttrFmtList*>(format->formats));
            pass.formats[format->index]=format;
        }
        u8 sync=0;
        for (VFArray* a = format->arrays;a->attribute!=255;a++) if (a->flags&1) {
            DCStoreRangeNoSync(a->data,a->size); sync=1; a->flags&=~1;
        }
        if (sync==1) PPCSync();
        if (format->flags&8) *(volatile u8*)0xcc008000=0x48;
        format->flags&=~6;
        if (GSgfxVFHasElement(layer->vertexFormat, 0)==0) {
            loadLayerMatrix(layer);
        }
    } else {
        loadLayerMatrix(layer);
    }
    GSgfx_GCFlushState();
}

__declspec(weak) void GSgfx_GCSetProjection(s32 arg0, u8 *arg1) {
    ProjArgs *p = reinterpret_cast<ProjArgs*>(arg1);
    u32 *cached;
    u32 *input;
    u8 changed;
    if (PROJ_CACHE.type != arg0) changed = 1;
    else {
        changed = 0;
        cached=PROJ_CACHE.args.v;
        input=p->v;
        for (s32 i=0;i<6;i++,cached++,input++) {
            if (*cached != *input) { changed=1; break; }
        }
    }
    if (changed == 1) {
        GXWGFifo.u8 = 0x10;
        GXWGFifo.u16 = 6;
        GXWGFifo.u16 = 0x1020;
        GXWGFifo.f32 = layerField<float>(arg1, 0x0);
        GXWGFifo.f32 = layerField<float>(arg1, 0x4);
        GXWGFifo.f32 = layerField<float>(arg1, 0x8);
        GXWGFifo.f32 = layerField<float>(arg1, 0xC);
        GXWGFifo.f32 = layerField<float>(arg1, 0x10);
        GXWGFifo.f32 = layerField<float>(arg1, 0x14);
        GXWGFifo.u32 = arg0;
        PROJ_CACHE.type = arg0;
        ProjCache *c = &PROJ_CACHE;
        c->args.v[0] = p->v[0]; c->args.v[1] = p->v[1]; c->args.v[2] = p->v[2];
        c->args.v[3] = p->v[3]; c->args.v[4] = p->v[4]; c->args.v[5] = p->v[5];
    }
}

__declspec(weak) void GSgfx_GCSetScissor(u16 arg0, u16 arg1, u16 arg2, u16 arg3, s32 arg4, s32 arg5) {
    LayerScissorCache *c = reinterpret_cast<LayerScissorCache*>(gsgfxState);
    if (c->x != arg0 || c->y != arg1 || c->width != arg2 || c->height != arg3 || c->offsetX != arg4 || c->offsetY != arg5) {
        GSgfx_GCWriteScissor(arg0 + arg4 + 342, arg1 + arg5 + 342, arg2, arg3);
        reinterpret_cast<LayerScissorCache*>(gsgfxState)->x = arg0;
        reinterpret_cast<LayerScissorCache*>(gsgfxState)->y = arg1;
        reinterpret_cast<LayerScissorCache*>(gsgfxState)->width = arg2;
        reinterpret_cast<LayerScissorCache*>(gsgfxState)->height = arg3;
        reinterpret_cast<LayerScissorCache*>(gsgfxState)->offsetX = arg4;
        reinterpret_cast<LayerScissorCache*>(gsgfxState)->offsetY = arg5;
    }
}

__declspec(weak) void GSgfx_GCSetChanCtrl(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u8 cachedEnable = LAYER_CHAN_CTRL_ARGS[arg0].enable;
    if (cachedEnable != arg1 || LAYER_CHAN_CTRL_CACHE->chan[arg0].ambient != arg2 || LAYER_CHAN_CTRL_CACHE->chan[arg0].material != arg3 ||
        LAYER_CHAN_CTRL_CACHE->chan[arg0].lights != arg4 || LAYER_CHAN_CTRL_CACHE->chan[arg0].diffuse != arg5 || LAYER_CHAN_CTRL_CACHE->chan[arg0].attenuation != arg6)
        GSgfx_GCWriteChanCtrl(arg0, arg1, arg2, arg3, arg4, arg5, arg6);
}

__declspec(weak) void GSgfx_GCSetAmbColor(s32 arg0, GXColor arg1) {
    s32 idx = arg0 - 4;
    if (LAYER_GC_FIELD(u32, 0x4b9 + idx * 5) != *reinterpret_cast<u32*>(&arg1) || LAYER_AMB_CACHE[idx].dirty == 1)
        GSgfx_GCWriteAmbColor(arg0, *reinterpret_cast<LayerColor4*>(&arg1));
}

__declspec(weak) void GSgfx_GCSetMatColor(s32 arg0, GXColor arg1) {
    s32 idx = arg0 - 4;
    if (LAYER_GC_FIELD(u32, 0x4c3 + idx * 5) != *reinterpret_cast<u32*>(&arg1) || LAYER_MAT_CACHE[idx].dirty == 1)
        GSgfx_GCWriteMatColor(arg0, *reinterpret_cast<LayerColor4*>(&arg1));
}

__declspec(weak) void GSgfx_GCSetTevOrder(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (LAYER_TEV_ORDER_CACHE->stage[arg0].coordinate != arg1 || LAYER_TEV_ORDER_CACHE->stage[arg0].map != arg2 || LAYER_TEV_ORDER_CACHE->stage[arg0].color != arg3)
        GSgfx_GCWriteTevOrder(arg0, arg1, arg2, arg3);
}

__declspec(weak) void GSgfx_GCSetTevColorIn(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *cached = reinterpret_cast<u8*>(gsgfxState) + arg0 * sizeof(LayerTevInput);
    if (reinterpret_cast<LayerTevColorInputCache*>(cached)->a != arg1 || reinterpret_cast<LayerTevColorInputCache*>(cached)->b != arg2 || reinterpret_cast<LayerTevColorInputCache*>(cached)->c != arg3 || reinterpret_cast<LayerTevColorInputCache*>(cached)->d != arg4) {
        LAYER_TEV_STATE->color[arg0].fields.a = arg1;
        LAYER_TEV_STATE->color[arg0].fields.b = arg2;
        LAYER_TEV_STATE->color[arg0].fields.c = arg3;
        LAYER_TEV_STATE->color[arg0].fields.d = arg4;
        layerField<s32>(gsgfxState, 0x1C) |= 1 << arg0;
        layerTevColorInCache()[arg0].a = arg1;
        layerTevColorInCache()[arg0].b = arg2;
        layerTevColorInCache()[arg0].c = arg3;
        layerTevColorInCache()[arg0].d = arg4;
    }
}

__declspec(weak) void GSgfx_GCSetTevAlphaIn(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *cached = reinterpret_cast<u8*>(gsgfxState) + arg0 * sizeof(LayerTevInput);
    if (reinterpret_cast<LayerTevAlphaInputCache*>(cached)->a != arg1 || reinterpret_cast<LayerTevAlphaInputCache*>(cached)->b != arg2 || reinterpret_cast<LayerTevAlphaInputCache*>(cached)->c != arg3 || reinterpret_cast<LayerTevAlphaInputCache*>(cached)->d != arg4) {
        LAYER_TEV_STATE->alpha[arg0].fields.a = arg1;
        LAYER_TEV_STATE->alpha[arg0].fields.b = arg2;
        LAYER_TEV_STATE->alpha[arg0].fields.c = arg3;
        LAYER_TEV_STATE->alpha[arg0].fields.d = arg4;
        layerField<s32>(gsgfxState, 0x20) |= 1 << arg0;
        layerTevAlphaInCache()[arg0].a = arg1;
        layerTevAlphaInCache()[arg0].b = arg2;
        layerTevAlphaInCache()[arg0].c = arg3;
        layerTevAlphaInCache()[arg0].d = arg4;
    }
}

__declspec(weak) void GSgfx_GCSetTevColorOp(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    u8 *cached = reinterpret_cast<u8*>(gsgfxState) + arg0 * sizeof(LayerTevOperation);
    if (reinterpret_cast<LayerTevColorOperationCache*>(cached)->operation != arg1 || reinterpret_cast<LayerTevColorOperationCache*>(cached)->bias != arg2 || reinterpret_cast<LayerTevColorOperationCache*>(cached)->scale != arg3 || reinterpret_cast<LayerTevColorOperationCache*>(cached)->clamp != arg4 || reinterpret_cast<LayerTevColorOperationCache*>(cached)->output != arg5) {
        if (arg1 <= 1) {
            LAYER_TEV_STATE->color[arg0].fields.bias = arg2;
            LAYER_TEV_STATE->color[arg0].fields.sub = arg1;
            LAYER_TEV_STATE->color[arg0].fields.clamp = arg4;
            LAYER_TEV_STATE->color[arg0].fields.shift = arg3;
            LAYER_TEV_STATE->color[arg0].fields.dest = arg5;
        } else {
            LAYER_TEV_STATE->color[arg0].fields.bias = 3;
            LAYER_TEV_STATE->color[arg0].fields.sub = arg1;
            LAYER_TEV_STATE->color[arg0].fields.clamp = arg4;
            LAYER_TEV_STATE->color[arg0].fields.shift = (arg1 >> 1) & 3;
            LAYER_TEV_STATE->color[arg0].fields.dest = arg5;
        }
        layerField<s32>(gsgfxState, 0x1C) |= 1 << arg0;
        layerTevColorOpCache()[arg0].operation = arg1;
        layerTevColorOpCache()[arg0].bias = arg2;
        layerTevColorOpCache()[arg0].scale = arg3;
        layerTevColorOpCache()[arg0].clamp = arg4;
        layerTevColorOpCache()[arg0].output = arg5;
    }
}

__declspec(weak) void GSgfx_GCSetTevAlphaOp(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    u8 *cached = reinterpret_cast<u8*>(gsgfxState) + arg0 * sizeof(LayerTevOperation);
    if (reinterpret_cast<LayerTevAlphaOperationCache*>(cached)->operation != arg1 || reinterpret_cast<LayerTevAlphaOperationCache*>(cached)->bias != arg2 || reinterpret_cast<LayerTevAlphaOperationCache*>(cached)->scale != arg3 || reinterpret_cast<LayerTevAlphaOperationCache*>(cached)->clamp != arg4 || reinterpret_cast<LayerTevAlphaOperationCache*>(cached)->output != arg5) {
        if (arg1 <= 1) {
            LAYER_TEV_STATE->alpha[arg0].fields.bias = arg2;
            LAYER_TEV_STATE->alpha[arg0].fields.sub = arg1;
            LAYER_TEV_STATE->alpha[arg0].fields.clamp = arg4;
            LAYER_TEV_STATE->alpha[arg0].fields.shift = arg3;
            LAYER_TEV_STATE->alpha[arg0].fields.dest = arg5;
        } else {
            LAYER_TEV_STATE->alpha[arg0].fields.bias = 3;
            LAYER_TEV_STATE->alpha[arg0].fields.sub = arg1;
            LAYER_TEV_STATE->alpha[arg0].fields.clamp = arg4;
            LAYER_TEV_STATE->alpha[arg0].fields.shift = (arg1 >> 1) & 3;
            LAYER_TEV_STATE->alpha[arg0].fields.dest = arg5;
        }
        layerField<s32>(gsgfxState, 0x20) |= 1 << arg0;
        layerTevAlphaOpCache()[arg0].operation = arg1;
        layerTevAlphaOpCache()[arg0].bias = arg2;
        layerTevAlphaOpCache()[arg0].scale = arg3;
        layerTevAlphaOpCache()[arg0].clamp = arg4;
        layerTevAlphaOpCache()[arg0].output = arg5;
    }
}

__declspec(weak) void GSgfx_GCSetTevDirect(s32 arg0) {
    if (TEVST(arg0) != 1) {
        layerSetTevIndirect(arg0, 0, GX_ITF_8, GX_ITB_NONE, GX_ITM_OFF, GX_ITW_OFF, GX_ITW_OFF, 0, 0, 0);
        TEVST(arg0) = 1;
    }
}

__declspec(weak) void GSgfx_GCSetTevIndirect(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg_sp8, s32 arg_spC) {
    layerSetTevIndirect(arg0, arg1, (GXIndTexFormat)arg2, (GXIndTexBiasSel)arg3, (GXIndTexMtxID)arg4, (GXIndTexWrap)arg5, (GXIndTexWrap)arg6, arg7, arg_sp8, arg_spC);
}

__declspec(weak) void GSgfx_GCSetTevIndWarp(s32 arg0, s32 arg1, u8 arg2, u8 arg3, s32 arg4) {
    GXIndTexWrap wrap = arg3 ? GX_ITW_0 : GX_ITW_OFF;
    layerSetTevIndirect(arg0, arg1, GX_ITF_8, arg2 ? GX_ITB_STU : GX_ITB_NONE, (GXIndTexMtxID)arg4, wrap, wrap, 0, 0, 0);
}

__declspec(weak) void GSgfx_GCSetTevIndBumpXYZ(s32 arg0, s32 arg1, s32 arg2) {
    layerSetTevIndirect(arg0, arg1, GX_ITF_8, GX_ITB_STU, (GXIndTexMtxID)arg2, GX_ITW_OFF, GX_ITW_OFF, 0, 0, 0);
}

__declspec(weak) void GSgfx_GCSetTevIndRepeat(s32 arg0) {
    layerSetTevIndirect(arg0, 0, GX_ITF_8, GX_ITB_NONE, GX_ITM_OFF, GX_ITW_0, GX_ITW_0, 1, 0, 0);
}

__declspec(weak) void GSgfx_GCSetIndTexOrder(s32 arg0, s32 arg1, s32 arg2) {
    u8 *cached = reinterpret_cast<u8*>(gsgfxState) + arg0 * sizeof(LayerIndOrder);
    if (reinterpret_cast<LayerIndOrderCache*>(cached)->coordinate != arg1 || reinterpret_cast<LayerIndOrderCache*>(cached)->map != arg2) {
        switch (arg0) {
        case 0:
            LAYER_IND_STATE->order.fields.map0 = arg2;
            LAYER_IND_STATE->order.fields.coordinate0 = arg1;
            break;
        case 1:
            LAYER_IND_STATE->order.fields.map1 = arg2;
            LAYER_IND_STATE->order.fields.coordinate1 = arg1;
            break;
        case 2:
            LAYER_IND_STATE->order.fields.map2 = arg2;
            LAYER_IND_STATE->order.fields.coordinate2 = arg1;
            break;
        case 3:
            LAYER_IND_STATE->order.fields.map3 = arg2;
            LAYER_IND_STATE->order.fields.coordinate3 = arg1;
            break;
        }
        layerField<s32>(gsgfxState, 0x0) |= 0x2000;
        layerField<s32>(gsgfxState, 0xC) |= 1 << arg1;
        layerIndOrderCache()[arg0].coordinate = arg1;
        layerIndOrderCache()[arg0].map = arg2;
    }
}

__declspec(weak) void GSgfx_GCSetIndTexCoordScale(s32 arg0, s32 arg1, s32 arg2) {
    if (reinterpret_cast<LayerIndCache*>(gsgfxState)->scale[arg0].s != arg1 || reinterpret_cast<LayerIndCache*>(gsgfxState)->scale[arg0].t != arg2)
        GSgfx_GCWriteIndTexCoordScale(arg0, arg1, arg2);
}

__declspec(weak) void GSgfx_GCSetTevKColor(s32 arg0, GXColor arg1) {
    if (LAYER_GC_FIELD(u32, 0xa11 + arg0 * 5) != *reinterpret_cast<u32*>(&arg1) || LAYER_KCOLOR_CACHE[arg0].dirty == 1)
        GSgfx_GCWriteTevKColor(arg0, *reinterpret_cast<LayerColor4*>(&arg1));
}

__declspec(weak) void GSgfx_GCSetTevSwapModeTable(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *cached = reinterpret_cast<u8*>(gsgfxState) + arg0 * sizeof(LayerSwapTable);
    if (reinterpret_cast<LayerSwapTableCache*>(cached)->red != arg1 || reinterpret_cast<LayerSwapTableCache*>(cached)->green != arg2 || reinterpret_cast<LayerSwapTableCache*>(cached)->blue != arg3 || reinterpret_cast<LayerSwapTableCache*>(cached)->alpha != arg4) {
        s32 b;
        s32 a;
        a = arg0 * 2;
        b = a + 1;
        LAYER_TEV_KSEL_STATE->ksel[a].fields.swap0 = arg1;
        LAYER_TEV_KSEL_STATE->ksel[a].fields.swap1 = arg2;
        LAYER_TEV_KSEL_STATE->ksel[b].fields.swap0 = arg3;
        LAYER_TEV_KSEL_STATE->ksel[b].fields.swap1 = arg4;
        layerField<s32>(gsgfxState, 0x18) |= 1 << a;
        layerField<s32>(gsgfxState, 0x18) |= 1 << b;
        layerSwapTableCache()[arg0].red = arg1;
        layerSwapTableCache()[arg0].green = arg2;
        layerSwapTableCache()[arg0].blue = arg3;
        layerSwapTableCache()[arg0].alpha = arg4;
    }
}

__declspec(weak) void GSgfx_GCSetBlendMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_r0;

    if (((s32) reinterpret_cast<LayerBlendCache*>(gsgfxState)->mode != arg0) || ((s32) reinterpret_cast<LayerBlendCache*>(gsgfxState)->source != arg1) || ((s32) reinterpret_cast<LayerBlendCache*>(gsgfxState)->destination != arg2) || ((s32) reinterpret_cast<LayerBlendCache*>(gsgfxState)->operation != arg3)) {
        var_r0 = 0;
        if ((arg0 == 1) || (arg0 == 3)) {
            var_r0 = 1;
        }
        LAYER_BLEND_STATE->blend.fields.blend = var_r0;
        LAYER_BLEND_STATE->blend.fields.logic = (u8)(arg0 == 2);
        LAYER_BLEND_STATE->blend.fields.source = arg1;
        LAYER_BLEND_STATE->blend.fields.destination = arg2;
        LAYER_BLEND_STATE->blend.fields.subtract = (u8)(arg0 == 3);
        LAYER_BLEND_STATE->blend.fields.operation = arg3;
        layerField<s32>(gsgfxState, 0x0) = (s32) (layerField<s32>(gsgfxState, 0x0) | 4);
        reinterpret_cast<LayerBlendCache*>(gsgfxState)->mode = arg0;
        reinterpret_cast<LayerBlendCache*>(gsgfxState)->source = arg1;
        reinterpret_cast<LayerBlendCache*>(gsgfxState)->destination = arg2;
        reinterpret_cast<LayerBlendCache*>(gsgfxState)->operation = arg3;
    }
}

__declspec(weak) void GSgfx_GCSetAlphaCompare(s32 arg0, u8 arg1, s32 arg2, s32 arg3, u8 arg4) {
    if (((s32) reinterpret_cast<LayerAlphaCompareCache*>(gsgfxState)->compare0 != arg0) || ((u8) reinterpret_cast<LayerAlphaCompareCache*>(gsgfxState)->reference0 != arg1) || ((s32) reinterpret_cast<LayerAlphaCompareCache*>(gsgfxState)->operation != arg2) || ((s32) reinterpret_cast<LayerAlphaCompareCache*>(gsgfxState)->compare1 != arg3) || ((u8) reinterpret_cast<LayerAlphaCompareCache*>(gsgfxState)->reference1 != arg4)) {
        layerField<u8>(gsgfxState, 0x1FB) = arg1;
        layerField<u8>(gsgfxState, 0x1FA) = arg4;
        layerField<u8>(gsgfxState, 0x1F9) = (u8) ((layerField<u8>(gsgfxState, 0x1F9) & ~7) | (arg0 & 7));
        layerField<u8>(gsgfxState, 0x1F9) = (u8) ((layerField<u8>(gsgfxState, 0x1F9) & ~0x38) | ((arg3 << 3) & 0x38));
        layerField<u8>(gsgfxState, 0x1F9) = (u8) ((layerField<u8>(gsgfxState, 0x1F9) & ~0xC0) | ((arg2 << 6) & 0xC0));
        layerField<s32>(gsgfxState, 0x0) = (s32) (layerField<s32>(gsgfxState, 0x0) | 0x100);
        reinterpret_cast<LayerAlphaCompareCache*>(gsgfxState)->compare0 = arg0;
        reinterpret_cast<LayerAlphaCompareCache*>(gsgfxState)->reference0 = arg1;
        reinterpret_cast<LayerAlphaCompareCache*>(gsgfxState)->operation = arg2;
        reinterpret_cast<LayerAlphaCompareCache*>(gsgfxState)->compare1 = arg3;
        reinterpret_cast<LayerAlphaCompareCache*>(gsgfxState)->reference1 = arg4;
    }
}

__declspec(weak) void GSgfx_GCSetFogRangeAdj(u8 arg0, u16 arg1, u8 *arg2) {
    LayerFogRangeTable *p = reinterpret_cast<LayerFogRangeTable*>(arg2);
    u8 changed;
    if (LAYER_FOG_RANGE_CACHE->enable != arg0 || LAYER_FOG_RANGE_CACHE->center != arg1) changed = 1;
    else {
        changed = 0;
        for (s32 i = 0; i < 5; i++) {
            if (LAYER_FOG_RANGE_CACHE->table.v[i] != p->v[i]) { changed = 1; break; }
        }
    }
    if (changed == 1)
        GSgfx_GCWriteFogRangeAdj(arg0, arg1, reinterpret_cast<GXFogAdjTable*>(arg2));
}

void SetupGPUState__10GSgfxLayerFv(void *arg0) {
    s32 depthCompare;
    u8 depthEnabled;
    s32 lightType;
    s32 pixelFlags;
    s32 clipMode;
    s32 fogType;
    u8 textureCount;
    u8 colorUpdate;
    u8 alphaUpdate;
    u8 depthBeforeTexture;
    u8 dither;
    u8 coplanar;
    u8 channelCount;
    u8 tevStageCount;
    u8 indirectStageCount;
    u8 dstAlphaEnabled;
    u8 dstAlpha;
    u8 *viewport;

    LayerPassView* layer = static_cast<LayerPassView*>(arg0);
    u8* render;
    u8* pass = reinterpret_cast<u8*>(&layer->passes[layer->currentPass]);
    u32 dirty = LAYER_STATE_FIELD(u32, pass, 0);
    if (dirty != 0) {
        render = reinterpret_cast<u8*>(&layer->render);
        if (dirty & 1) {
            if (LAYER_STATE_FIELD(s32, pass, 0x4) & 1) {
                textureCount = reinterpret_cast<LayerRenderLights*>(render)->textureCount;
                if (LAYER_STATE_FIELD(u8, gsgfxState, 0x3F8) != textureCount) {
                    LAYER_STATE_FIELD(LayerGenModeCounts, gsgfxState, 0x33).textures = textureCount;
                    gsgfxState->dirty |= 0x02000000 | 1;
                    LAYER_STATE_FIELD(u8, gsgfxState, 0x3F8) = textureCount;
                }
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x8) != 0) {
                for (s32 coord = 0; coord < reinterpret_cast<LayerRenderLights*>(render)->textureCount; ++coord) {
                    u8* record = render + coord * static_cast<s32>(sizeof(LayerTexGen));
                    if (LAYER_STATE_FIELD(u32, pass, 0x8) & (1 << coord)) {
                        LayerTexGen& gen = LAYER_STATE_FIELD(LayerTexGen, record, 4);
                        u8* bumpLight = LAYER_STATE_FIELD(u8*, record, 0x18);
                        if (bumpLight != NULL) {
                            gen.function = LAYER_STATE_FIELD(u8, bumpLight, 0x7C) + GX_TG_BUMP0;
                        }
                        setLayerTexCoordGen(coord, gen.function, gen.source, gen.matrix, gen.normalize, gen.postMatrix);
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x8) = 0U;
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x4) & 4) {
                setLayerLineSize(LAYER_STATE_FIELD(u8, render, 0xc4), LAYER_STATE_FIELD(s32, render, 0xc8));
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x4) & 8) {
                setLayerPointSize(LAYER_STATE_FIELD(u8, render, 0xcc), LAYER_STATE_FIELD(s32, render, 0xd0));
            }
            if (LAYER_STATE_FIELD(u32, pass, 0xC) != 0) {
                u8* record = render;
                for (s32 coord = 0; coord < reinterpret_cast<LayerRenderLights*>(render)->textureCount; record += 2, ++coord) {
                    if (LAYER_STATE_FIELD(u32, pass, 0xC) & (1 << coord)) {
                        setLayerTexOffsets(coord, LAYER_STATE_FIELD(u8, record, 0xD4), LAYER_STATE_FIELD(u8, record, 0xD5));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0xC) = 0U;
            }
            if (LAYER_STATE_FIELD(s32, pass, 0x4) & 0x20) {
                GSgfx_GCSetProjection(LAYER_STATE_FIELD(s32, render, 0xE4), render + 0xE8);
            }
            LAYER_STATE_FIELD(s32, pass, 0x4) = 0;
        }
        if (LAYER_STATE_FIELD(s32, pass, 0x0) & 2) {
            if (LAYER_STATE_FIELD(s32, pass, 0x10) & 8) {
                coplanar = LAYER_STATE_FIELD(u8, render, 0x118);
                if (LAYER_STATE_FIELD(u8, gsgfxState, 0x438) != coplanar) {
                    LAYER_STATE_FIELD(LayerRasterEnable, gsgfxState, 0x31).enabled = coplanar;
                    gsgfxState->dirty |= 1;
                    LAYER_STATE_FIELD(u8, gsgfxState, 0x438) = coplanar;
                }
            }
            if (LAYER_STATE_FIELD(s32, pass, 0x10) & 2) {
                setLayerCullMode(LAYER_STATE_FIELD(GXCullMode, render, 0x11C));
            }
            if (LAYER_STATE_FIELD(s32, pass, 0x10) & 4) {
                clipMode = LAYER_STATE_FIELD(s32, render, 0x120);
                if (LAYER_STATE_FIELD(s32, gsgfxState, 0x440) != clipMode) {
                    LAYER_STATE_FIELD(s32, gsgfxState, 0x54) = clipMode;
                    gsgfxState->dirty |= 0x04000000;
                    LAYER_STATE_FIELD(s32, gsgfxState, 0x440) = clipMode;
                }
            }
            if (LAYER_STATE_FIELD(s32, pass, 0x10) & 1) {
                GSgfx_GCSetScissor(LAYER_STATE_FIELD(u16, render, 0x100), LAYER_STATE_FIELD(u16, render, 0x102), LAYER_STATE_FIELD(u16, render, 0x104), LAYER_STATE_FIELD(u16, render, 0x106), 0, 0);
            }
            if (LAYER_STATE_FIELD(s32, pass, 0x10) & 0x10) {
                GSgfxVideoSetViewport__Fffffb( LAYER_STATE_FIELD(float, render, 0x108), LAYER_STATE_FIELD(float, render, 0x10C), LAYER_STATE_FIELD(float, render, 0x110), LAYER_STATE_FIELD(float, render, 0x114), false);
            }
            LAYER_STATE_FIELD(s32, pass, 0x10) = 0;
        }
        if (LAYER_STATE_FIELD(s32, pass, 0x0) & 4) {
            if (LAYER_STATE_FIELD(s32, pass, 0x14) & 1) {
                channelCount = LAYER_STATE_FIELD(u8, render, 0x148);
                if (LAYER_STATE_FIELD(u8, gsgfxState, 0x454) != channelCount) {
                    LAYER_STATE_FIELD(LayerGenModeCounts, gsgfxState, 0x33).channels = channelCount;
                    gsgfxState->dirty |= 0x01000000 | 1;
                    LAYER_STATE_FIELD(u8, gsgfxState, 0x454) = channelCount;
                }
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x18) != 0) {
                for (s32 channel = 0; channel < 4; ++channel) {
                    u8* record = render + channel * 0x38;
                    if (LAYER_STATE_FIELD(s32, pass, 0x18) & (1 << channel)) {
                        if (LAYER_STATE_FIELD(u8, record, 0x14C) != 0) {
                            u8* light;
                            u8 lightIndex;
                            u8** lights;
                            s32 lightMask;
                            s32 attenuation;
                            attenuation = LAYER_STATE_FIELD(s32, record, 0x160);
                            lights = reinterpret_cast<u8**>(record + 0x164);
                            lightMask = 0;
                            while ((light = *lights) != NULL) {
                                lightIndex = 0;
                                while (lightIndex < 8U) {
                                    lightType = LAYER_STATE_FIELD(s32, light, 0x4);
                                    if ((attenuation == lightType) || ((attenuation == 2) && (lightType == 1))) {
                                        lightMask |= 1 << LAYER_STATE_FIELD(u8, light, 0x7C);
                                    }
                                    lightIndex += 1;
                                }
                                ++lights;
                            }
                            LAYER_STATE_FIELD(s32, record, 0x158) = lightMask;
                        } else {
                            LAYER_STATE_FIELD(s32, record, 0x158) = 0;
                        }
                        GSgfx_GCSetChanCtrl(channel, LAYER_STATE_FIELD(u8, record, 0x14C), LAYER_STATE_FIELD(s32, record, 0x150), LAYER_STATE_FIELD(s32, record, 0x154), LAYER_STATE_FIELD(s32, record, 0x158), LAYER_STATE_FIELD(s32, record, 0x15C), LAYER_STATE_FIELD(s32, record, 0x160));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x18) = 0U;
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x1C) != 0) {
                for (s32 channel = 0; channel < (s32) LAYER_STATE_FIELD(u8, render, 0x148); ++channel) {
                    u8* record = render + channel * 4;
                    if (LAYER_STATE_FIELD(s32, pass, 0x1C) & (1 << channel)) {
                        GSgfx_GCSetAmbColor(channel + 4, LAYER_STATE_FIELD(GXColor, record, 0x22C));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x1C) = 0U;
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x20) != 0) {
                for (s32 channel = 0; channel < (s32) LAYER_STATE_FIELD(u8, render, 0x148); ++channel) {
                    u8* record = render + channel * 4;
                    if (LAYER_STATE_FIELD(s32, pass, 0x20) & (1 << channel)) {
                        GSgfx_GCSetMatColor(channel + 4, LAYER_STATE_FIELD(GXColor, record, 0x234));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x20) = 0U;
            }
            LAYER_STATE_FIELD(s32, pass, 0x14) = 0;
        }
        if (LAYER_STATE_FIELD(s32, pass, 0x0) & 8) {
            if (LAYER_STATE_FIELD(s32, pass, 0x24) & 1) {
                tevStageCount = static_cast<u8>(LAYER_STATE_FIELD(u8, render, 0x23C));
                if (LAYER_STATE_FIELD(u8, gsgfxState, 0x58C) != tevStageCount) {
                    LAYER_STATE_FIELD(LayerGenModeStages, gsgfxState, 0x32).stages = tevStageCount - 1;
                    gsgfxState->dirty |= 1;
                    LAYER_STATE_FIELD(u8, gsgfxState, 0x58C) = tevStageCount;
                }
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x28) != 0) {
                for (s32 stage = 0; stage < (s32) LAYER_STATE_FIELD(u8, render, 0x23C); ++stage) {
                    u8* record = render + stage * 0xC;
                    if (LAYER_STATE_FIELD(s32, pass, 0x28) & (1 << stage)) {
                        GSgfx_GCSetTevOrder(stage, LAYER_STATE_FIELD(s32, record, 0x240), LAYER_STATE_FIELD(s32, record, 0x244), LAYER_STATE_FIELD(s32, record, 0x248));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x28) = 0U;
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x2C) != 0) {
                for (s32 stage = 0; stage < (s32) LAYER_STATE_FIELD(u8, render, 0x23C); ++stage) {
                    u8* record = render + stage * 0x10;
                    if (LAYER_STATE_FIELD(s32, pass, 0x2C) & (1 << stage)) {
                        GSgfx_GCSetTevColorIn(stage, LAYER_STATE_FIELD(s32, record, 0x300), LAYER_STATE_FIELD(s32, record, 0x304), LAYER_STATE_FIELD(s32, record, 0x308), LAYER_STATE_FIELD(s32, record, 0x30C));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x2C) = 0U;
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x30) != 0) {
                for (s32 stage = 0; stage < (s32) LAYER_STATE_FIELD(u8, render, 0x23C); ++stage) {
                    u8* record = render + stage * 0x10;
                    if (LAYER_STATE_FIELD(s32, pass, 0x30) & (1 << stage)) {
                        GSgfx_GCSetTevAlphaIn(stage, LAYER_STATE_FIELD(s32, record, 0x400), LAYER_STATE_FIELD(s32, record, 0x404), LAYER_STATE_FIELD(s32, record, 0x408), LAYER_STATE_FIELD(s32, record, 0x40C));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x30) = 0U;
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x34) != 0) {
                for (s32 stage = 0; stage < (s32) LAYER_STATE_FIELD(u8, render, 0x23C); ++stage) {
                    u8* record = render + stage * 0x14;
                    if (LAYER_STATE_FIELD(s32, pass, 0x34) & (1 << stage)) {
                        GSgfx_GCSetTevColorOp(stage, LAYER_STATE_FIELD(s32, record, 0x500), LAYER_STATE_FIELD(s32, record, 0x504), LAYER_STATE_FIELD(s32, record, 0x508), LAYER_STATE_FIELD(u8, record, 0x50C), LAYER_STATE_FIELD(s32, record, 0x510));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x34) = 0U;
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x38) != 0) {
                for (s32 stage = 0; stage < (s32) LAYER_STATE_FIELD(u8, render, 0x23C); ++stage) {
                    u8* record = render + stage * 0x14;
                    if (LAYER_STATE_FIELD(s32, pass, 0x38) & (1 << stage)) {
                        GSgfx_GCSetTevAlphaOp(stage, LAYER_STATE_FIELD(s32, record, 0x640), LAYER_STATE_FIELD(s32, record, 0x644), LAYER_STATE_FIELD(s32, record, 0x648), LAYER_STATE_FIELD(u8, record, 0x64C), LAYER_STATE_FIELD(s32, record, 0x650));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x38) = 0U;
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x3C) != 0) {
                for (s32 id = 0; id < 4; ++id) {
                    u8* record = render + id * 12;
                    if (LAYER_STATE_FIELD(u32, pass, 0x3C) & (1 << id)) {
                        if (LAYER_STATE_FIELD(u32, record, 0x780) == 0) {
                            setLayerTevColor(id, LAYER_STATE_FIELD(GXColor, record, 0x784));
                        } else {
                            setLayerTevColorS10(id, LAYER_STATE_FIELD(GXColorS10, record, 0x784));
                        }
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x3C) = 0U;
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x40) != 0) {
                for (s32 stage = 0; stage < 4; ++stage) {
                    u8* record = render + stage * 0x24;
                    if (LAYER_STATE_FIELD(s32, pass, 0x40) & (1 << stage)) {
                        switch (LAYER_STATE_FIELD(u32, record, 0x7B0)) {
                        case 0:
                            GSgfx_GCSetTevDirect(stage);
                            break;
                        case 1:
                            GSgfx_GCSetTevIndirect(stage, (s32) LAYER_STATE_FIELD(u8, record, 0x7B4), LAYER_STATE_FIELD(s32, record, 0x7B8), LAYER_STATE_FIELD(s32, record, 0x7BC), LAYER_STATE_FIELD(s32, record, 0x7C0), LAYER_STATE_FIELD(s32, record, 0x7C4), LAYER_STATE_FIELD(s32, record, 0x7C8), (s32) LAYER_STATE_FIELD(u8, record, 0x7D0), (s32) LAYER_STATE_FIELD(u8, record, 0x7D1), LAYER_STATE_FIELD(s32, record, 0x7CC));
                            break;
                        case 2:
                            GSgfx_GCSetTevIndWarp(stage, (s32) LAYER_STATE_FIELD(u8, record, 0x7B4), (s32) LAYER_STATE_FIELD(u8, record, 0x7B5), (s32) LAYER_STATE_FIELD(u8, record, 0x7B6), LAYER_STATE_FIELD(s32, record, 0x7B8));
                            break;
                        case 3:
                            GSgfx_GCWriteTevIndTile(stage, (s32) LAYER_STATE_FIELD(u8, record, 0x7B4), (u16) LAYER_STATE_FIELD(u16, record, 0x7B6), (u16) LAYER_STATE_FIELD(u16, record, 0x7B8), (u16) LAYER_STATE_FIELD(u16, record, 0x7BA), (u16) LAYER_STATE_FIELD(u16, record, 0x7BC), LAYER_STATE_FIELD(s32, record, 0x7C0), LAYER_STATE_FIELD(s32, record, 0x7C4), LAYER_STATE_FIELD(s32, record, 0x7C8), LAYER_STATE_FIELD(s32, record, 0x7CC));
                            break;
                        case 4:
                            GSgfx_GCWriteTevIndBumpST(stage, LAYER_STATE_FIELD(u8, record, 0x7B4), LAYER_STATE_FIELD(s32, record, 0x7B8));
                            break;
                        case 5:
                            GSgfx_GCSetTevIndBumpXYZ(stage, LAYER_STATE_FIELD(u8, record, 0x7B4), LAYER_STATE_FIELD(s32, record, 0x7B8));
                            break;
                        case 6:
                            GSgfx_GCSetTevIndRepeat(stage);
                            break;
                        }
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x40) = 0U;
            }
            LAYER_STATE_FIELD(s32, pass, 0x24) = 0;
        }
        if (LAYER_STATE_FIELD(s32, pass, 0x0) & 0x80) {
            if (LAYER_STATE_FIELD(s32, pass, 0x44) & 1) {
                indirectStageCount = LAYER_STATE_FIELD(u8, render, 0x840);
                if (LAYER_STATE_FIELD(u8, gsgfxState, 0x58D) != indirectStageCount) {
                    LAYER_STATE_FIELD(GCGenModeRegister, gsgfxState, 0x30).indirectStages = indirectStageCount;
                    gsgfxState->dirty |= 1;
                    LAYER_STATE_FIELD(u8, gsgfxState, 0x58D) = indirectStageCount;
                }
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x48) != 0) {
                for (s32 stage = 0; stage < 4; ++stage) {
                    u8* record = render + stage * 8;
                    if (LAYER_STATE_FIELD(s32, pass, 0x48) & (1 << stage)) {
                        GSgfx_GCSetIndTexOrder(stage, LAYER_STATE_FIELD(s32, record, 0x844), LAYER_STATE_FIELD(s32, record, 0x848));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x48) = 0U;
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x4C) != 0) {
                for (s32 stage = 0; stage < 4; ++stage) {
                    u8* record = render + stage * 8;
                    if (LAYER_STATE_FIELD(s32, pass, 0x4C) & (1 << stage)) {
                        GSgfx_GCSetIndTexCoordScale(stage, LAYER_STATE_FIELD(s32, record, 0x864), LAYER_STATE_FIELD(s32, record, 0x868));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x4C) = 0U;
            }
            LAYER_STATE_FIELD(s32, pass, 0x44) = 0;
        }
        if (LAYER_STATE_FIELD(s32, pass, 0x0) & 0x10) {
            if (LAYER_STATE_FIELD(u32, pass, 0x50) != 0) {
                for (s32 stage = 0; stage < 4; ++stage) {
                    u8* record = render + stage * 4;
                    if (LAYER_STATE_FIELD(s32, pass, 0x50) & (1 << stage)) {
                        GSgfx_GCSetTevKColor(stage, LAYER_STATE_FIELD(GXColor, record, 0x884));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x50) = 0U;
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x54) != 0) {
                u8* record = render;
                for (s32 stage = 0; stage < LAYER_STATE_FIELD(u8, render, 0x23C); record += 4, ++stage) {
                    if (LAYER_STATE_FIELD(u32, pass, 0x54) & (1 << stage)) {
                        setLayerKonstColorSelector(stage, LAYER_STATE_FIELD(s32, record, 0x894));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x54) = 0U;
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x58) != 0) {
                u8* record = render;
                for (s32 stage = 0; stage < LAYER_STATE_FIELD(u8, render, 0x23C); record += 4, ++stage) {
                    if (LAYER_STATE_FIELD(u32, pass, 0x58) & (1 << stage)) {
                        setLayerKonstAlphaSelector(stage, LAYER_STATE_FIELD(s32, record, 0x8D4));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x58) = 0U;
            }
        }
        if (LAYER_STATE_FIELD(s32, pass, 0x0) & 0x20) {
            if (LAYER_STATE_FIELD(u32, pass, 0x5C) != 0) {
                u8* record = render;
                for (s32 stage = 0; stage < LAYER_STATE_FIELD(u8, render, 0x23C); record += 8, ++stage) {
                    if (LAYER_STATE_FIELD(u32, pass, 0x5C) & (1 << stage)) {
                        setLayerTevSwapMode(stage, LAYER_STATE_FIELD(s32, record, 0x914), LAYER_STATE_FIELD(s32, record, 0x918));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x5C) = 0U;
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x60) != 0) {
                for (s32 stage = 0; stage < 4; ++stage) {
                    u8* record = render + stage * 0x10;
                    if (LAYER_STATE_FIELD(s32, pass, 0x60) & (1 << stage)) {
                        GSgfx_GCSetTevSwapModeTable(stage, LAYER_STATE_FIELD(s32, record, 0x994), LAYER_STATE_FIELD(s32, record, 0x998), LAYER_STATE_FIELD(s32, record, 0x99C), LAYER_STATE_FIELD(s32, record, 0x9A0));
                    }
                }
                LAYER_STATE_FIELD(s32, pass, 0x60) = 0U;
            }
        }
        if (LAYER_STATE_FIELD(s32, pass, 0x0) & 0x40) {
            depthCompare = LAYER_STATE_FIELD(s32, render, 0x9F0);
            depthEnabled = LAYER_STATE_FIELD(u8, render, 0x9EC) != 0;
            if (LAYER_STATE_FIELD(u8, render, 0x9E8) == 1 && !depthEnabled) {
                depthEnabled = 1;
                depthCompare = GX_ALWAYS;
            }
            if (LAYER_STATE_FIELD(s32, pass, 0x64) & 1) {
                GSgfx_GCSetBlendMode(LAYER_STATE_FIELD(s32, render, 0x9D4), LAYER_STATE_FIELD(s32, render, 0x9D8), LAYER_STATE_FIELD(s32, render, 0x9DC), LAYER_STATE_FIELD(s32, render, 0x9E0));
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x64) & 2) {
                dstAlphaEnabled = LAYER_STATE_FIELD(u8, render, 0x9E4);
                dstAlpha = LAYER_STATE_FIELD(u8, render, 0x9E5);
                if (LAYER_STATE_FIELD(u8, gsgfxState, 0xBF2) != dstAlphaEnabled ||
                    LAYER_STATE_FIELD(u8, gsgfxState, 0xBF3) != dstAlpha) {
                    LAYER_STATE_FIELD(GCDstAlphaRegister, gsgfxState, 0x3C).enable = dstAlphaEnabled;
                    LAYER_STATE_FIELD(u8, gsgfxState, 0x3F) = dstAlpha;
                    gsgfxState->dirty |= 8;
                    LAYER_STATE_FIELD(u8, gsgfxState, 0xBF2) = dstAlphaEnabled;
                    LAYER_STATE_FIELD(u8, gsgfxState, 0xBF3) = dstAlpha;
                }
            }
            if (LAYER_STATE_FIELD(s32, pass, 0x64) & 4) {
                colorUpdate = LAYER_STATE_FIELD(u8, render, 0x9E6);
                if (LAYER_STATE_FIELD(u8, gsgfxState, 0xBC4) != colorUpdate) {
                    LAYER_STATE_FIELD(LayerColorUpdate, gsgfxState, 0x3B).color = colorUpdate;
                    gsgfxState->dirty |= 4;
                    LAYER_STATE_FIELD(u8, gsgfxState, 0xBC4) = colorUpdate;
                }
                alphaUpdate = LAYER_STATE_FIELD(u8, render, 0x9E7);
                if (LAYER_STATE_FIELD(u8, gsgfxState, 0xBC5) != alphaUpdate) {
                    LAYER_STATE_FIELD(LayerColorUpdate, gsgfxState, 0x3B).alpha = alphaUpdate;
                    gsgfxState->dirty |= 4;
                    LAYER_STATE_FIELD(u8, gsgfxState, 0xBC5) = alphaUpdate;
                }
                setLayerDepthMode(depthEnabled, depthCompare, LAYER_STATE_FIELD(u8, render, 0x9E8));
            }
            if (LAYER_STATE_FIELD(u32, pass, 0x64) & 8) {
                setLayerDepthMode(depthEnabled, depthCompare, LAYER_STATE_FIELD(u8, render, 0x9E8));
            }
            if (LAYER_STATE_FIELD(s32, pass, 0x64) & 0x10) {
                GSgfx_GCSetAlphaCompare(LAYER_STATE_FIELD(s32, render, 0x9F4), LAYER_STATE_FIELD(u8, render, 0xA00), LAYER_STATE_FIELD(s32, render, 0x9F8), LAYER_STATE_FIELD(s32, render, 0x9FC), LAYER_STATE_FIELD(u8, render, 0xA01));
                depthBeforeTexture = LAYER_STATE_FIELD(u8, render, 0xA02);
                if (LAYER_STATE_FIELD(u8, gsgfxState, 0xBF0) != depthBeforeTexture) {
                    LAYER_STATE_FIELD(u8, gsgfxState, 0x43) = (u8) ((LAYER_STATE_FIELD(u8, gsgfxState, 0x43) & ~0x40) | ((depthBeforeTexture << 6) & 0x40));
                    gsgfxState->dirty |= 0x10;
                    LAYER_STATE_FIELD(u8, gsgfxState, 0xBF0) = depthBeforeTexture;
                }
            }
            if (LAYER_STATE_FIELD(s32, pass, 0x64) & 0x20) {
                dither = LAYER_STATE_FIELD(u8, render, 0xA04);
                if (LAYER_STATE_FIELD(u8, gsgfxState, 0xBF1) != dither) {
                    LAYER_STATE_FIELD(LayerColorUpdate, gsgfxState, 0x3B).dither = dither;
                    gsgfxState->dirty |= 4;
                    LAYER_STATE_FIELD(u8, gsgfxState, 0xBF1) = dither;
                }
            }
            pixelFlags = LAYER_STATE_FIELD(s32, pass, 0x64);
            if (pixelFlags & 0x40) {
                if (LAYER_STATE_FIELD(u8, render, 0xA37) == 1) {
                    fogType = LAYER_STATE_FIELD(s32, render, 0xA08);
                    if (fogType == 0) {
                        LAYER_STATE_FIELD(u8, render, 0xA37) = 0U;
                    }
                } else {
                    fogType = 0;
                }
                setLayerFog(fogType, LAYER_STATE_FIELD(f32, render, 0xA0C),
                            LAYER_STATE_FIELD(f32, render, 0xA10), LAYER_STATE_FIELD(f32, render, 0xA14),
                            LAYER_STATE_FIELD(f32, render, 0xA18));
                if (fogType != 0) {
                    setLayerFogColor(LAYER_STATE_FIELD(GXColor, render, 0xA1C));
                }
            } else if (pixelFlags & 0x80) {
                setLayerFogColor(LAYER_STATE_FIELD(GXColor, render, 0xA1C));
            }
            if (LAYER_STATE_FIELD(s32, pass, 0x64) & 0x100) {
                Mtx44 fogProjection = {0};
                viewport = static_cast<u8*>(GSgfxVideoGetViewport());
                if (LAYER_STATE_FIELD(s32, render, 0xE4) == 0) {
                    fogProjection[0][0] = LAYER_STATE_FIELD(float, render, 0xE8);
                    fogProjection[0][2] = LAYER_STATE_FIELD(float, render, 0xEC);
                    fogProjection[0][3] = 0.0f;
                    fogProjection[1][1] = LAYER_STATE_FIELD(float, render, 0xF0);
                    fogProjection[1][2] = LAYER_STATE_FIELD(float, render, 0xF4);
                    fogProjection[1][3] = 0.0f;
                    fogProjection[2][2] = LAYER_STATE_FIELD(float, render, 0xF8);
                    fogProjection[2][3] = LAYER_STATE_FIELD(float, render, 0xFC);
                    fogProjection[3][2] = -1.0f;
                    fogProjection[3][3] = 0.0f;
                } else {
                    fogProjection[0][0] = LAYER_STATE_FIELD(float, render, 0xE8);
                    fogProjection[0][2] = 0.0f;
                    fogProjection[0][3] = LAYER_STATE_FIELD(float, render, 0xEC);
                    fogProjection[1][1] = LAYER_STATE_FIELD(float, render, 0xF0);
                    fogProjection[1][2] = 0.0f;
                    fogProjection[1][3] = LAYER_STATE_FIELD(float, render, 0xF4);
                    fogProjection[2][2] = LAYER_STATE_FIELD(float, render, 0xF8);
                    fogProjection[2][3] = LAYER_STATE_FIELD(float, render, 0xFC);
                    fogProjection[3][2] = -1.0f;
                    fogProjection[3][3] = 0.0f;
                }
                u16 fogWidth = __OSf32tou16(LAYER_STATE_FIELD(float, viewport, 8));
                GXInitFogAdjTable(reinterpret_cast<GXFogAdjTable*>(render + 0xA20), fogWidth, fogProjection);
            }
            if (LAYER_STATE_FIELD(s32, pass, 0x64) & 0x200) {
                GSgfx_GCSetFogRangeAdj(LAYER_STATE_FIELD(u8, render, 0xA36), LAYER_STATE_FIELD(u16, render, 0xA34), render + 0xA20);
            }
            LAYER_STATE_FIELD(s32, pass, 0x64) = 0;
        }
        LAYER_STATE_FIELD(s32, pass, 0x0) = 0U;
    }
}
#pragma defer_codegen reset

}

#undef LAYER_STATE_FIELD
