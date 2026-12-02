#include <game/pxdvs/GSAPI/GSparticle/peParticlePrivate.hpp>
#include <dolphin/os/OSFastCast.h>
#include <game/maximum/GSAPI/baselib/math_support.h>
extern "C" f32 HSD_Randf();
extern "C" GSgfxVF g_vertex_format,g_ext_vertex_format;
extern "C" void DCFlushRange(void*,u32);
static inline void invalidateParticle(peParticleNode* node,u32 flags,GSgfxDL* list) {
    u16* indices;
    bool extended=(flags&0x2000000)!=0;
    indices=0;
    node->live=0;
    u16 vertex=node->sortIndex*4;
    if(list->flags&1)indices=(u16*)(list->data+(vertex*list->stride)+3);
    u16 vertices=4;
    while(vertices--) {indices[0]=0xffff;indices[1]=0xffff;indices[2]=0xffff;indices+=3;if(extended)*indices++=0xffff;}
    list->flags|=2;
}

extern "C" {
extern s32 g_render_pass;
void GSgfxVFSetArray(GSgfxVF*,s32,s32,void*,u8,u32);
void particleEngineSetupTevStages(u8,bool,bool);
void particleEngineSetupBlendMode(u32);
void dlDraw__10GSgfxLayerFP7GSgfxDL(GSgfxLayer*,GSgfxDL*);
}
static inline u32 &layerWord(u32 offset) {return *(u32*)((u8*)g_current_layer+offset);}
inline bool peParticleContainer::RenderForLayer()
{
    if (!active)
        return false;
    if (!count)
        return false;
    if (g_render_pass != 1)
        return false;
    u32 flags = particle->flags;
    switch (layerWord(0x28)) {
    case 0:
        if (flags & 0x08000000)
            return true;
        break;
    case 2:
        if (flags & 0x10000000)
            return true;
        if (!(flags & 0xF8000800))
            return true;
        break;
    case 4:
        if (flags & 0x800)
            return true;
        break;
    case 1:
        if (flags & 0x20000000)
            return true;
        break;
    case 3:
        if (flags & 0x40000000)
            return true;
        break;
    case 5:
        if (flags & 0x80000000)
            return true;
        break;
    default:
        return false;
    }
    return false;
}
inline bool ParticleDepthOutOfOrder(peParticleNode *first, peParticleNode *second)
{
    if (first->depth == second->depth)
        return false;
    if (first->sortIndex < second->sortIndex)
        return first->depth < second->depth;
    return first->depth > second->depth;
}
inline void peParticleNode::SetDisplayIndex(GSgfxDL *displayList, u16 displayIndex,
                                            u16 renderFloats, bool extended)
{
    sortIndex = displayIndex;
    u16 corner;
    u16 renderIndex = index * renderFloats;
    u16 *indices = (u16 *)displayList->VertexData(displayIndex * 4);
    corner = 0;
    for (; corner < 4; ++corner) {
        *indices++ = renderIndex + corner * 3;
        *indices++ = renderIndex;
        if (extended)
            *indices++ = renderIndex;
        *indices++ = corner * 2;
    }
}

enum ParticleTextureFilter { PARTICLE_NEAREST=0, PARTICLE_LINEAR=2 };
static inline ParticleTextureFilter particleMinimumFilter(u32 flags) { if(flags&0x80)return PARTICLE_LINEAR;return PARTICLE_NEAREST; }
static inline void particleCullMode(GSgfxLayer* pointer, u32 mode) {
    u8* layer=(u8*)pointer;
    *(u32*)(layer+0xd8c)=mode;
    *(u32*)(layer+0x16b8)|=2;*(u32*)(layer+0x16a8)|=2;
    *(u32*)(layer+0x1770)|=2;*(u32*)(layer+0x1760)|=2;
}

