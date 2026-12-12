#include <game/pxdvs/app/effects/glowPrivate.hpp>
#include <game/pxdvs/GSAPI/GSgfxM/vf.hpp>
#include <libc/string.h>
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/os/OSFastCast.h>
void operator delete(void*);
s32 glowEffect::texture_layer_id=-1;
u16 glowEffect::token;
u8 glowEffect::layer_reference;
extern "C" {
GSgfxLayer* GSgfxLayerFindByID(s32);
void GSgfxTokenWaitForClear(u16);
void GSmtx44Ortho(Mtx44,f32,f32,f32,f32,f32,f32);
extern Mtx mtxIdent;
s32 Add__16GSgfxLayerConfigFPcUlUlUl14GSgfxLayerTypebbb12GSgfxLayerID16GSgfxLayerOffset(char*,u32,u32,u32,s32,bool,bool,bool,s32,s32);
void Remove__16GSgfxLayerConfigF12GSgfxLayerID(s32);
}
static inline u8 glowAlpha(f32 value){return __OSf32tou8(value);}
glowEffect::~glowEffect(){
    Stop();
    if(layer_reference && --layer_reference==0){
        GSgfxLayer*layer=GSgfxLayerFindByID(texture_layer_id);
        if(token){GSgfxTokenWaitForClear(token);token=0;}
        if(layer)layer->SetTextureCopy(0,false,0);
        Remove__16GSgfxLayerConfigF12GSgfxLayerID(texture_layer_id);
        texture_layer_id=-1;
    }
}

void glowEffect::_render(GSgfxLayer* layer, GSgfxLayerPass pass) {
    Mtx44 projection;
    GSgfxMatrixStack::Entry* entry;
    s32 destinationFactor;
    u8 renderMode;
    GSgfxMatrixStack* stack;
    GStexture* texture;
    GSgfxLayer* capture;

    if (texture_layer_id != -1 && layer->id == 6 && pass == GlowSecondPass) {
        capture = GSgfxLayerFindByID(texture_layer_id);
        if (!capture) return;
        texture = capture->GetTextureCopy();
        if (texture != 0) {
            GSmtx44Ortho(projection, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, -30000.0f);
            layer->projectionType = GX_ORTHOGRAPHIC;
            layer->projectionScaleX = projection[0][0];
            layer->projectionOffsetX = projection[0][3];
            layer->projectionScaleY = projection[1][1];
            layer->projectionOffsetY = projection[1][3];
            layer->projectionScaleZ = projection[2][2];
            layer->projectionOffsetZ = projection[2][3];
            stack = layer->matrixStack;
            memcpy(stack->current->matrix, &mtxIdent, sizeof(Mtx));
            entry = stack->current;
            entry->flags |= 1;
            layer->fogNear = 0.0f;
            layer->fogFar = 30000.0f;
            if ((u8) layer->fogEnabled != 0) {
                if ((u8) layer->fogRangeEnabled != 0) {
                    layer->pixelDirty |= 0x100;
                    layer->savedPixelDirty |= 0x100;
                }
                layer->pixelDirty |= 0x40;
                layer->dirty |= 0x40;
                layer->savedPixelDirty |= 0x40;
                layer->savedDirty |= 0x40;
            }
            destinationFactor = GX_BL_ONE;
            layer->generalDirty |= 0x20;
            layer->dirty |= 1;
            layer->savedGeneralDirty |= 0x20;
            layer->savedDirty |= 1;
            if ((u8) alphaBlend != 0) {
                destinationFactor = GX_BL_INVSRCALPHA;
            }
            if ((s32) layer->blendIndex != 1) {
                layer->blendIndex = 1;
                layer->currentBlend = &layer->blendRecords[layer->blendIndex];
            }
            layer->blendMode = GX_BM_BLEND;
            layer->blendSource = GX_BL_SRCALPHA;
            layer->blendDestination = destinationFactor;
            layer->logicOperation = GX_LO_NOOP;
            layer->pixelDirty |= 1;
            layer->dirty |= 0x40;
            layer->savedPixelDirty |= 1;
            layer->savedDirty |= 0x40;
            layer->colorUpdate = 1;
            layer->alphaUpdate = 1;
            layer->depthBeforeTexture = 0;
            layer->pixelDirty |= 4;
            layer->dirty |= 0x40;
            layer->savedPixelDirty |= 4;
            layer->savedDirty |= 0x40;
            layer->alphaCompare0 = GX_ALWAYS;
            layer->alphaReference0 = 0;
            layer->alphaCombine = GX_AOP_AND;
            layer->alphaCompare1 = GX_ALWAYS;
            layer->alphaReference1 = 0;
            layer->alphaDisabled = 1;
            layer->pixelDirty |= 0x10;
            layer->dirty |= 0x40;
            layer->savedPixelDirty |= 0x10;
            layer->savedDirty |= 0x40;
            layer->depthEnable = 0;
            layer->depthCompare = GX_LEQUAL;
            layer->pixelDirty |= 8;
            layer->dirty |= 0x40;
            layer->savedPixelDirty |= 8;
            layer->savedDirty |= 0x40;
            layer->cullMode = GX_CULL_BACK;
            layer->cullDirty |= 2;
            layer->dirty |= 2;
            layer->savedCullDirty |= 2;
            layer->savedDirty |= 2;
            if ((layer->textures[0] != texture) || (layer->savedTextures[0] != texture) || ((u8) texture->dirty != 0)) {
                layer->textures[0] = texture;
                layer->textureDirty |= 1;
                layer->savedTextures[0] = texture;
                layer->savedTextureDirty |= 1;
            }
            layer->primitiveType = GX_QUADS;
            renderMode = mode;
            switch (renderMode) {
            case 1:
                _renderScale(layer);
                break;
            case 0:
            default:
                _renderOffset(layer);
                break;
            }
            token = layer->tokenMark();
        }
    }
}

