#include <game/pxdvs/GSAPI/GSparticle/peParticleStripPrivate.hpp>
#include <dolphin/os/OSFastCast.h>
#include <dolphin/gx/GXEnum.h>
#include <game/pxdvs/GSAPI/GSmath/GSvec2.hpp>

struct StripVertexPair {
    Vec positions[2];
    u32 color;
    GSvec2 texCoords[2];
};

struct ExtendedStripVertexPair {
    StripVertexPair pair;
    u32 secondColor;
};

static inline u32 &layerWord(u32 offset) {return *(u32*)((u8*)g_current_layer+offset);}
static inline u8 byte(f32 value) {if(value<0)return 0;if(value>255)return 255;return (u8)value;}
static inline s16 shortValue(f32 value) {if(value<-32768)return -32768;if(value>32767)return 32767;return (s16)value;}
static inline f32 spline(PeSpline *s,f32 t) {if(!s||!(s->flags&3))return 1;f32 d=s->time-t;if(d<0)d=-d;return d<=0.00001f?s->value:peSplineGetValue(s,t);}
static inline f32 stripU16ToFloat(u16 value) {
    return __OSu16tof32(&value);
}

void peParticleStripContainer::RearrangeIndices()
{
    if (!active)
        return;

    u16 *indices;
    peParticleStripNode *node;
    u16 renderIndex;
    u16 displayIndex;
    u16 corner;
    u16 index;
    StripVertexPair *data;
    bool flip;
    u8 renderStride;
    f32 step;
    u32 flags;
    bool reverse;
    _peEmitter *emitterData;
    u8 displayWords;
    u8 renderWords;
    bool extended;
    u8 *buffer;
    GSgfxDL *displayList;


    displayIndex = 0;
    index = 0;
    flags = definition->flags;
    extended = (flags & 0x40000) != 0;
    if (count < 2)
        return;
    emitterData = owner->emitter;
    if (flags & 0x10000)
        step = 1.0f / stripU16ToFloat(count - 1);
    else
        step = emitterData->emissionTimeStep;
    flip = (flags & 0x8000) != 0;
    reverse = (flags & 0x20000) != 0;
    if (extended) {
        renderWords = (sizeof(StripVertexPair) / sizeof(u32)) + 1;
        displayWords = 2 * 4;
        renderStride = sizeof(ExtendedStripVertexPair);
    } else {
        renderWords = (sizeof(StripVertexPair) / sizeof(u32));
        displayWords = 2 * 3;
        renderStride = sizeof(StripVertexPair);
    }
    buffer = renderData[swapIndex];
    displayList = &displayLists[swapIndex];
    node = (peParticleStripNode *)nodes;

    for (; node; node = (peParticleStripNode *)node->next) {
        data = (StripVertexPair *)(buffer + node->index * renderStride);
        node->sortIndex = displayIndex;
        renderIndex = node->index * renderWords;
        indices = (u16 *)displayList->VertexData(0);
        indices += displayIndex;
        for (corner = 0; corner < 2; ++corner) {
            *indices++ = renderIndex + corner * 3;
            *indices++ = renderIndex;
            if (extended)
                *indices++ = renderIndex;
            *indices++ = renderIndex + corner * 2;
        }

        f32 position;
        if (reverse)
            position = stripU16ToFloat(count - index - 1);
        else
            position = stripU16ToFloat(index);
        if (flip)
            data->texCoords[0].x = data->texCoords[1].x = 1.0f - position * step;
        else
            data->texCoords[0].x = data->texCoords[1].x = position * step;
        data->texCoords[0].y = definition->v0;
        data->texCoords[1].y = definition->v1;
        displayIndex += displayWords;
        ++index;
    }
    displayList->Invalidate();
}