static inline s32 previousLiveParticle(peParticleContainer* container,s32 index) {
 if(!container->sorted)return -1;
 while(index>0) {--index;if(container->sorted[index]->live)return index;}
 return -1;
}

struct ParticleKColor {u8 r,g,b,a;};
struct ParticleRenderData {u8 reserved00[0x34];ParticleKColor color;};
static inline f32 particleFrameFraction(f32 value,u16 frame) {return value-__OSu16tof32(&frame);}
extern "C" {
double fmod(double,double);
void beginSurface__10GSgfxLayerFUs(GSgfxLayer*,u16);
void endSurface__10GSgfxLayerFv(GSgfxLayer*);
}
static inline void setTevKColor(u32 id,ParticleKColor color) {
    u8* layer=(u8*)g_current_layer;
    *(u32*)(layer+0x14f4+id*4)=*(u32*)&color;*(u32*)(layer+0x16f8)|=1<<id;*(u32*)(layer+0x16a8)|=0x10;*(u32*)(layer+0x17b0)|=1<<id;*(u32*)(layer+0x1760)|=0x10;
}
static inline void setupParticleTexture(u8 unit,GStexture* texture,u32 flags) {
    s32 magFilter=0;if(flags&0x100)magFilter=2;
    s32 wrapS=(flags>>12)&3;s32 wrapT=(flags>>14)&3;
    s32 minFilter=0;if(flags&0x80)minFilter=2;
    particleEngineSetupTexture(unit,texture,wrapS,wrapT,minFilter,magFilter);
}
static inline f32 Unsigned16ToFloat(u16 value) { f32 result; OSu16tof32(&value, &result); return result; }
static inline u8 FloatToUnsigned8(f32 value) { u8 result; OSf32tou8(&value, &result); return result; }

#include <dolphin/gx/GXVert.h>
extern "C" double fmod(double, double);
extern "C" void beginSurface__10GSgfxLayerFUs(GSgfxLayer*, u16);
extern "C" void endSurface__10GSgfxLayerFv(GSgfxLayer*);
struct ParticleColor {
    union { GSgfxColAu8 channels; u32 word; };
    ParticleColor() {}
};
static inline void particleSetKColor(u8 index, ParticleColor color) {
    u8* layer=(u8*)g_current_layer;
    *(ParticleColor*)(layer+0x14f4+index*4)=color;
    *(u32*)(layer+0x16f8)|=1<<index;
    *(u32*)(layer+0x16a8)|=0x10;
    *(u32*)(layer+0x17b0)|=1<<index;
    *(u32*)(layer+0x1760)|=0x10;
}
static inline s32 particleWrap(u32 flags,u32 mask) { s32 mode=0; if(flags&mask)mode=2; return mode; }
static inline void particleSetupFrameTexture(u8 unit,GStexture* image,s32 filterS,s32 filterT,u32 flags,s32 wrapT) {
    s32 wrapS=0;
    if(flags&0x80)wrapS=2;
    particleEngineSetupTexture(unit,image,filterS,filterT,wrapS,wrapT);
}
static inline ParticleColor particleRenderColor(char* data,u16 index) {
    data+=index*0x38;
    return *(ParticleColor*)(data+0x34);
}
struct ParticleDualRenderData { u8 reserved[0x34]; u32 secondColor; };
static inline void SetBlendColor(ParticleColor color, u8 slot) { particleSetKColor(slot,color); }
static inline void SetupTexture(u32 slot, GStexture* texture, u32 flags) {
    u32 magFilter=0;
    if(flags&0x100)magFilter=2;
    u32 wrapS=(flags>>12)&3;
    u32 wrapT=(flags>>14)&3;
    particleEngineSetupTexture(slot,texture,wrapS,wrapT,particleMinimumFilter(flags),magFilter);
}
static inline u16 FloatToUnsigned16(f32 value) { u16 result; OSf32tou16(&value, &result); return result; }

