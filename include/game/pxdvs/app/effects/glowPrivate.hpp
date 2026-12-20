#ifndef GLOW_PRIVATE_HPP
#define GLOW_PRIVATE_HPP
#include <global.h>
#include <dolphin/mtx.h>
#include <libc/stddef.h>
#include <game/pxdvs/GSAPI/GStexture/GStexture.hpp>
#include <game/pxdvs/GSAPI/GSgfxM/c_interface.hpp>

struct GSgfxVF;
struct GSgfxLight;
enum GSgfxTgenFunc { GlowMatrix2x4 = GX_TG_MTX2x4 };
enum GSgfxTgenSrc { GlowTexCoord0 = GX_TG_TEX0 };
enum GSgfxCunitAlpha { GlowAlphaChannel = 1 };
enum GSgfxCunitSrc { GlowVertexColor = GX_SRC_VTX };
enum GSgfxLightType { GlowNoAttenuation = GX_AF_NONE };
enum GSgfxDiffuseFunc { GlowNoDiffuse = GX_DF_NONE };

struct GlowOperation {
    s32 op;
    s32 bias;
    s32 scale;
    u8 clamp;
    u8 pad[3];
    s32 output;
};

struct GlowStageOrder {
    s32 texCoord;
    s32 texture;
    s32 channel;
};

enum GSgfxLayerPass { GlowFirstPass, GlowSecondPass };

class GSgfxLayer {
public:
    u8 pad0[0x28];
    s32 id;
    u8 pad2C[0xC44];
    u8 texGenCount;
    u8 padC71[0xE3];
    s32 projectionType;
    f32 projectionScaleX;
    f32 projectionOffsetX;
    f32 projectionScaleY;
    f32 projectionOffsetY;
    f32 projectionScaleZ;
    f32 projectionOffsetZ;
    u8 padD70[0x1C];
    s32 cullMode;
    u8 padD90[0x28];
    u8 channelCount;
    u8 padDB9[0xF3];
    u8 stageCount;
    u8 padEAD[0x3];
    GlowStageOrder orders[16];
    s32 colorArguments[16][4];
    s32 alphaArguments[16][4];
    GlowOperation colorOperations[16];
    GlowOperation alphaOperations[16];
    u8 pad13F0[0x254];
    s32 blendMode;
    s32 blendSource;
    s32 blendDestination;
    s32 logicOperation;
    u8 pad1654[0x2];
    u8 colorUpdate;
    u8 alphaUpdate;
    u8 depthBeforeTexture;
    u8 pad1659[0x3];
    u8 depthEnable;
    u8 pad165D[0x3];
    s32 depthCompare;
    s32 alphaCompare0;
    s32 alphaCombine;
    s32 alphaCompare1;
    u8 alphaReference0;
    u8 alphaReference1;
    u8 alphaDisabled;
    u8 pad1673[0x11];
    f32 fogNear;
    f32 fogFar;
    u8 pad168C[0x1A];
    u8 fogRangeEnabled;
    u8 fogEnabled;
    s32 dirty;
    s32 generalDirty;
    u8 pad16B0[0x8];
    s32 cullDirty;
    s32 channelDirty;
    u8 pad16C0[0xC];
    s32 stageCountDirty;
    s32 orderDirty;
    s32 colorArgumentDirty;
    s32 alphaArgumentDirty;
    s32 colorOperationDirty;
    s32 alphaOperationDirty;
    u8 pad16E4[0x28];
    s32 pixelDirty;
    u8 pad1710[0x2C];
    s32 textureDirty;
    GStexture* textures[8];
    s32 savedDirty;
    s32 savedGeneralDirty;
    u8 pad1768[0x8];
    s32 savedCullDirty;
    s32 savedChannelDirty;
    u8 pad1778[0xC];
    s32 savedStageCountDirty;
    s32 savedOrderDirty;
    s32 savedColorArgumentDirty;
    s32 savedAlphaArgumentDirty;
    s32 savedColorOperationDirty;
    s32 savedAlphaOperationDirty;
    u8 pad179C[0x28];
    s32 savedPixelDirty;
    u8 pad17C8[0x2C];
    s32 savedTextureDirty;
    GStexture* savedTextures[8];
    BlendRecord blendRecords[2];
    BlendRecord* currentBlend;
    s32 blendIndex;
    s32 primitiveType;
    GSgfxVF* vertexFormat;
    GSgfxMatrixStack* matrixStack;

    GStexture* GetTextureCopy();
    void SetTextureCopy(GStexture*, bool, u8*);
    u16 tokenMark();
    void beginSurface(u16);
    void endSurface();
    void tgenFunc(u8, GSgfxTgenFunc, GSgfxTgenSrc, GSmtx*, bool, GSmtx*);
    void cunitChannelGen(u8, GSgfxCunitAlpha, GSgfxCunitSrc, GSgfxCunitSrc, u32, GSgfxLight**,
                         GSgfxLightType, GSgfxDiffuseFunc);
};
typedef char GlowOrderOffset[offsetof(GSgfxLayer, orders) == 0xEB0 ? 1 : -1];
typedef char GlowArgumentsOffset[offsetof(GSgfxLayer, colorArguments) == 0xF70 ? 1 : -1];
typedef char GlowOperationsOffset[offsetof(GSgfxLayer, colorOperations) == 0x1170 ? 1 : -1];

struct GSeffectBase{u32 field0,field4;};
class GSeffect:public GSeffectBase{public:GSeffect();virtual bool _start();virtual void _stop();virtual bool _update(f32);virtual void _render(GSgfxLayer*,GSgfxLayerPass);virtual void _fastRender();virtual ~GSeffect();void Stop();};
class glowEffect:public GSeffect{public:
f32 strength;u8 radius,alphaBlend,subtract,mode,count;
static s32 texture_layer_id;static u16 token;static u8 layer_reference;
glowEffect();virtual ~glowEffect();virtual void _render(GSgfxLayer*,GSgfxLayerPass);void _renderOffset(GSgfxLayer*);void _renderScale(GSgfxLayer*);
};
typedef char GlowStrengthOffset[offsetof(glowEffect,strength)==0xC?1:-1];
typedef char GlowMatrixOffset[offsetof(GSgfxLayer,matrixStack)==0x19A0?1:-1];
#endif
