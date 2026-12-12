#include <game/pxdvs/app/effects/glowPrivate.hpp>
#include <game/pxdvs/GSAPI/GSgfxM/vf.hpp>
#include <libc/string.h>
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
void tgenFunc__10GSgfxLayerFUc13GSgfxTgenFunc12GSgfxTgenSrcP5GSmtxbP5GSmtx(GSgfxLayer*,u8,s32,s32,Mtx,bool,Mtx);
void cunitChannelGen__10GSgfxLayerFUc15GSgfxCunitAlpha13GSgfxCunitSrc13GSgfxCunitSrcUlPP10GSgfxLight14GSgfxLightType16GSgfxDiffuseFunc(GSgfxLayer*,u8,s32,s32,s32,u32,void**,s32,s32);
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
glowEffect::glowEffect(){
    strength=1.0f;radius=12;alphaBlend=1;subtract=0;mode=1;count=1;
    if(texture_layer_id==-1){
        texture_layer_id=Add__16GSgfxLayerConfigFPcUlUlUl14GSgfxLayerTypebbb12GSgfxLayerID16GSgfxLayerOffset("glow effect",0,0x400,1,0,false,false,false,6,1);
        GSgfxLayer*layer=GSgfxLayerFindByID(texture_layer_id);
        if(layer)layer->SetTextureCopy((GStexture*)0xFEFEFEFE,false,0);
    }
    ++layer_reference;
}
void glowEffect::_render(GSgfxLayer *arg1, GSgfxLayerPass arg2) {
    Mtx44 projection;
    GlowMatrixFrame *temp_r3_2;
    s32 var_r8;
    u8 temp_r0;
    GlowMatrixStack *temp_r28;
    GStexture *temp_r3;
    GSgfxLayer* capture;

    if (((s32) texture_layer_id != -1) && ((s32) arg1->unk28 == 6) && (arg2 == 1) ) {
        capture=GSgfxLayerFindByID(texture_layer_id);
        if(!capture)return;
        temp_r3 = capture->GetTextureCopy();
        if (temp_r3 != 0) {
            GSmtx44Ortho(projection, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, -30000.0f);
            arg1->unkD54 = 1;
            arg1->unkD58 = projection[0][0];
            arg1->unkD5C = projection[0][3];
            arg1->unkD60 = projection[1][1];
            arg1->unkD64 = projection[1][3];
            arg1->unkD68 = projection[2][2];
            arg1->unkD6C = projection[2][3];
            temp_r28 = arg1->unk19A0;
            memcpy(temp_r28->frame->matrix, &mtxIdent, 0x30);
            temp_r3_2 = temp_r28->frame;
            temp_r3_2->flags |= 1;
            arg1->unk1684 = 0.0f;
            arg1->unk1688 = 30000.0f;
            if ((u8) arg1->unk16A7 != 0) {
                if ((u8) arg1->unk16A6 != 0) {
                    arg1->unk170C = (s32) (arg1->unk170C | 0x100);
                    arg1->unk17C4 = (s32) (arg1->unk17C4 | 0x100);
                }
                arg1->unk170C = (s32) (arg1->unk170C | 0x40);
                arg1->unk16A8 = (s32) (arg1->unk16A8 | 0x40);
                arg1->unk17C4 = (s32) (arg1->unk17C4 | 0x40);
                arg1->unk1760 = (s32) (arg1->unk1760 | 0x40);
            }
            var_r8 = 1;
            arg1->unk16AC = (s32) (arg1->unk16AC | 0x20);
            arg1->unk16A8 = (s32) (arg1->unk16A8 | 1);
            arg1->unk1764 = (s32) (arg1->unk1764 | 0x20);
            arg1->unk1760 = (s32) (arg1->unk1760 | 1);
            if ((u8) alphaBlend != 0) {
                var_r8 = 5;
            }
            if ((s32) arg1->unk1994 != 1) {
                arg1->unk1994 = 1;
                arg1->unk1990 = &arg1->records[arg1->unk1994];
            }
            arg1->unk1644 = 1;
            arg1->unk1648 = 4;
            arg1->unk164C = var_r8;
            arg1->unk1650 = 5;
            arg1->unk170C = (s32) (arg1->unk170C | 1);
            arg1->unk16A8 = (s32) (arg1->unk16A8 | 0x40);
            arg1->unk17C4 = (s32) (arg1->unk17C4 | 1);
            arg1->unk1760 = (s32) (arg1->unk1760 | 0x40);
            arg1->unk1656 = 1;
            arg1->unk1657 = 1;
            arg1->unk1658 = 0;
            arg1->unk170C = (s32) (arg1->unk170C | 4);
            arg1->unk16A8 = (s32) (arg1->unk16A8 | 0x40);
            arg1->unk17C4 = (s32) (arg1->unk17C4 | 4);
            arg1->unk1760 = (s32) (arg1->unk1760 | 0x40);
            arg1->unk1664 = 7;
            arg1->unk1670 = 0;
            arg1->unk1668 = 0;
            arg1->unk166C = 7;
            arg1->unk1671 = 0;
            arg1->unk1672 = 1;
            arg1->unk170C = (s32) (arg1->unk170C | 0x10);
            arg1->unk16A8 = (s32) (arg1->unk16A8 | 0x40);
            arg1->unk17C4 = (s32) (arg1->unk17C4 | 0x10);
            arg1->unk1760 = (s32) (arg1->unk1760 | 0x40);
            arg1->unk165C = 0;
            arg1->unk1660 = 3;
            arg1->unk170C = (s32) (arg1->unk170C | 8);
            arg1->unk16A8 = (s32) (arg1->unk16A8 | 0x40);
            arg1->unk17C4 = (s32) (arg1->unk17C4 | 8);
            arg1->unk1760 = (s32) (arg1->unk1760 | 0x40);
            arg1->unkD8C = 2;
            arg1->unk16B8 = (s32) (arg1->unk16B8 | 2);
            arg1->unk16A8 = (s32) (arg1->unk16A8 | 2);
            arg1->unk1770 = (s32) (arg1->unk1770 | 2);
            arg1->unk1760 = (s32) (arg1->unk1760 | 2);
            if ((arg1->unk1740 != temp_r3) || (arg1->unk17F8 != temp_r3) || ((u8) temp_r3->dirty != 0)) {
                arg1->unk1740 = temp_r3;
                arg1->unk173C = (s32) (arg1->unk173C | 1);
                arg1->unk17F8 = temp_r3;
                arg1->unk17F4 = (s32) (arg1->unk17F4 | 1);
            }
            arg1->unk1998 = 0x80;
            temp_r0 = mode;
            switch (temp_r0) {
            case 1:
                _renderScale(arg1);
                break;
            case 0:
            default:
                _renderOffset(arg1);
                break;
            }
            token = arg1->tokenMark();
        }
    }
}