extern "C" {
extern Vec g_CameraPosition,g_CameraUpDir,g_CameraSideDir,g_CameraLookDir,xAxisVector,yAxisVector,zAxisVector;
extern void* g_currentBound;
extern f32 __float_nan[];
f64 atan2(f64,f64);
void EulerToQuat(Vec*,Quaternion*);
void GSboundAddPoint(void*,f32,f32,f32);
}

static inline f32 particleSpline(PeSpline* spline,f32 progress) {
    if(!spline || !(spline->flags&3))return 1.0f;
    f32 difference=spline->time-progress;
    difference = difference < 0.0f ? -difference : difference;
    if(difference<=0.00001f)return spline->value;
    return peSplineGetValue(spline,progress);
}

void peParticleContainer::DepthSort()
{
    if (active && (particle->flags & 0x80000) &&
        count >= 2 && sorted) {
        peParticleNode *node;
        int index;
        int position;
        bool changed;
        int previous;
        changed = false;
        for (index = 1; index < capacity; ++index) {
            node = sorted[index];
            if (!node->live)
                continue;
            position = index;
            while ((previous = PreviousActive(position)) >= 0) {
                peParticleNode *before = sorted[previous];
                if (!ParticleDepthOutOfOrder(before, node))
                    break;
                sorted[position] = before;
                position = previous;
                changed = true;
            }
            sorted[position] = node;
        }
        if (!changed)
            return;
        u32 flags;
        GSgfxDL *displayList;
        bool extended;
        flags = particle->flags;
        displayList = &displayLists[swapIndex];
        extended = (flags & 0x02000000) != 0;
        u16 renderFloats = 13 + (extended != 0);
        for (index = 0; index < capacity; ++index) {
            peParticleNode *node = sorted[index];
            if (!node->live || node->sortIndex == (u16)index)
                continue;
            node->SetDisplayIndex(displayList, index, renderFloats, extended);
        }
        displayList->Invalidate();
        this->dirty = true;
    }
}

void peParticleContainer::Stop() {
    if(active) {
        PreUpdate();active=0;u32 flags=particle->flags;
        if(flags&0x20000000)SetLayerVisibility((GSgfxLayerID)1,false);
        if(flags&0x40000000)SetLayerVisibility((GSgfxLayerID)3,false);
        if(flags&0x80000000)SetLayerVisibility((GSgfxLayerID)5,false);
        peParticleNode* node=(peParticleNode*)nodes;
        while(node){invalidateParticle(node,particle->flags,&displayLists[swapIndex]);node=(peParticleNode*)node->next;}
        RemoveAll();ResetSwap();
    }
}

void peParticleContainer::Render()
{
    if (!active)
        return;
    if (!RenderForLayer())
        return;
    ResolveMultipleSwap();
    u32 flags = particle->flags;
    bool extended = (flags & 0x02000000) != 0;
    if (flags & 0x200)
        particleCullMode(g_current_layer,2);
    else
        particleCullMode(g_current_layer,0);
    particleEngineSetupBlendMode(flags & 0x7);
    char *renderData = (char*)this->renderData[swapIndex];
    GSgfxVF *format = displayLists[swapIndex].VertexFormat();
    if (extended) {
        GSgfxVFSetArray(format, 9, 3, renderData, 4, renderBytes);
        GSgfxVFSetArray(format, 11, 3, (renderData + 0x30), 4, renderBytes);
        GSgfxVFSetArray(format, 12, 3, (renderData + 0x34), 4, renderBytes);
        GSgfxVFSetArray(format, 13, 3, uv, 4, sizeof(uv));
    } else {
        GSgfxVFSetArray(format, 9, 3, renderData, 4, renderBytes);
        GSgfxVFSetArray(format, 11, 3, (renderData + 0x30), 4, renderBytes);
        GSgfxVFSetArray(format, 13, 3, uv, 4, sizeof(uv));
    }
    if (flags & 0x100000) {
        particleEngineSetupTevStages(0, extended,
                                    (flags & 0xC00000) == 0xC00000);
        layerWord(0x1998) = 0x80;
        layerWord(0x199c) = (u32)format;
        for (peParticleNode *node = (peParticleNode *)nodes; node;
             node = (peParticleNode *)node->next)
            node->Render(particle, &displayLists[swapIndex], (char*)this->renderData[swapIndex]);
    } else {
        particleEngineSetupTevStages(0, extended, false);
        u32 magFilter = 0;
        if (flags & 0x100)
            magFilter = 2;
        GStexture* texture = particle->texture;
        u32 wrapS = (flags >> 12) & 3;
        u32 wrapT = (flags >> 14) & 3;
        particleEngineSetupTexture(0, texture, wrapS, wrapT,
                                   particleMinimumFilter(flags),
                                   magFilter);
        dlDraw__10GSgfxLayerFP7GSgfxDL(g_current_layer, &displayLists[swapIndex]);
    }
    MarkForSwap();
}