static inline void invalidate(peParticleStripNode *node,GSgfxDL *list,u32 flags) {
 u8 extended=(flags>>18)&1;u16 *indices=(u16*)((list->flags&1)?list->data+3:0);indices+=node->sortIndex;u16 count=2;
 while(count--){indices[0]=0xffff;indices[1]=0xffff;indices[2]=0xffff;indices+=3;if(extended)*indices++=0xffff;}list->flags|=2;
}
void peParticleStripContainer::Stop() {
 if(active){PreUpdate();active=0;u32 flags=definition->flags;
  if(flags&0x400000)SetLayerVisibility((GSgfxLayerID)1,false);if(flags&0x800000)SetLayerVisibility((GSgfxLayerID)3,false);if(flags&0x1000000)SetLayerVisibility((GSgfxLayerID)5,false);
  peParticleStripNode *node=(peParticleStripNode*)nodes;while(node){invalidate(node,&displayLists[swapIndex],definition->flags);node=(peParticleStripNode*)node->next;}RemoveAll();ResetSwap();
 }
}
static inline u8 visible(peParticleStripContainer *c) {
 if(!c->active)return 0;
 u32 flags=c->definition->flags;
 if(c->count<2)return 0;
 if(g_render_pass!=1)return 0;
 switch(layerWord(0x28)){
 case 0:if(flags&0x100000)return 1;break;
 case 2:if(flags&0x200000)return 1;if(!(flags&0x1f00040))return 1;break;
 case 4:if(flags&0x40)return 1;break;
 case 1:if(flags&0x400000)return 1;break;
 case 3:if(flags&0x800000)return 1;break;
 case 5:if(flags&0x1000000)return 1;break;
 default:return 0;}
 return 0;
}
struct StripKColor {u8 r,g,b,a;};
static inline void stripSetTevKColor(u32 id,StripKColor color) {
 u8* layer=(u8*)g_current_layer;
 *(u32*)(layer+0x14f4+id*4)=*(u32*)&color;*(u32*)(layer+0x16f8)|=1<<id;*(u32*)(layer+0x16a8)|=0x10;*(u32*)(layer+0x17b0)|=1<<id;*(u32*)(layer+0x1760)|=0x10;
}
enum StripTextureFilter { STRIP_NEAREST, STRIP_LINEAR = 2 };

static inline StripTextureFilter stripMinFilter(u32 flags) {
    if (flags & 0x10) return STRIP_LINEAR;
    return STRIP_NEAREST;
}

static inline void stripSetupTexture(u32 unit, GStexture* texture, u32 flags) {
    u32 magFilter = STRIP_NEAREST;
    if (flags & 0x20) magFilter = STRIP_LINEAR;
    u32 wrapT = (flags >> 8) & 3;
    particleEngineSetupTexture(unit, texture, 0, wrapT, stripMinFilter(flags), magFilter);
}

void peParticleStripContainer::Render() {
    f32 weight, frameValue;
    if (active && visible(this)) {
        ResolveMultipleSwap();
        u32 flags = definition->flags;
        bool extended = (flags & 0x40000) != 0;
        u8* layer = (u8*)g_current_layer;
        *(u32*)(layer + 0xd8c) = 0;
        *(u32*)(layer + 0x16b8) |= 2;
        *(u32*)(layer + 0x16a8) |= 2;
        *(u32*)(layer + 0x1770) |= 2;
        *(u32*)(layer + 0x1760) |= 2;
        particleEngineSetupBlendMode(flags & 7);

        GSgfxDL* list = &displayLists[swapIndex];
        u8* data = renderData[swapIndex];
        GSgfxVF* format = list->VertexFormat();
        if (extended) {
            GSgfxVFSetArray(format, GX_VA_POS, GX_INDEX16, data, 4, renderBytes);
            GSgfxVFSetArray(format, GX_VA_CLR0, GX_INDEX16, data + offsetof(StripVertexPair, color), 4, renderBytes);
            GSgfxVFSetArray(format, GX_VA_CLR1, GX_INDEX16, data + offsetof(ExtendedStripVertexPair, secondColor), 4, renderBytes);
            GSgfxVFSetArray(format, GX_VA_TEX0, GX_INDEX16, data + offsetof(StripVertexPair, texCoords), 4, renderBytes);
        } else {
            GSgfxVFSetArray(format, GX_VA_POS, GX_INDEX16, data, 4, renderBytes);
            GSgfxVFSetArray(format, GX_VA_CLR0, GX_INDEX16, data + offsetof(StripVertexPair, color), 4, renderBytes);
            GSgfxVFSetArray(format, GX_VA_TEX0, GX_INDEX16, data + offsetof(StripVertexPair, texCoords), 4, renderBytes);
        }

        if (flags & 0x400) {
            ParticleTextureAnimation* animation = definition->textureAnimation;
            u16 current = frame;
            if (flags & 0x1000) {
                u16 count = animation->count;
                f32 span = __OSu16tof32(&count);
                bool blend = (flags & 0x2000) != 0;
                particleEngineSetupTevStages(0, extended, blend);
                if (blend) span -= 1.0f;
                f32 phase;
                if (flags & 0x4000000) {
                    phase = span * (owner->emitter->duration - remaining) / definition->frameRate;
                } else {
                    phase = definition->frameRate * (span * (1.0f - remaining / owner->emitter->duration));
                }
                u16 firstFrame = current;
                frameValue = fmod(phase + __OSu16tof32(&firstFrame), span);
                current = __OSf32tou16(frameValue) % (u16)animation->count;
                if (blend) {
                    u16 whole = current;
                    f32 textureFraction = frameValue;
                    textureFraction -= __OSu16tof32(&whole);
                    weight = 255.0f * textureFraction;
                    u8 fraction = __OSf32tou8(weight);
                    StripKColor color;
                    color.r = color.g = color.b = color.a = fraction;
                    stripSetTevKColor(0, color);
                    stripSetupTexture(1, animation->frames[current + 1].texture, flags);
                }
            } else {
                particleEngineSetupTevStages(0, extended, false);
            }
            stripSetupTexture(0, animation->frames[current].texture, flags);
        } else {
            particleEngineSetupTevStages(0, extended, false);
            u32 magFilter = STRIP_NEAREST;
            if (flags & 0x20) magFilter = STRIP_LINEAR;
            u32 wrapS = 0;
            u32 wrapT = (flags >> 8) & 3;
            particleEngineSetupTexture(0, definition->texture, wrapS, wrapT, stripMinFilter(flags), magFilter);
        }
        dlDraw__10GSgfxLayerFP7GSgfxDL(g_current_layer, &displayLists[swapIndex]);
        MarkForSwap();
    }
}