static inline void setupGlowLayer(GSgfxLayer* layer, u8 stages) {
    layer->vertexFormat = GSgfxVFBuildTemp(0, 2, 0, 0, 1, 5, stages, 1, 4);
    layer->channelCount = 1;
    layer->channelDirty |= 1;
    layer->dirty |= 4;
    layer->savedChannelDirty |= 1;
    layer->savedDirty |= 4;
    layer->cunitChannelGen(0, GlowAlphaChannel, GlowVertexColor, GlowVertexColor, 0, 0,
                           GlowNoAttenuation, GlowNoDiffuse);
    layer->texGenCount = stages;
    layer->generalDirty |= 1;
    layer->dirty |= 1;
    layer->savedGeneralDirty |= 1;
    layer->savedDirty |= 1;
    layer->stageCount = stages;
    layer->stageCountDirty |= 1;
    layer->dirty |= 8;
    layer->savedStageCountDirty |= 1;
    layer->savedDirty |= 8;
}

void glowEffect::_renderOffset(GSgfxLayer* layer) {
    f32 weights[2];
    weights[0] = 0.24197073f;
    weights[1] = 0.053990968f;
    u8 alpha, diagonalAlpha;
    u8 radiusByte;
    u8 xSample;
    u8 ySample;
    u8 diagonalSample;
    f32 radiusValue;
    f32 radiusStep;
    f32 diagonalY;
    f32 dy;
    f32 dx;
    s32 stageMask;
    s32 alphaScale;
    s32 colorScale;
    u8* operations;
    u8 lastStage;
    u8 subtractColor;
    u8 stage;
    u8 subtractAlpha;
    u8* inputs;
    s8 sample;
    u32 texCoord;
    u8 samples;
    u32 outer;
    u8 inner;
    u8 stageIndex;

    radiusByte = radius;
    radiusValue = __OSu8tof32(&radiusByte);
    radiusStep = 0.25f * radiusValue;
    setupGlowLayer(layer, 4);

    for (stageIndex = 0; stageIndex < 4U; ++stageIndex) {
        texCoord = stageIndex;
        layer->tgenFunc(stageIndex, GlowMatrix2x4, static_cast<GSgfxTgenSrc>(texCoord + GlowTexCoord0),
                        0, false, 0);
        subtractColor = 0;
        if (((u8)subtract != 0) && ((u8)stageIndex == 3)) {
            subtractColor = 1;
        }
        colorScale = GX_CS_SCALE_1;
        if (subtractColor != 0) {
            colorScale = GX_CS_DIVIDE_2;
        }
        stage = (u8)stageIndex;
        // MWCC shares the stage stride across the color and alpha tables.
        operations = reinterpret_cast<u8*>(layer) + stage * sizeof(layer->colorOperations[0]);
        GlowOperation* colorOperations =
            reinterpret_cast<GlowOperation*>(operations + offsetof(GSgfxLayer, colorOperations));
        colorOperations->op = GX_TEV_ADD;
        lastStage = stage == 3;
        colorOperations->bias = GX_TB_ZERO;
        colorOperations->scale = colorScale;
        colorOperations->clamp = lastStage;
        colorOperations->output = GX_TEVPREV;
        stageMask = 1 << texCoord;
        layer->colorOperationDirty |= stageMask;
        layer->dirty |= 8;
        layer->savedColorOperationDirty |= stageMask;
        layer->savedDirty |= 8;
        subtractAlpha = 0;
        if (((u8)subtract != 0) && (stage == 3)) {
            subtractAlpha = 1;
        }
        alphaScale = GX_CS_SCALE_1;
        if (subtractAlpha != 0) {
            alphaScale = GX_CS_DIVIDE_2;
        }
        GlowOperation* alphaOperations =
            reinterpret_cast<GlowOperation*>(operations + offsetof(GSgfxLayer, alphaOperations));
        alphaOperations->op = GX_TEV_ADD;
        inputs = reinterpret_cast<u8*>(layer) + stage * sizeof(layer->colorArguments[0]);
        alphaOperations->bias = GX_TB_ZERO;
        alphaOperations->scale = alphaScale;
        alphaOperations->clamp = lastStage;
        alphaOperations->output = GX_TEVPREV;
        layer->alphaOperationDirty |= stageMask;
        layer->dirty |= 8;
        layer->savedAlphaOperationDirty |= stageMask;
        layer->savedDirty |= 8;
        s32* colorArguments = reinterpret_cast<s32*>(inputs + offsetof(GSgfxLayer, colorArguments));
        colorArguments[0] = GX_CC_TEXC;
        colorArguments[1] = GX_CC_ZERO;
        colorArguments[2] = GX_CC_ZERO;
        colorArguments[3] = stageIndex != 0 ? GX_CC_CPREV : GX_CC_ZERO;
        layer->colorArgumentDirty |= stageMask;
        layer->dirty |= 8;
        layer->savedColorArgumentDirty |= stageMask;
        layer->savedDirty |= 8;
        s32* alphaArguments = reinterpret_cast<s32*>(inputs + offsetof(GSgfxLayer, alphaArguments));
        alphaArguments[0] = GX_CA_ZERO;
        alphaArguments[1] = GX_CA_RASA;
        alphaArguments[2] = GX_CA_TEXA;
        alphaArguments[3] = stageIndex != 0 ? GX_CA_APREV : GX_CA_ZERO;
        layer->alphaArgumentDirty |= stageMask;
        layer->dirty |= 8;
        layer->savedAlphaArgumentDirty |= stageMask;
        layer->savedDirty |= 8;
        layer->orders[stage].texCoord = (s32)texCoord;
        layer->orders[stage].texture = GX_TEXMAP0;
        layer->orders[stage].channel = GX_COLOR0A0;
        layer->orderDirty |= stageMask;
        layer->dirty |= 8;
        layer->savedOrderDirty |= stageMask;
        layer->savedDirty |= 8;
    }

    samples = count;
    s32 vertices = samples * 4;
    layer->beginSurface((u16)(vertices * (samples + 1)));
    register f32 zero = 0.0f, one = 1.0f;
    for (outer = 0; (u8)outer < count; ++outer) {
        sample = (u8)outer + 1;
        xSample = sample;
        dx = 0.0015625f * (radiusStep * __OSu8tof32(&xSample));
        ySample = sample;
        dy = 0.0020833334f * (radiusStep * __OSu8tof32(&ySample));
        alpha = glowAlpha(0.25f * (255.0f * (strength * weights[(u8)outer])) + 0.5f);
        GXPosition2s16(0, 0);
        GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
        GXTexCoord2f32(-dx, zero);
        GXTexCoord2f32(zero, -dy);
        GXTexCoord2f32(dx, zero);
        GXTexCoord2f32(zero, dy);
        GXPosition2s16(0x280, 0);
        GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
        GXTexCoord2f32(1.0f - dx, zero);
        GXTexCoord2f32(one, -dy);
        GXTexCoord2f32(1.0f + dx, zero);
        GXTexCoord2f32(one, dy);
        GXPosition2s16(0x280, 0x1E0);
        GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
        GXTexCoord2f32(1.0f - dx, one);
        GXTexCoord2f32(one, 1.0f - dy);
        GXTexCoord2f32(1.0f + dx, one);
        GXTexCoord2f32(one, 1.0f + dy);
        GXPosition2s16(0, 0x1E0);
        GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
        GXTexCoord2f32(-dx, one);
        GXTexCoord2f32(zero, 1.0f - dy);
        GXTexCoord2f32(dx, one);
        GXTexCoord2f32(zero, 1.0f + dy);

        for (inner = 0; inner < count; ++inner) {
            diagonalAlpha = glowAlpha(0.25f * (255.0f * ((strength * weights[(u8)outer]) * weights[inner])) + 0.5f);
            diagonalSample = inner + 1;
            diagonalY = 0.0020833334f * (radiusStep * __OSu8tof32(&diagonalSample));
            GXPosition2s16(0, 0);
            GXColor4u8(0xFF, 0xFF, 0xFF, diagonalAlpha);
            GXTexCoord2f32(-dx, -diagonalY);
            GXTexCoord2f32(-dx, diagonalY);
            GXTexCoord2f32(dx, -diagonalY);
            GXTexCoord2f32(dx, diagonalY);
            GXPosition2s16(0x280, 0);
            GXColor4u8(0xFF, 0xFF, 0xFF, diagonalAlpha);
            GXTexCoord2f32(1.0f - dx, -diagonalY);
            GXTexCoord2f32(1.0f - dx, diagonalY);
            GXTexCoord2f32(1.0f + dx, -diagonalY);
            GXTexCoord2f32(1.0f + dx, diagonalY);
            GXPosition2s16(0x280, 0x1E0);
            GXColor4u8(0xFF, 0xFF, 0xFF, diagonalAlpha);
            GXTexCoord2f32(1.0f - dx, 1.0f - diagonalY);
            GXTexCoord2f32(1.0f - dx, 1.0f + diagonalY);
            GXTexCoord2f32(1.0f + dx, 1.0f - diagonalY);
            GXTexCoord2f32(1.0f + dx, 1.0f + diagonalY);
            GXPosition2s16(0, 0x1E0);
            GXColor4u8(0xFF, 0xFF, 0xFF, diagonalAlpha);
            GXTexCoord2f32(-dx, 1.0f - diagonalY);
            GXTexCoord2f32(-dx, 1.0f + diagonalY);
            GXTexCoord2f32(dx, 1.0f - diagonalY);
            GXTexCoord2f32(dx, 1.0f + diagonalY);
        }
    }

    layer->endSurface();
}