void peParticleContainer::Update(f32 time) {
    if(active) {
        peParticleNode* node=(peParticleNode*)nodes;
        while(node) {
            peParticleNode* next=(peParticleNode*)node->next;
            peEmitterNode* emitter;
            _peParticle* definition=particle;
            emitter=owner;
            char* data=(char*)renderData[swapIndex];
            u8 alive;
            if(!data)alive=0;
            else if(!node->peNode::Update(emitter,time))alive=0;
            else {
                f32 progress=1.0f-(node->time/node->life);
                if(definition->flags&0x10000) {
                    PeSpline* spline=definition->angleSpline;
                    f32 value;
                    if(!spline || !(spline->flags&3))value=1.0f;
                    else {
                        f32 difference=spline->time-progress;difference = difference < 0.0f ? -difference : difference;
                        if(difference<=0.00001f)value=spline->value;else value=peSplineGetValue(spline,progress);
                    }
                    node->angle=definition->angle*value;
                }
                node->angle=node->angularSpeed*time+node->angle;
                node->UpdateRenderData(emitter,definition,data,progress);
                alive=1;
            }
            if(!alive){invalidateParticle(node,particle->flags,&displayLists[swapIndex]);RemoveNode(node);}
            node=next;
        }
        DepthSort();
    }
}

u16 peParticleContainer::Emit(u16 requested) {
    if(!active)return 0;
    u16 remaining=CreateNodes(requested);_EmitParams* params=g_emitParams;peNode* node=nodes;peNode* next;u16 result=remaining;
    while(remaining){next=node->next;((peParticleNode*)node)->Start(owner,particle,&displayLists[swapIndex],params);node=next;--remaining;++params;}
    return result;
}

void peParticleContainer::Start() {
    if(!active){active=1;u32 flags=particle->flags;InitSwap();
        if(flags&0x20000000)SetLayerVisibility((GSgfxLayerID)1,true);
        if(flags&0x40000000)SetLayerVisibility((GSgfxLayerID)3,true);
        if(flags&0x80000000)SetLayerVisibility((GSgfxLayerID)5,true);
    }
}

peParticleContainer::~peParticleContainer(){if(sorted)delete[] sorted;g_particle_debug_stats.node-=0x7c;g_particle_debug_stats.total-=0x7c;}