static inline void setupGlowLayer(GSgfxLayer* layer, u8 stages) {
    layer->unk199C = GSgfxVFBuildTemp(0, 2, 0, 0, 1, 5, stages, 1, 4);
    layer->unkDB8 = 1;
    layer->unk16BC |= 1;
    layer->unk16A8 |= 4;
    layer->unk1774 |= 1;
    layer->unk1760 |= 4;
    cunitChannelGen__10GSgfxLayerFUc15GSgfxCunitAlpha13GSgfxCunitSrc13GSgfxCunitSrcUlPP10GSgfxLight14GSgfxLightType16GSgfxDiffuseFunc(layer, 0, 1, 1, 1, 0, 0, 2, 0);
    layer->unkC70 = stages;
    layer->unk16AC |= 1;
    layer->unk16A8 |= 1;
    layer->unk1764 |= 1;
    layer->unk1760 |= 1;
    layer->unkEAC = stages;
    layer->unk16CC |= 1;
    layer->unk16A8 |= 8;
    layer->unk1784 |= 1;
    layer->unk1760 |= 8;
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
    GSgfxLayer* operations;
    u8 lastStage;
    u8 subtractColor;
    u8 stage;
    u8 subtractAlpha;
    GSgfxLayer* inputs;
    GSgfxLayer* order;
    struct { s32 color, alpha; } previous;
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
        tgenFunc__10GSgfxLayerFUc13GSgfxTgenFunc12GSgfxTgenSrcP5GSmtxbP5GSmtx(layer, stageIndex, 1, texCoord + 4, 0, 0, 0);
        subtractColor = 0;
        if (((u8)subtract != 0) && ((u8)stageIndex == 3)) {
            subtractColor = 1;
        }
        colorScale = 0;
        if (subtractColor != 0) {
            colorScale = 3;
        }
        stage = (u8)stageIndex;
        stageMask = 1 << texCoord;
        operations = (GSgfxLayer*)((u8*)layer + (stage * 0x14));
        operations->unk1170 = 0;
        lastStage = stage == 3;
        operations->unk1174 = 0;
        operations->unk1178 = colorScale;
        operations->unk117C = lastStage;
        operations->unk1180 = 0;
        layer->unk16DC |= stageMask;
        layer->unk16A8 |= 8;
        layer->unk1794 |= stageMask;
        layer->unk1760 |= 8;
        subtractAlpha = 0;
        if (((u8)subtract != 0) && (stage == 3)) {
            subtractAlpha = 1;
        }
        alphaScale = 0;
        if (subtractAlpha != 0) {
            alphaScale = 3;
        }
        operations->unk12B0 = 0;
        inputs = (GSgfxLayer*)((u8*)layer + (stage * 0x10));
        operations->unk12B4 = 0;
        operations->unk12B8 = alphaScale;
        operations->unk12BC = lastStage;
        operations->unk12C0 = 0;
        layer->unk16E0 |= stageMask;
        layer->unk16A8 |= 8;
        layer->unk1798 |= stageMask;
        layer->unk1760 |= 8;
        inputs->unkF70 = 8;
        inputs->unkF74 = 0xF;
        inputs->unkF78 = 0xF;
        previous.color = 0xF;
        if (stageIndex != 0) {
            previous.color = 0;
        }
        inputs->unkF7C = previous.color;
        layer->unk16D4 |= stageMask;
        layer->unk16A8 |= 8;
        layer->unk178C |= stageMask;
        layer->unk1760 |= 8;
        inputs->unk1070 = 7;
        inputs->unk1074 = 5;
        inputs->unk1078 = 4;
        previous.alpha = 7;
        if (stageIndex != 0) {
            previous.alpha = 0;
        }
        inputs->unk107C = previous.alpha;
        layer->unk16D8 |= stageMask;
        layer->unk16A8 |= 8;
        layer->unk1790 |= stageMask;
        layer->unk1760 |= 8;
        order = (GSgfxLayer*)((u8*)layer + (stage * 0xC));
        order->unkEB0 = (s32)texCoord;
        order->unkEB4 = 0;
        order->unkEB8 = 4;
        layer->unk16D0 |= stageMask;
        layer->unk16A8 |= 8;
        layer->unk1788 |= stageMask;
        layer->unk1760 |= 8;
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
    f32 dx;
    s32 stageMask;
    s32 alphaScale;
    s32 colorScale;
    GSgfxLayer* operations;
    u8 lastStage;
    u8 subtractColor;
    u8 stage;
    u8 subtractAlpha;
    GSgfxLayer* inputs;
    GSgfxLayer* order;
    struct { s32 color, alpha; } previous;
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
        tgenFunc__10GSgfxLayerFUc13GSgfxTgenFunc12GSgfxTgenSrcP5GSmtxbP5GSmtx(layer, stageIndex, 1, texCoord + 4, 0, 0, 0);
        subtractColor = 0;
        if (((u8)subtract != 0) && ((u8)stageIndex == 1)) {
            subtractColor = 1;
        }
        colorScale = 0;
        if (subtractColor != 0) {
            colorScale = 3;
        }
        stage = (u8)stageIndex;
        stageMask = 1 << texCoord;
        operations = (GSgfxLayer*)((u8*)layer + (stage * 0x14));
        operations->unk1170 = 0;
        lastStage = stage == 1;
        operations->unk1174 = 0;
        operations->unk1178 = colorScale;
        operations->unk117C = lastStage;
        operations->unk1180 = 0;
        layer->unk16DC |= stageMask;
        layer->unk16A8 |= 8;
        layer->unk1794 |= stageMask;
        layer->unk1760 |= 8;
        subtractAlpha = 0;
        if (((u8)subtract != 0) && (stage == 1)) {
            subtractAlpha = 1;
        }
        alphaScale = 0;
        if (subtractAlpha != 0) {
            alphaScale = 3;
        }
        operations->unk12B0 = 0;
        inputs = (GSgfxLayer*)((u8*)layer + (stage * 0x10));
        operations->unk12B4 = 0;
        operations->unk12B8 = alphaScale;
        operations->unk12BC = lastStage;
        operations->unk12C0 = 0;
        layer->unk16E0 |= stageMask;
        layer->unk16A8 |= 8;
        layer->unk1798 |= stageMask;
        layer->unk1760 |= 8;
        inputs->unkF70 = 8;
        inputs->unkF74 = 0xF;
        inputs->unkF78 = 0xF;
        previous.color = 0xF;
        if (stageIndex != 0) {
            previous.color = 0;
        }
        inputs->unkF7C = previous.color;
        layer->unk16D4 |= stageMask;
        layer->unk16A8 |= 8;
        layer->unk178C |= stageMask;
        layer->unk1760 |= 8;
        inputs->unk1070 = 7;
        inputs->unk1074 = 5;
        inputs->unk1078 = 4;
        previous.alpha = 7;
        if (stageIndex != 0) {
            previous.alpha = 0;
        }
        inputs->unk107C = previous.alpha;
        layer->unk16D8 |= stageMask;
        layer->unk16A8 |= 8;
        layer->unk1790 |= stageMask;
        layer->unk1760 |= 8;
        order = (GSgfxLayer*)((u8*)layer + (stage * 0xC));
        order->unkEB0 = (s32)texCoord;
        order->unkEB4 = 0;
        order->unkEB8 = 4;
        layer->unk16D0 |= stageMask;
        layer->unk16A8 |= 8;
        layer->unk1788 |= stageMask;
        layer->unk1760 |= 8;
    }

    layer->beginSurface((count * 8) & 0xFFF8);
    for (index = 0; (u8)index < count * 2; ++index) {
        sample = (u8)index + 1;
        xSample = sample;
        dx = 0.0015625f * (radiusStep * __OSu8tof32(&xSample));
        ySample = sample;
        dy = 0.0020833334f * (radiusStep * __OSu8tof32(&ySample));
        alpha = glowAlpha(255.0f * (strength * weights[(u8)index]) + 0.5f);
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