static inline u8 stripUpdateNode(peParticleStripNode* node,peEmitterNode* emitter,_peParticleStrip* d,GSgfxDL* list,u8* data,f32 dt) {
 if(!data)return 0;
 if((list->flags&1)!=1)return 0;
 if(!node->peNode::Update(emitter,dt))return 0;
 node->UpdateRenderData(emitter,d,(char*)data,1.0f-node->time/node->life);
 return 1;
}
void peParticleStripContainer::Update(f32 dt) {
 if(active){peParticleStripNode *node=(peParticleStripNode*)nodes;
  while(node){peParticleStripNode *next=(peParticleStripNode*)node->next;
   if(!stripUpdateNode(node,owner,definition,&displayLists[swapIndex],renderData[swapIndex],dt)){invalidate(node,&displayLists[swapIndex],definition->flags);RemoveNode(node);}node=next;
  }remaining-=dt;RearrangeIndices();
 }
}
static inline void stripStartNode(peParticleStripNode* node,peEmitterNode* emitter,_peParticleStrip* d,GSgfxDL* list,_EmitParams* params,f32 progress) {
 if((list->flags&1)==1) {
  node->peNode::Start(emitter,params);
  Vec randomSegment;
  Vec segment;
  if(d->flags&0x2000000) {
   PSVECScale(&d->direction,&segment,10.0f*(progress*d->speedRange+d->speedMin));
   f32 z,y,x;
   y=segment.y;z=segment.z;x=segment.x;
   node->segment.x=x;node->segment.y=y;node->segment.z=z;
  } else {
   f32 random=HSD_Randf();
   PSVECScale(&d->direction,&randomSegment,10.0f*(d->speedRange*random+d->speedMin));
   f32 z,y,x;
   y=randomSegment.y;z=randomSegment.z;x=randomSegment.x;
   node->segment.x=x;node->segment.y=y;node->segment.z=z;
  }
  list->flags|=2;
 }
}
u16 peParticleStripContainer::Emit(u16 requested) {
 if(!active)return 0;u16 left=CreateNodes(requested);_EmitParams *params=g_emitParams;peParticleStripNode *node=(peParticleStripNode*)nodes;peParticleStripNode *next;u16 result=left;u16 created=left;
 while(left){next=(peParticleStripNode*)node->next;u16 ordinal=(*(u16*)((u8*)owner+0x4a)+created)-left;
  stripStartNode(node,owner,definition,&displayLists[swapIndex],params,owner->emitter->emissionTimeStep*__OSu16tof32(&ordinal));
  node=next;--left;++params;
 }return result;
}
static inline f32 stripRandomFrame(u16 frames) {
 return __OSu16tof32(&frames)*HSD_Randf();
}
void peParticleStripContainer::Start() {
 if(!active){active=1;u32 flags=definition->flags;InitSwap();if(flags&0x400000)SetLayerVisibility((GSgfxLayerID)1,true);if(flags&0x800000)SetLayerVisibility((GSgfxLayerID)3,true);if(flags&0x1000000)SetLayerVisibility((GSgfxLayerID)5,true);
  if((flags&0xc00)==0xc00){frame=__OSf32tou8(stripRandomFrame(definition->textureAnimation->count));}else frame=0;remaining=owner->emitter->duration;
 }
}
peParticleStripContainer::~peParticleStripContainer(){g_particle_debug_stats.node-=0x60;g_particle_debug_stats.total-=0x60;}
peParticleStripContainer::peParticleStripContainer(peEmitterNode *emitter,_peParticleStrip *d,u16 maximum):peRenderContainer(emitter,sizeof(peParticleStripNode),maximum,(d->flags&0x40000)?&g_ext_vertex_format:&g_vertex_format,(GSgfxPrimType)0x98,2,(d->flags&0x40000)?sizeof(ExtendedStripVertexPair):sizeof(StripVertexPair),(d->flags>>19)&1) {
 definition=d;frame=0xff;peParticleStripNode *node=(peParticleStripNode*)freeNodes;s16 index=0;while(node){node->index=index;node->sortIndex=index;++index;node=(peParticleStripNode*)node->next;}g_particle_debug_stats.node+=0x60;g_particle_debug_stats.total+=0x60;
}
struct StripVector : Vec {
    StripVector() {}
    StripVector(const StripVector& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

static inline StripVector operator*(const StripVector& value, f32 scale) {
    StripVector result;
    PSVECScale(&value, &result, scale);
    return result;
}

static inline void operator-=(StripVector& value, const StripVector& other) {
    PSVECSubtract(&value, &other, &value);
}

static inline u8 stripFloatToU8(f32 value) {
    u8 result;
    OSf32tou8(&value, &result);
    return result;
}

static inline StripVector stripProduct(const Vec& left, const Vec& right) {
    StripVector product;
    product.x = left.x * right.x;
    product.y = left.y * right.y;
    product.z = left.z * right.z;
    return product;
}

static inline void stripRotate(Vec& vector, const Quaternion& rotation) {
    Mtx matrix;
    PSMTXQuat(matrix, &rotation);
    PSMTXMultVecSR(matrix, &vector, &vector);
}

static inline f32 stripU8ToFloat(u8 value) {
    f32 result;
    OSu8tof32(&value, &result);
    return result;
}

void peParticleStripNode::UpdateRenderData(peEmitterNode *parent,
                                           _peParticleStrip *strip,
                                           char *renderData,
                                           f32 time)
{
    StripVertexPair *data;
    u32 flags = strip->flags;
    bool extended = (flags & 0x40000) != 0;
    StripVector worldPosition = stripProduct(position, transform->scale);
    stripRotate(worldPosition, transform->rotation);
    PSVECAdd(&worldPosition, &transform->position, &worldPosition);

    if (extended)
        data = (StripVertexPair *)(renderData + index * sizeof(ExtendedStripVertexPair));
    else
        data = (StripVertexPair *)(renderData + index * sizeof(StripVertexPair));

    StripVector extent = stripProduct(segment, transform->scale);
    stripRotate(extent, transform->rotation);
    if (flags & 0x4000) {
        worldPosition -= extent * 0.5f;
    }

    data->positions[0] = worldPosition;
    if (g_currentBound)
        GSboundAddPoint(g_currentBound, worldPosition.x, worldPosition.y, worldPosition.z);
    PSVECAdd(&worldPosition, &extent, &worldPosition);
    data->positions[1] = worldPosition;
    if (g_currentBound)
        GSboundAddPoint(g_currentBound, worldPosition.x, worldPosition.y, worldPosition.z);

    union { GSgfxColAu8 channels; u32 rgba; } color;
    peColorSplineGetValue(&color.channels, strip->colorSpline, time);
    color.channels.r = stripFloatToU8(parent->color[0] * stripU8ToFloat(color.channels.r));
    color.channels.g = stripFloatToU8(parent->color[1] * stripU8ToFloat(color.channels.g));
    color.channels.b = stripFloatToU8(parent->color[2] * stripU8ToFloat(color.channels.b));
    color.channels.a = stripFloatToU8((255.0f * parent->color[3]) *
                                        spline(strip->alphaSpline, time));
    data->color = color.rgba;
    if (extended) {
        peColorSplineGetValue(&color.channels, strip->secondColorSpline, time);
        ((ExtendedStripVertexPair *)data)->secondColor = color.rgba;
    }
}