peParticleContainer::peParticleContainer(peEmitterNode* emitter,_peParticle* definition,u16 maximum):peRenderContainer(emitter,0x50,maximum,(definition->flags&0x2000000)?&g_ext_vertex_format:&g_vertex_format,(GSgfxPrimType)0x80,4,(definition->flags&0x2000000)?0x38:0x34,(definition->flags>>26)&1) {
    sorted=0;
    particle=definition;
    f32 *coordinates=uv;
    _peParticle* texture=particle;
    s16 sv0,sv1,sv2,sv3;
    sv0=texture->converted.u0;
    f32 fu0=__OSs16tof32(&sv0)/1024.0f;
    sv1=texture->converted.v0;
    f32 fv0=__OSs16tof32(&sv1)/1024.0f;
    sv2=texture->converted.u1;
    f32 fu1=__OSs16tof32(&sv2)/1024.0f;
    sv3=texture->converted.v1;
    f32 fv1=__OSs16tof32(&sv3)/1024.0f;
    coordinates[0]=fu1;coordinates[1]=fv1;coordinates[2]=fu0;coordinates[3]=fv1;coordinates[4]=fu0;coordinates[5]=fv0;coordinates[6]=fu1;coordinates[7]=fv0;
    DCFlushRange(coordinates,0x20);
    if(particle->flags&0x80000)sorted=(peParticleNode**)new peParticleNode*[maximum];
    peParticleNode* node=(peParticleNode*)freeNodes;
    u16 slot=0;
    while(node){node->index=slot;node->sortIndex=slot;if(sorted)sorted[slot]=node;node=(peParticleNode*)node->next;++slot;}
    g_particle_debug_stats.node+=0x7c;g_particle_debug_stats.total+=0x7c;
}

void peParticleNode::Render(_peParticle *particle, GSgfxDL *displayList,
                            char *renderData)
{
    u32 flags;
    ParticleTextureAnimation *textures;
    bool extended;
    u16 textureIndex;
    f32 fraction, frame;
    flags = particle->flags;
    textures = particle->textureAnimation;
    textureIndex = texture;
    extended = (flags & 0x02000000) != 0;
    if (!renderData) return;
    if ((displayList->flags & 1) != 1) return;
    if (flags & 0x400000) {
        f32 count = Unsigned16ToFloat(textures->count);
        bool interpolate = (flags & 0x800000) != 0;
        f32 frames = count;
        if (interpolate) frames = count - 1.0f;
        f32 phase;
        if (flags & 0x1000000)
            phase = frames * (life - time) / particle->frameDuration;
        else
            phase = particle->frameDuration * (frames * (1.0f - time / life));
        frame = fmod(phase + Unsigned16ToFloat(textureIndex), frames);
        textureIndex = FloatToUnsigned16(frame) % (u16)textures->count;
        if (interpolate) {
            f32 textureFraction = frame;
            textureFraction -= Unsigned16ToFloat(textureIndex);
            fraction = 255.0f * textureFraction;
            ParticleColor blend;
            blend.channels.r = blend.channels.g = blend.channels.b = blend.channels.a = FloatToUnsigned8(fraction);
            SetBlendColor(blend, 0);
            if (extended) {
                ParticleDualRenderData *data = (ParticleDualRenderData *)renderData;
                data += index;
                u32 packed = data->secondColor;
                const u8 *components = (const u8 *)&packed;
                blend.channels.r = components[0];
                blend.channels.g = components[1];
                blend.channels.b = components[2];
                blend.channels.a = components[3];
                SetBlendColor(blend, 1);
            }
            SetupTexture(1, textures->frames[textureIndex + 1].texture, flags);
        }
    }
    SetupTexture(0, textures->frames[textureIndex].texture, flags);
    beginSurface__10GSgfxLayerFUs(g_current_layer,4);
    u16 *indices = (u16 *)displayList->VertexData(sortIndex * 4);
    u16 corners = 4;
    register volatile PPCWGPipe *fifo = &GXWGFifo;
    while (corners--) {
        fifo->u16 = *indices++;
        fifo->u16 = *indices++;
        if (extended) fifo->u16 = *indices++;
        fifo->u16 = *indices++;
    }
    endSurface__10GSgfxLayerFv(g_current_layer);
}