void glowEffect::_renderScale(GSgfxLayer* layer) {
    f32 weights[4];
    u8 alpha;
    u8 radiusByte;
    u8 xSample;
    u8 ySample;
    f32 radiusValue;
    f32 radiusStep;
    f32 dy;
    f32 opacity;
    f32 dx;
    s32 stageMask;
    s32 alphaScale;
    s32 colorScale;
    u8* operations;
    u8 lastStage;
    u8 subtractColor;
    u8 stage;
    u8 subtractAlpha;
    u8* inputs;
    s8 sample;
    u32 texCoord;
    u8 stageIndex;
    u32 index;

    weights[0] = 0.17603268f;
    weights[1] = 0.12098537f;
    weights[2] = 0.0647588f;
    weights[3] = 0.026995484f;
    radiusByte = radius;
    radiusValue = __OSu8tof32(&radiusByte);
    radiusStep = 0.25f * radiusValue;
    setupGlowLayer(layer, 2);

    for (stageIndex = 0; stageIndex < 2U; ++stageIndex) {
        texCoord = stageIndex;
        layer->tgenFunc(stageIndex, GlowMatrix2x4, static_cast<GSgfxTgenSrc>(texCoord + GlowTexCoord0),
                        0, false, 0);
        subtractColor = 0;
        if (((u8)subtract != 0) && ((u8)stageIndex == 1)) {
            subtractColor = 1;
        }
        colorScale = GX_CS_SCALE_1;
        if (subtractColor != 0) {
            colorScale = GX_CS_DIVIDE_2;
        }
        stage = (u8)stageIndex;
        // MWCC shares the stage stride across the color and alpha tables.
        operations = reinterpret_cast<u8*>(layer) + stage * sizeof(layer->colorOperations[0]);
        GlowOperation* colorOperations =
            reinterpret_cast<GlowOperation*>(operations + offsetof(GSgfxLayer, colorOperations));
        colorOperations->op = GX_TEV_ADD;
        lastStage = stage == 1;
        colorOperations->bias = GX_TB_ZERO;
        colorOperations->scale = colorScale;
        colorOperations->clamp = lastStage;
        colorOperations->output = GX_TEVPREV;
        stageMask = 1 << texCoord;
        layer->colorOperationDirty |= stageMask;
        layer->dirty |= 8;
        layer->savedColorOperationDirty |= stageMask;
        layer->savedDirty |= 8;
        subtractAlpha = 0;
        if (((u8)subtract != 0) && (stage == 1)) {
            subtractAlpha = 1;
        }
        alphaScale = GX_CS_SCALE_1;
        if (subtractAlpha != 0) {
            alphaScale = GX_CS_DIVIDE_2;
        }
        GlowOperation* alphaOperations =
            reinterpret_cast<GlowOperation*>(operations + offsetof(GSgfxLayer, alphaOperations));
        alphaOperations->op = GX_TEV_ADD;
        inputs = reinterpret_cast<u8*>(layer) + stage * sizeof(layer->colorArguments[0]);
        alphaOperations->bias = GX_TB_ZERO;
        alphaOperations->scale = alphaScale;
        alphaOperations->clamp = lastStage;
        alphaOperations->output = GX_TEVPREV;
        layer->alphaOperationDirty |= stageMask;
        layer->dirty |= 8;
        layer->savedAlphaOperationDirty |= stageMask;
        layer->savedDirty |= 8;
        s32* colorArguments = reinterpret_cast<s32*>(inputs + offsetof(GSgfxLayer, colorArguments));
        colorArguments[0] = GX_CC_TEXC;
        colorArguments[1] = GX_CC_ZERO;
        colorArguments[2] = GX_CC_ZERO;
        colorArguments[3] = stageIndex != 0 ? GX_CC_CPREV : GX_CC_ZERO;
        layer->colorArgumentDirty |= stageMask;
        layer->dirty |= 8;
        layer->savedColorArgumentDirty |= stageMask;
        layer->savedDirty |= 8;
        s32* alphaArguments = reinterpret_cast<s32*>(inputs + offsetof(GSgfxLayer, alphaArguments));
        alphaArguments[0] = GX_CA_ZERO;
        alphaArguments[1] = GX_CA_RASA;
        alphaArguments[2] = GX_CA_TEXA;
        alphaArguments[3] = stageIndex != 0 ? GX_CA_APREV : GX_CA_ZERO;
        layer->alphaArgumentDirty |= stageMask;
        layer->dirty |= 8;
        layer->savedAlphaArgumentDirty |= stageMask;
        layer->savedDirty |= 8;
        layer->orders[stage].texCoord = (s32)texCoord;
        layer->orders[stage].texture = GX_TEXMAP0;
        layer->orders[stage].channel = GX_COLOR0A0;
        layer->orderDirty |= stageMask;
        layer->dirty |= 8;
        layer->savedOrderDirty |= stageMask;
        layer->savedDirty |= 8;
    }

    layer->beginSurface((count * 8) & 0xFFF8);
    for (index = 0; (u8)index < count * 2; ++index) {
        sample = (u8)index + 1;
        xSample = sample;
        dx = 0.0015625f * (radiusStep * __OSu8tof32(&xSample));
        ySample = sample;
        dy = 0.0020833334f * (radiusStep * __OSu8tof32(&ySample));
        opacity = 255.0f * (strength * weights[(u8)index]) + 0.5f;
        alpha = glowAlpha(opacity);
        GXPosition2s16(0, 0);
        GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
        GXTexCoord2f32(-dx, -dy);
        GXTexCoord2f32(dx, dy);
        GXPosition2s16(0x280, 0);
        GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
        GXTexCoord2f32(1.0f + dx, -dy);
        GXTexCoord2f32(1.0f - dx, dy);
        GXPosition2s16(0x280, 0x1E0);
        GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
        GXTexCoord2f32(1.0f + dx, 1.0f + dy);
        GXTexCoord2f32(1.0f - dx, 1.0f - dy);
        GXPosition2s16(0, 0x1E0);
        GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
        GXTexCoord2f32(-dx, 1.0f + dy);
        GXTexCoord2f32(dx, 1.0f - dy);
    }
    layer->endSurface();
}

glowEffect::glowEffect(){
    strength=1.0f;radius=12;alphaBlend=1;subtract=0;mode=1;count=1;
    if(texture_layer_id==-1){
        texture_layer_id=Add__16GSgfxLayerConfigFPcUlUlUl14GSgfxLayerTypebbb12GSgfxLayerID16GSgfxLayerOffset("glow effect",0,0x400,1,0,false,false,false,6,1);
        GSgfxLayer*layer=GSgfxLayerFindByID(texture_layer_id);
        if(layer)layer->SetTextureCopy((GStexture*)0xFEFEFEFE,false,0);
    }
    ++layer_reference;
}