void peParticleNode::Start(peEmitterNode *parent, _peParticle *particle,
                           GSgfxDL *displayList, _EmitParams *params)
{
    u8 words;
    u16 *indices;
    u16 firstIndex;
    u16 corner;
    u32 flags = particle->flags;
    bool extended = (flags & 0x02000000) != 0;
    if ((displayList->flags & 1) != 1) return;
    peNode::Start(parent, params);
    reserved35 = 0;
    live = true;
    f32 random = HSD_Randf();
    width = particle->rangeX * random;
    height = particle->rangeY * random;
    width += particle->sizeX;
    height += particle->sizeY;
    if (flags & 0x40)
        rotation = 6.2831855f * HSD_Randf();
    else
        rotation = 0.0f;
    if ((flags & 0x20) && HSD_Randf() < 0.5f)
        reserved35 |= 1;
    angle = particle->angle;
    angularSpeed = particle->angularRange * HSD_Randf() + particle->angularMin;
    if ((flags & 0x300000) == 0x300000)
        texture = FloatToUnsigned8(Unsigned16ToFloat(particle->textureAnimation->count) * HSD_Randf());
    else
        texture = 0;
    words = 13 + (extended != 0);
    firstIndex = index * words;
    indices = (u16 *)displayList->VertexData(sortIndex * 4);
    corner = 0;
    for (; corner < 4; ++corner) {
        *indices++ = firstIndex + corner * 3;
        *indices++ = firstIndex;
        if (extended) *indices++ = firstIndex;
        *indices++ = corner * 2;
    }
    displayList->Invalidate();
}

struct ParticleVector : Vec {
    ParticleVector() {}
    ParticleVector(f32 xx, f32 yy, f32 zz) { x = xx; y = yy; z = zz; }
    ParticleVector(const Vec& v) { x = v.x; y = v.y; z = v.z; }
    ParticleVector(const ParticleVector& v) { x = v.x; y = v.y; z = v.z; }
    ParticleVector& operator=(const Vec& v) { x = v.x; y = v.y; z = v.z; return *this; }
    ParticleVector& operator=(const ParticleVector& v) { x = v.x; y = v.y; z = v.z; return *this; }
};

struct ParticleData { ParticleVector vertices[4]; u32 color; };
struct ExtendedParticleData : ParticleData { u32 extraColor; };

static inline f32 Unsigned8ToFloat(u8 value) { f32 result; OSu8tof32(&value, &result); return result; }
static inline Vec &operator+=(Vec &value, const Vec &other) {
    PSVECAdd(&value, &other, &value);
    return value;
}
static inline Vec &operator-=(Vec &value, const Vec &other) {
    PSVECSubtract(&value, &other, &value);
    return value;
}
static inline ParticleVector operator+(const Vec &a, const Vec &b) {
    ParticleVector result;
    PSVECAdd(&a, &b, &result);
    return result;
}
static inline ParticleVector operator-(const Vec &a, const Vec &b) {
    ParticleVector result;
    PSVECSubtract(&a, &b, &result);
    return result;
}
static inline ParticleVector operator*(const Vec &v, f32 scale) {
    ParticleVector result;
    PSVECScale(&v, &result, scale);
    return result;
}
static inline Vec &operator*=(Vec &a, f32 value) {
    PSVECScale(&a, &a, value);
    return a;
}
static inline ParticleVector operator-(const Vec &a) {
    ParticleVector result(-a.x, -a.y, -a.z);
    return result;
}
static inline ParticleVector Cross(const Vec &a, const Vec &b) {
    ParticleVector result;
    PSVECCrossProduct(&a, &b, &result);
    return result;
}
struct peQuaternion : Quaternion {
    peQuaternion() {}
    peQuaternion(const peQuaternion &other) {
        x = other.x; y = other.y; z = other.z; w = other.w;
    }
    peQuaternion &operator=(const peQuaternion &other) {
        x = other.x; y = other.y; z = other.z; w = other.w;
        return *this;
    }
};
static inline peQuaternion QuaternionInverse(const Quaternion *rotation) {
    peQuaternion result;
    PSQUATInverse(rotation, &result);
    return result;
}
static inline peQuaternion Inverse(const Quaternion* rotation) {
    return QuaternionInverse(rotation);
}
static inline void Rotate(Vec &value, const Quaternion *rotation) {
    f32 matrix[3][4];
    PSMTXQuat(matrix, rotation);
    PSMTXMultVecSR(matrix, &value, &value);
}
static inline ParticleVector Rotated(const Vec &value, const Quaternion *rotation) {
    f32 matrix[3][4];
    ParticleVector result;
    PSMTXQuat(matrix, rotation);
    PSMTXMultVecSR(matrix, &value, &result);
    return result;
}
static inline void ApplyScale(Vec &value, const Vec &scale) {
    value.x *= scale.x;
    value.y *= scale.y;
    value.z *= scale.z;
}
static inline ParticleVector Product(const Vec &a, const Vec &b) {
    ParticleVector result;
    result.x = a.x * b.x;
    result.y = a.y * b.y;
    result.z = a.z * b.z;
    return result;
}
static inline f32 Dot(const Vec &a, const Vec &b) { return PSVECDotProduct(&a, &b); }
static inline f32 Magnitude(f32 value) { return value < 0.0f ? -value : value; }

enum ParticleRenderFlags {
    particleDualColor = 0x02000000,
    particleBillboard = 0x200,
    particleCameraFacing = 0x20000,
    particleUpright = 0x400,
    particleRotateBeforeScale = 0x10,
    particlePivot = 0x40000,
};

void peParticleNode::UpdateRenderData(peEmitterNode *parent, _peParticle *particle,
                                      char *renderData, const f32 time)
{
    u32 flags = particle->flags;
    bool extended = (flags & particleDualColor) != 0;
    ParticleVector normal, vertical, horizontal, pivot, corner, worldPosition;
    peQuaternion rotationQuat, orientation;
    ParticleVector euler;
    peQuaternion inverse, verticalInverse;
    ParticleVector offset;
    f32 rotationAngle;
    worldPosition = Product(position, transform->scale);
    Rotate(worldPosition, &transform->rotation);
    worldPosition += transform->position;
    if (flags & particleBillboard) {
        if (flags & particleCameraFacing) {
            horizontal = g_CameraPosition - worldPosition;
            PSVECNormalize(&horizontal, &horizontal);
            normal = Cross(horizontal, g_CameraUpDir);
            PSVECNormalize(&normal, &normal);
            if (flags & particleUpright) {
                horizontal.y = 0.0f;
                PSVECNormalize(&horizontal, &horizontal);
                vertical.x = 0.0f; vertical.y = 1.0f; vertical.z = 0.0f;
            } else {
                vertical = Cross(normal, horizontal);
            }
        } else {
            if (flags & particleUpright)
                vertical = yAxisVector;
            else
                vertical = g_CameraUpDir;
            normal = g_CameraSideDir;
        }
        rotationAngle = particle->converted.yaw;
    } else {
        C_QUATRotAxisRad(&rotationQuat, &yAxisVector, particle->converted.yaw);
        C_QUATRotAxisRad(&orientation, &zAxisVector, particle->converted.roll);
        PSQUATMultiply(&orientation, &rotationQuat, &orientation);
        normal = Rotated(xAxisVector, &orientation);
        vertical = Rotated(yAxisVector, &orientation);
        if (parent->emitter->flags & 0x400) {
            ParticleVector localVelocity = velocity;
            f32 vx = localVelocity.x, vz = localVelocity.z, vy = localVelocity.y;
            euler.x = atan2(-vy, hsdSqrt(vx * vx + vz * vz));
            euler.y = atan2(vx, vz);
            euler.z = 0.0f;
            EulerToQuat(&euler, &rotationQuat);
            Rotate(normal, &rotationQuat);
            Rotate(vertical, &rotationQuat);
        }
        Rotate(normal, &transform->rotation);
        Rotate(vertical, &transform->rotation);
        rotationAngle = 0.0f;
    }
    horizontal = Cross(vertical, normal);
    if (reserved35 & 1)
        rotationAngle -= this->rotation + this->angle;
    else
        rotationAngle += this->rotation + this->angle;
    u32 beforeScale = flags & particleRotateBeforeScale;
    if (beforeScale && Magnitude(rotationAngle) > 0.00001f) {
        C_QUATRotAxisRad(&rotationQuat, &horizontal, rotationAngle);
        Rotate(vertical, &rotationQuat);
        Rotate(normal, &rotationQuat);
    }
    inverse = Inverse(&transform->rotation);
    corner = Rotated(normal, &inverse);
    ApplyScale(corner, transform->scale);
    Rotate(corner, &transform->rotation);
    normal *= PSVECDotProduct(&normal, &corner);
    verticalInverse = Inverse(&transform->rotation);
    corner = Rotated(vertical, &verticalInverse);
    ApplyScale(corner, transform->scale);
    Rotate(corner, &transform->rotation);
    vertical *= PSVECDotProduct(&vertical, &corner);
    normal *= width * particleSpline(particle->widthSpline, time);
    vertical *= height * particleSpline(particle->heightSpline, time);
    if (!beforeScale && Magnitude(rotationAngle) > 0.00001f) {
        C_QUATRotAxisRad(&rotationQuat, &horizontal, rotationAngle);
        Rotate(vertical, &rotationQuat);
        Rotate(normal, &rotationQuat);
    }
    bool offsetPivot = (flags & particlePivot) != 0;
    if (offsetPivot) {
        pivot = normal * particle->offsetX;
        offset = vertical * particle->offsetY;
        pivot += offset;
    }
    ParticleData *data;
    if (extended)
        data = &((ExtendedParticleData *)renderData)[index];
    else
        data = &((ParticleData *)renderData)[index];
    depth = Dot(g_CameraLookDir, worldPosition - g_CameraPosition);
    corner = -normal;
    corner -= vertical;
    if (offsetPivot) corner += pivot;
    corner += worldPosition;
    data->vertices[0] = corner;
    if (g_currentBound) GSboundAddPoint(g_currentBound, corner.x, corner.y, corner.z);
    corner = normal - vertical;
    if (offsetPivot) corner += pivot;
    corner += worldPosition;
    data->vertices[1] = corner;
    if (g_currentBound) GSboundAddPoint(g_currentBound, corner.x, corner.y, corner.z);
    corner = normal + vertical;
    if (offsetPivot) corner += pivot;
    corner += worldPosition;
    data->vertices[2] = corner;
    if (g_currentBound) GSboundAddPoint(g_currentBound, corner.x, corner.y, corner.z);
    corner = vertical - normal;
    if (offsetPivot) corner += pivot;
    corner += worldPosition;
    data->vertices[3] = corner;
    if (g_currentBound) GSboundAddPoint(g_currentBound, corner.x, corner.y, corner.z);
    ParticleColor color;
    peColorSplineGetValue(&color.channels, particle->colorSpline, time);
    color.channels.r = FloatToUnsigned8(parent->color[0] * Unsigned8ToFloat(color.channels.r));
    color.channels.g = FloatToUnsigned8(parent->color[1] * Unsigned8ToFloat(color.channels.g));
    color.channels.b = FloatToUnsigned8(parent->color[2] * Unsigned8ToFloat(color.channels.b));
    color.channels.a = FloatToUnsigned8((255.0f * parent->color[3]) * particleSpline(particle->alphaSpline, time));
    data->color = color.word;
    if (extended) {
        peColorSplineGetValue(&color.channels, particle->extraColorSpline, time);
        ((ExtendedParticleData *)data)->extraColor = color.word;
    }
}
