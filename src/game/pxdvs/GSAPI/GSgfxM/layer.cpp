#include "layer_private.h"
extern "C" {
void* GStextureCreate(u16,u16,s32,void*,u32);
void GStextureFree(void*);
int stricmp(const char*,const char*);
void PrepareNextFrame__10GSgfxLayerFv(void*);
void BuildRenderList__10GSgfxLayerFv(void*);
void Prerender__10GSgfxLayerFv(void*);
extern void* fbTexPtr__10GSgfxLayer;
extern u16 fbTexRefCount__10GSgfxLayer;
extern void* distTexPtr__10GSgfxLayer;
extern u16 distTexRefCount__10GSgfxLayer;
// This unit supplies the shared lookup tables for the inline GX register writers.
#pragma push
#pragma dollar_identifiers on
__declspec(weak) u8 c2r$localstatic3$GSgfx_GCWriteTevOrder[16] = {
    0, 1, 0, 1, 0, 1, 7, 5, 6, 0, 0, 0, 0, 0, 0, 7
};
__declspec(weak) u8 cm2hw$localstatic3$GSgfx_GCWriteCullMode[4] = {0, 2, 1, 3};
__declspec(weak) u8 pxf2hw$localstatic3$GSgfx_GCWritePixelFmt[8] = {0, 1, 2, 3, 4, 4, 4, 5};
__declspec(weak) u8 yuvmap$localstatic4$GSgfx_GCWritePixelFmt[4] = {0, 1, 2, 2};
#pragma pop
void* gsgfx_layer_activeFifo;
u8 gsgfx_layer_inPrimitive;
}
static LayerNode* _layerBottom;
static LayerNode* _layerIDTable[16];
static u8 _layerRenderStats;
static u32 _layerPerfColor[8]={0x000000ff,0x00008000,0x00800000,0x00008080,0x00800080,0x00808000,0x000080ff,0x00808080};
static u32 _layerPerfUserColor=0x00ff8000;

extern "C" {
void GSlogWrite(const char*,...);
void GXResetWriteGatherPipe();
void MarkAndInvalidate__10GSgfxLayerFv(void*);
void PrepareDistortion__10GSgfxLayerFv(void*);
void PrepareFBCopy__10GSgfxLayerFv(void*);
void SendFifoToRenderer__10GSgfxLayerFP15_gsgfxLayerFifo(void*,void*);
void GSgfxRenderAddToFifoList__FP15GSgfx_GCFifoObjPvPvUlPFPv_vPv(void*,void*,void*,u32,void(*)(void*),void*);
void GSgfxRenderModuleDoRender__FP10GSgfxLayer14GSgfxLayerPass(void*,s32);
void EffectDistortion__10GSgfxLayerFv(void*);
void EffectTextureCopy__10GSgfxLayerFP9GStexturebPUcbbb(void*,void*,bool,u8*,bool,bool,bool);
void EffectScreenClear__10GSgfxLayerFbbb(void*,bool,bool,bool);
void GSgfxGPUEnterBufferedMode__FP15GSgfx_GCFifoObj(void*);
void GSmemFree(void*);
void __dl__FPv(void*);
void GSgfxRenderWaitForDrawComplete__Fv();
void LoadHWState__10GSgfxLayerFv(void*);
extern void* _layerStateLastHWState;
void GSgfxRenderModuleDoRenderFast__Fv();
LayerNode* GSgfxLayerFindByID(s32);
void CreateFifo__10GSgfxLayerF14GSgfxLayerPassUl(void*,s32,u32);
void SetTextureCopy__10GSgfxLayerFP9GStexturebPUc(void*,void*,bool,u8*);
}

#pragma inline_max_size(800)
static inline void updateLayerFifoUsage(u8* f) {
    u8* write;
    u8* base;
    u32 used;
    u8* start=layerField<u8*>(f,0x88);
    if (!start) used=0;
    else {
        write=layerField<u8*>(f,0x20);
        if (write>=start) { used=write-start; used+=layerField<u16>(f,0xac)*layerField<u32>(f,4); }
        else {
            base=layerField<u8*>(f,0);
            used=base+layerField<u32>(f,4)-start;
            used+=write-base;
            if (layerField<u16>(f,0xac)==0) {
                GSlogWrite("fifo wrap check flag failure!\n");
                GSlogWrite("ptr  =%08X, size =%08X\n",layerField<u8*>(f,0),layerField<u32>(f,4));
                GSlogWrite("start=%08X, write=%08X\n",layerField<u8*>(f,0x88),write);
                GSlogWrite("reg  =%08X\n",*(volatile u32*)0xcc003014);
                ++layerField<u16>(f,0xac);
            }
            used+=(layerField<u16>(f,0xac)-1)*layerField<u32>(f,4);
        }
    }
    layerField<u32>(f,0xb4)=used;
    if (layerField<u32>(f,0xb4)>layerField<u32>(f,0xb8)) layerField<u32>(f,0xb8)=layerField<u32>(f,0xb4);
    if (layerField<u32>(f,0xb4)>=layerField<u32>(f,4)) layerField<u16>(f,0xae)=1;
}
static inline u8 fifoIsFull(u8* f) {
    u8 full;
    if (layerField<u32>(f,0x54)==1) full=0;
    else {
        u8* write=layerField<u8*>(f,0x20); u8* read=layerField<u8*>(f,0x1c); u32 count;
        if (write>=read) count=write-read;
        else { count=layerField<u8*>(f,0xc)-read; count+=write-layerField<u8*>(f,8); }
        full=count>=layerField<u32>(f,0x14);
    }
    return full;
}
static inline u8 sdkFifoIsFull(u8* f) {
    u8 full;
    if (layerField<u32>(f,0x4c)==1) full=0;
    else {
        u8* write=layerField<u8*>(f,0x18); u8* read=layerField<u8*>(f,0x14); u32 count;
        if (write>=read) count=write-read;
        else { count=layerField<u8*>(f,0x4)-read; count+=write-layerField<u8*>(f,0x0); }
        full=count>=layerField<u32>(f,0xc);
    }
    return full;
}
static inline void updateMarkedLayerFifoUsage(u8* f) {
    u32 used;
    u8* write;
    u8* base;
    u8* start=layerField<u8*>(f,0x88);
    if (!start) used=0;
    else {
        write=layerField<u8*>(f,0x20);
        if (write>=start) { used=write-start; used+=layerField<u16>(f,0xac)*layerField<u32>(f,4); }
        else {
            base=layerField<u8*>(f,0);
            used=base+layerField<u32>(f,4)-start;
            used+=write-base;
            if (layerField<u16>(f,0xac)==0) {
                GSlogWrite("fifo wrap check flag failure!\n");
                GSlogWrite("ptr  =%08X, size =%08X\n",layerField<u8*>(f,0),layerField<u32>(f,4));
                GSlogWrite("start=%08X, write=%08X\n",layerField<u8*>(f,0x88),write);
                GSlogWrite("reg  =%08X\n",*(volatile u32*)0xcc003014);
                ++layerField<u16>(f,0xac);
            }
            used+=(layerField<u16>(f,0xac)-1)*layerField<u32>(f,4);
        }
    }
    layerField<u32>(f,0xb4)=used;
    if (layerField<u32>(f,0xb4)>layerField<u32>(f,0xb8)) layerField<u32>(f,0xb8)=layerField<u32>(f,0xb4);
    if (layerField<u32>(f,0xb4)>=layerField<u32>(f,4)) layerField<u16>(f,0xae)=1;
}
static inline void updateMarkedLayerFifo(void* fifo,u32& wrapped) {
    u8* f=static_cast<u8*>(fifo);
    GXFifoObj* sdkFifo=reinterpret_cast<GXFifoObj*>(f+8);
    GXSaveCPUFifo(sdkFifo);
    volatile u32 status=*(volatile u32*)0xcc003014;
    wrapped=(status>>26)&1;
    if (wrapped==1) { GXSetCPUFifo(sdk(GSgfxGPUGetImmediateFifo__Fv())); GXSetCPUFifo(sdkFifo); }
    if (wrapped==1) ++layerField<u16>(f,0xac);
    updateMarkedLayerFifoUsage(f);
    GXResetWriteGatherPipe(); GSgfxRenderWaitData wait; GSgfxRenderWaitInit__FP19GSgfxRenderWaitData(&wait);
    while (sdkFifoIsFull(reinterpret_cast<u8*>(sdkFifo))==1) {
        GSgfxRenderWaitTick__FP19GSgfxRenderWaitData(&wait);
    }
    GSgfxRenderWaitExit__FP19GSgfxRenderWaitData(&wait);
}

static inline void waitLayerFifo(void* record) {
    GSgfxRenderWaitData wait;
    GXResetWriteGatherPipe();
    GSgfxRenderWaitInit__FP19GSgfxRenderWaitData(&wait);
    while (fifoIsFull((u8*)record) == 1) {
        GSgfxRenderWaitTick__FP19GSgfxRenderWaitData(&wait);
    }
    GSgfxRenderWaitExit__FP19GSgfxRenderWaitData(&wait);
}

static inline void saveLayerFifo(BlendRecord* record, GSgfx_GCFifoObj* object, u32& wrapped) {
    volatile u32 status;
    GXSaveCPUFifo(sdk(object));
    status = *(volatile u32*)0xcc003014;
    wrapped = (status >> 26) & 1;
    if (wrapped == 1) {
        GXSetCPUFifo(sdk(GSgfxGPUGetImmediateFifo__Fv()));
        GXSetCPUFifo(sdk(object));
    }
    if (wrapped == 1) ++record->wrapCount;
}

static inline void updateLayerFifo(void* fifo) {
    BlendRecord* record = static_cast<BlendRecord*>(fifo);
    GSgfx_GCFifoObj* object = &record->fifoObject;
    u32 wrapped;
    u32 used;
    u32 start;
    u32 write;

    saveLayerFifo(record, object, wrapped);

    start = (u32)record->start;
    if (!start) {
        used = 0;
    } else {
        write = (u32)record->fifoObject.write;
        if (write >= start) {
            used = write - start;
            used += record->wrapCount * record->size;
        } else {
            used = (u32)record->buffer + record->size - start;
            used += write - (u32)record->buffer;
            if (record->wrapCount == 0) {
                GSlogWrite("fifo wrap check flag failure!\n");
                GSlogWrite("ptr  =%08X, size =%08X\n", record->buffer, record->size);
                GSlogWrite("start=%08X, write=%08X\n", record->start, write);
                GSlogWrite("reg  =%08X\n", *(volatile u32*)0xcc003014);
                ++record->wrapCount;
            }
            used += (record->wrapCount - 1) * record->size;
        }
    }
    layerField<u32>(record, 0xb4) = used;
    if (layerField<u32>(record, 0xb4) > layerField<u32>(record, 0xb8)) {
        layerField<u32>(record, 0xb8) = layerField<u32>(record, 0xb4);
    }
    if (layerField<u32>(record, 0xb4) >= record->size) record->overflow = 1;
    waitLayerFifo(fifo);
}

// MWCC allocates the FIFO write pointer and byte count differently on submission.
static inline void updateRenderFifo(void* fifo) {
    BlendRecord* record = static_cast<BlendRecord*>(fifo);
    u32 wrapped;
    GSgfx_GCFifoObj* object = &record->fifoObject;

    saveLayerFifo(record, object, wrapped);
    updateMarkedLayerFifoUsage(static_cast<u8*>(fifo));
    waitLayerFifo(fifo);
}

static inline void findLayerByID(s32 id, LayerNode*& result) {
    // Redirects and the public lookup accept -1 or a registered layer ID.
    if (id == -1)
        result = 0;
    else if (id < 16)
        result = _layerIDTable[id];
}

static inline void clearLayerPassRedirect(BlendRecord* source) {
    LayerNode* destination;
    findLayerByID(layerField<s32>(source, 0x98), destination);
    GraphicsLayerState* layer = reinterpret_cast<GraphicsLayerState*>(destination);
    BlendRecord* target = &layer->blendRecords[layerField<s32>(source, 0x9c)];
    void** link = layerField<s32>(source, 0xa0) == 1
        ? &layerField<void*>(target, 0xa4) : &layerField<void*>(target, 0xa8);
    layerField<u8>(source, 0x94) = 0;
    layerField<s32>(source, 0x98) = -1;
    layerField<s32>(source, 0x9c) = 2;
    layerField<s32>(source, 0xa0) = 0;
    *link = 0;
}

extern "C" {
LayerNode* GSgfxLayerGetLayerList() { return _layerBottom; }

LayerNode* GetLayerList__10GSgfxLayerFv() { return _layerBottom; }

void GSgfxLayerUpdateActiveFifoStats__Fv() {
    void* fifo;
    if (gsgfx_gpu_mode==1 || (fifo=gsgfx_layer_activeFifo)==0) return;
    updateLayerFifo(fifo);
}

}

GSgfxLayer::GSgfxLayer(GSgfxLayerID layerID, char* layerName, u32 opaqueSize, u32 translucentSize,
                       u32 matrixCount, GSgfxLayerType type) {
    if (!opaqueSize && !translucentSize) return;
    if (!layerName || GSgfxLayerFindByName(layerName)) return;
    if (!matrixCount) return;

    id = layerID;
    flags = 7;
    layerField<u8>(this, 0x19b3) = 1;
    layerField<s32>(this, 0x2c) = 0;
    SetLayerType__10GSgfxLayerF14GSgfxLayerType(this, type);
    layerField<s32>(this, 0x1994) = 2;

    u32 count = strlen(layerName) + 1;
    if (count > sizeof(name)) count = sizeof(name);
    memcpy(name, layerName, count);
    name[count - 1] = 0;

    CreateFifo__10GSgfxLayerF14GSgfxLayerPassUl(this, 0, opaqueSize);
    CreateFifo__10GSgfxLayerF14GSgfxLayerPassUl(this, 1, translucentSize);
    LoadHWState__10GSgfxLayerFv(this);
    GSgfx_GCInitState();
    memset(reinterpret_cast<u8*>(this) + 0x30, 0, 0x1678);
    layerField<GSgfxMatrixStack*>(this, 0x19a0) = new GSgfxMatrixStack(matrixCount);

    if (!_layerBottom) {
        _layerBottom = this;
        next = 0;
    } else {
        LayerNode* tail = _layerBottom;
        while (tail->next) tail = tail->next;
        next = tail->next;
        tail->next = this;
    }

    layerField<void*>(this, 0x199c) = 0;
    layerField<s32>(this, 0x1998) = 0x98;
    layerField<void*>(this, 0x19a4) = 0;
    layerField<s32>(this, 0x19a8) = 0;
    memset(reinterpret_cast<u8*>(this) + 0x19b4, 0, 0x20);
    PrepareNextFrame__10GSgfxLayerFv(this);
    if (layerField<void*>(this, 0x1818)) selectLayerPass(reinterpret_cast<GraphicsLayerState*>(this), 0);
    else selectLayerPass(reinterpret_cast<GraphicsLayerState*>(this), 1);
    _layerIDTable[id] = this;
}

GSgfxLayer::~GSgfxLayer() {
    GraphicsLayerState* state = reinterpret_cast<GraphicsLayerState*>(this);
    GSgfxRenderWaitForDrawComplete__Fv();
    if (state->blendRecords[0].buffer && layerField<u8>(&state->blendRecords[0], 0x94))
        clearLayerPassRedirect(&state->blendRecords[0]);
    if (state->blendRecords[1].buffer && layerField<u8>(&state->blendRecords[1], 0x94))
        clearLayerPassRedirect(&state->blendRecords[1]);
    SetLayerType__10GSgfxLayerF14GSgfxLayerType(this, 0);
    SetTextureCopy__10GSgfxLayerFP9GStexturebPUc(this, 0, false, 0);
    if (_layerBottom == this) {
        _layerBottom = next;
    } else {
        LayerNode* previous = _layerBottom;
        while (previous && previous->next != this)
            previous = previous->next;
        previous->next = next;
    }
    BlendRecord* fifo = static_cast<BlendRecord*>(gsgfx_layer_activeFifo);
    if (fifo && (fifo == &state->blendRecords[0] || fifo == &state->blendRecords[1])) {
        updateLayerFifo(fifo);
        GXSetCPUFifo(sdk(GSgfxGPUGetImmediateFifo__Fv()));
        gsgfx_layer_activeFifo = 0;
    }
    if (_layerStateLastHWState == reinterpret_cast<u8*>(this) + 0x30)
        _layerStateLastHWState = 0;
    delete state->matrixStack;
    _layerIDTable[id] = 0;
    if (state->blendRecords[0].buffer) {
        GSmemFree(state->blendRecords[0].buffer);
        state->blendRecords[0].buffer = 0;
    }
    if (state->blendRecords[1].buffer) {
        GSmemFree(state->blendRecords[1].buffer);
        state->blendRecords[1].buffer = 0;
    }
}

extern "C" {

void CreateFifo__10GSgfxLayerF14GSgfxLayerPassUl(void* layer,s32 pass,u32 bytes) {
    u8* fifo=static_cast<u8*>(layer)+0x1818+pass*0xbc;
    layerField<void*>(fifo,0)=0; layerField<u32>(fifo,4)=0; memset(fifo+8,0,0x80);
    s32 id=layerField<s32>(layer,0x28);
    if (id<8) layerField<u32>(fifo,0x90)=_layerPerfColor[id];
    else layerField<u32>(fifo,0x90)=_layerPerfUserColor;
    layerField<u16>(fifo,0xac)=0; layerField<u16>(fifo,0xae)=0;
    layerField<u32>(fifo,0xb0)=0; layerField<u32>(fifo,0xb4)=0; layerField<u32>(fifo,0xb8)=0;
    layerField<void*>(fifo,0x88)=0; layerField<void*>(fifo,0x8c)=0;
    layerField<u8>(fifo,0x94)=0; layerField<s32>(fifo,0x98)=-1;
    layerField<s32>(fifo,0x9c)=2; layerField<s32>(fifo,0xa0)=0;
    layerField<void*>(fifo,0xa4)=0; layerField<void*>(fifo,0xa8)=0;
    if (bytes) {
        layerField<u32>(fifo,4)=(bytes+31)&~31u;
        layerField<void*>(fifo,0)=GSmemAlloc(layerField<u32>(fifo,4));
        DCFlushRange(layerField<void*>(fifo,0),layerField<u32>(fifo,4));
        GSgfxGPUInitFifoBase__FP15GSgfx_GCFifoObjPvUl(reinterpret_cast<GSgfx_GCFifoObj*>(fifo+8),layerField<void*>(fifo,0),layerField<u32>(fifo,4));
        GXInitFifoPtrs(reinterpret_cast<GXFifoObj*>(fifo+8),layerField<void*>(fifo,0),layerField<void*>(fifo,0));
        if (gsgfx_gpu_mode==0) { gsgfx_layer_activeFifo=fifo; GSgfxGPUEnterBufferedMode__FP15GSgfx_GCFifoObj(fifo+8); }
    }
}

void SetLayerType__10GSgfxLayerF14GSgfxLayerType(void *arg0, s32 arg1) {
    s32 temp_r0;
    u16 temp_r3;
    u16 temp_r3_2;
    u16 temp_r3_4;
    u16 temp_r3_5;
    u16 temp_r3_7;
    void* temp_r3_3;
    void* temp_r3_6;
    u8 var_r31;
    u8 var_r30;
    u8 var_r3;
    u8 var_r4;

    var_r31 = 0;
    var_r30 = 0;
    var_r4 = 0;
    temp_r0 = layerField<u32>(arg0, 0x2C);
    var_r3 = 0;
    if (arg1 != temp_r0) {
        switch (temp_r0) {                          /* switch 1; irregular */
        case 1:                                     /* switch 1 */
            var_r31 = 1;
            var_r3 = 1;
            break;
        case 4:                                     /* switch 1 */
            var_r3 = 1;
            break;
        }
        switch (arg1) {                             /* switch 2; irregular */
        case 1:                                     /* switch 2 */
            var_r30 = 1;
            layerField<float>(arg0, 0x19BC) = 0.0f;
            var_r4 = 1;
            layerField<float>(arg0, 0x19C0) = 0.5f;
            layerField<float>(arg0, 0x19C4) = 0.0f;
            layerField<float>(arg0, 0x19C8) = 0.0f;
            layerField<float>(arg0, 0x19CC) = 0.5f;
            layerField<float>(arg0, 0x19D0) = 0.0f;
            layerField<u8>(arg0, 0x19B8) = 0;
            break;
        case 4:                                     /* switch 2 */
            var_r4 = 1;
            break;
        }
        if ((var_r3 != 0) && (var_r4 == 0)) {
            if (--fbTexRefCount__10GSgfxLayer == 0) {
                GStextureFree(fbTexPtr__10GSgfxLayer);
                fbTexPtr__10GSgfxLayer = 0;
            }
            goto block_22;
        }
        if ((var_r3 == 0) && (var_r4 != 0)) {
            if (++fbTexRefCount__10GSgfxLayer == 1) {
                temp_r3_3 = GStextureCreate(0, 0, 0x45, 0, 0);
                fbTexPtr__10GSgfxLayer = temp_r3_3;
                if (temp_r3_3 == 0) {
                    layerField<u32>(arg0, 0x2C) = 0;
                    fbTexRefCount__10GSgfxLayer = 0;
                    return;
                }
            }
        }
block_22:
        if ((var_r31 != 0) && (var_r30 == 0)) {
            if (--distTexRefCount__10GSgfxLayer == 0) {
                GStextureFree(distTexPtr__10GSgfxLayer);
                distTexPtr__10GSgfxLayer = 0;
            }
            goto block_32;
        }
        if ((var_r31 == 0) && (var_r30 != 0) && (++distTexRefCount__10GSgfxLayer == 1) && (temp_r3_6 = GStextureCreate(0, 0, 0xA3, 0, 0), distTexPtr__10GSgfxLayer = temp_r3_6, ((temp_r3_6 == 0) != 0))) {
            layerField<u32>(arg0, 0x2C) = 0;
            distTexRefCount__10GSgfxLayer = 0;
            if (--fbTexRefCount__10GSgfxLayer == 0) {
                GStextureFree(fbTexPtr__10GSgfxLayer);
                fbTexPtr__10GSgfxLayer = 0;
            }
        } else {
block_32:
            layerField<u32>(arg0, 0x2C) = arg1;
        }
    }
}

void* GetFBTexture__10GSgfxLayerFv() { return fbTexPtr__10GSgfxLayer; }

void SetPriority__10GSgfxLayerF16GSgfxLayerOffsetP10GSgfxLayer(void* object,s32 offset,void* relative) {
    LayerNode* layer=static_cast<LayerNode*>(object); LayerNode* other=static_cast<LayerNode*>(relative);
    LayerNode* p;
    if (_layerBottom==layer) _layerBottom=layer->next;
    else for (p=_layerBottom;p;p=p->next) if (p->next==layer) { p->next=layer->next; break; }
    switch (offset) {
    case 1:
        p=_layerBottom;
        if (!p || p==other) { _layerBottom=layer; layer->next=p; return; }
        for (;p->next;p=p->next) if (p->next==other) break;
        layer->next=p->next; p->next=layer; return;
    case 2:
        for (p=_layerBottom;p;p=p->next) if (p==other) { layer->next=p->next; p->next=layer; return; }
        return;
    case 3: layer->next=_layerBottom; _layerBottom=layer; return;
    case 4:
        p=_layerBottom; layer->next=0;
        if (!p) { _layerBottom=layer; return; }
        while (p->next) p=p->next;
        p->next=layer; return;
    case 0: return;
    }
}

void SetLayerVisibility__10GSgfxLayerFb(void *arg0, bool arg1) {
    u8 temp_r4;

    if (arg1 == 1) {
        layerField<u8>(arg0, 0x19B3) = (u8) (layerField<u8>(arg0, 0x19B3) + 1);
        return;
    }
    temp_r4 = layerField<u8>(arg0, 0x19B3);
    if (temp_r4 != 0) {
        layerField<u8>(arg0, 0x19B3) = (u8) (temp_r4 - 1);
    }
}

s32 IsLayerVisible__10GSgfxLayerFv(void *arg0) {
    return layerField<u32>(arg0, 0x4) & 1;
}

void SetPassVisibility__10GSgfxLayerFbb(void *arg0, bool arg1, bool arg2) {
    if (arg1 == 1) {
        layerField<u32>(arg0, 0x4) = (s32) (layerField<u32>(arg0, 0x4) | 2);
    } else {
        layerField<u32>(arg0, 0x4) = (s32) (layerField<u32>(arg0, 0x4) & 0xFFFFFFFD);
    }
    if (arg2 == 1) {
        layerField<u32>(arg0, 0x4) = (s32) (layerField<u32>(arg0, 0x4) | 4);
        return;
    }
    layerField<u32>(arg0, 0x4) = (s32) (layerField<u32>(arg0, 0x4) & 0xFFFFFFFB);
}

void SetClearFlags__10GSgfxLayerFbbb(void *arg0, u8 arg1, u8 arg2, u8 arg3) {
    layerField<u32>(arg0, 0x4) = (s32) (layerField<u32>(arg0, 0x4) & 0xFFFFFFC7);
    if (arg1 != 0) {
        layerField<u32>(arg0, 0x4) = (s32) (layerField<u32>(arg0, 0x4) | 8);
    }
    if (arg2 != 0) {
        layerField<u32>(arg0, 0x4) = (s32) (layerField<u32>(arg0, 0x4) | 0x10);
    }
    if (arg3 != 0) {
        layerField<u32>(arg0, 0x4) = (s32) (layerField<u32>(arg0, 0x4) | 0x20);
    }
}

void SetWantClearFlags__10GSgfxLayerFbbb(void *arg0, bool arg1, bool arg2, bool arg3) {
    layerField<u32>(arg0, 0x4) = (s32) (layerField<u32>(arg0, 0x4) & 0xFFFFFE3F);
    if (arg1 != 0) {
        layerField<u32>(arg0, 0x4) = (s32) (layerField<u32>(arg0, 0x4) | 0x40);
    }
    if (arg2 != 0) {
        layerField<u32>(arg0, 0x4) = (s32) (layerField<u32>(arg0, 0x4) | 0x80);
    }
    if (arg3 != 0) {
        layerField<u32>(arg0, 0x4) = (s32) (layerField<u32>(arg0, 0x4) | 0x100);
    }
}

void SetTextureCopy__10GSgfxLayerFP9GStexturebPUc(void* layer,void* texture,bool copy,u8* params) {
    if (!texture) {
        layerField<u32>(layer,4)&=~0x200;
        if (fbTexPtr__10GSgfxLayer && layerField<void*>(layer,0x19a4)==fbTexPtr__10GSgfxLayer) {
            if (--fbTexRefCount__10GSgfxLayer==0) { GStextureFree(fbTexPtr__10GSgfxLayer); fbTexPtr__10GSgfxLayer=0; }
        }
        layerField<void*>(layer,0x19a4)=0;
    } else {
        if ((u32)texture==0xfefefefe) {
            if (++fbTexRefCount__10GSgfxLayer==1) {
                fbTexPtr__10GSgfxLayer=GStextureCreate(0,0,0x45,0,0);
                if (!fbTexPtr__10GSgfxLayer) { fbTexRefCount__10GSgfxLayer=0; return; }
            }
            texture=fbTexPtr__10GSgfxLayer;
        }
        layerField<u32>(layer,4)|=0x200; layerField<void*>(layer,0x19a4)=texture;
    }
    if (!copy) layerField<u32>(layer,0x19a8)=0;
    else if (!params) layerField<u32>(layer,0x19a8)=1;
    else { layerField<u32>(layer,0x19a8)=2; memcpy(&layerField<u8>(layer,0x19ac),params,7); }
}

void* GetTextureCopy__10GSgfxLayerFv(void *arg0) {
    if (layerField<u32>(arg0, 0x4) & 0x200) {
        return layerField<void*>(arg0, 0x19A4);
    }
    return 0;
}

void GetFifoSize__10GSgfxLayerFPUlPUl(void *arg0, s32 *arg1, s32 *arg2) {
    if (arg1 != NULL) {
        *arg1 = layerField<u32>(arg0, 0x181C);
    }
    if (arg2 != NULL) {
        *arg2 = layerField<u32>(arg0, 0x18D8);
    }
}

#pragma scheduling off
void GSgfxLayerInit__Fv() {
    _layerIDTable[0]=0; _layerIDTable[1]=0; _layerIDTable[2]=0; _layerIDTable[3]=0;
    _layerIDTable[4]=0; _layerIDTable[5]=0; _layerIDTable[6]=0; _layerIDTable[7]=0;
    _layerIDTable[8]=0; _layerIDTable[9]=0; _layerIDTable[10]=0; _layerIDTable[11]=0;
    _layerIDTable[12]=0; _layerIDTable[13]=0; _layerIDTable[14]=0;
    _layerBottom=0; _layerIDTable[15]=0; gsgfx_layer_inPrimitive=0;
}
#pragma scheduling reset

LayerNode* GSgfxLayerFindByName(char* name) {
    for (LayerNode* p=_layerBottom;p;p=p->next) {
        char local[32];
        if ((s32)((u8)strlen(p->name)+1)<=32) memcpy(local,p->name,(u8)strlen(p->name)+1);
        else { memcpy(local,p->name,31); local[31]=0; }
        if (stricmp(local,name)==0) return p;
    }
    return 0;
}

s32 GSgfxLayerFindByName_C(char* name) {
    LayerNode* p=GSgfxLayerFindByName(name);
    if (p==0) { return -1; } else { return p->id; }
}

LayerNode* GSgfxLayerFindByID(s32 id) {
    LayerNode* result;
    findLayerByID(id, result);
    return result;
}

void GSgfxLayerSetActive(s32 id) { if (id<16) gsgfxState->layer=_layerIDTable[id]; }

s32 GSgfxLayerGetActive() {
    for (s32 i=0;i<16;i++) if (_layerIDTable[i]==gsgfxState->layer) return i;
    return -1;
}

void MarkAndInvalidate__10GSgfxLayerFv(void* layer) {
    u32 wrapped;
    {
        u8* fifo=static_cast<u8*>(layer)+0x1818;
        if (layerField<void*>(fifo,0)) {
            if (reinterpret_cast<GXFifoObj*>(fifo+8)==GXGetCPUFifo()) updateMarkedLayerFifo(fifo,wrapped);
            layerField<void*>(fifo,0x88)=layerField<void*>(fifo,0x20);
        }
    }
    {
        u8* fifo=static_cast<u8*>(layer)+0x18d4;
        if (layerField<void*>(fifo,0)) {
            if (reinterpret_cast<GXFifoObj*>(fifo+8)==GXGetCPUFifo()) updateMarkedLayerFifo(fifo,wrapped);
            layerField<void*>(fifo,0x88)=layerField<void*>(fifo,0x20);
        }
    }

    layerField<u32>(layer,0x18c8)=layerField<u32>(layer,0x18cc);
    layerField<u32>(layer,0x1984)=layerField<u32>(layer,0x1988);
    layerField<u16>(layer,0x18c4)=0; layerField<u16>(layer,0x18c6)=0;
    layerField<u16>(layer,0x1980)=0; layerField<u16>(layer,0x1982)=0;
    InvalidateState__10GSgfxLayerFv(layer);
    u8 value=layerField<s32>(layer,0x2c)!=1 ? layerField<u8>(layer,0x16a7)!=0 : 0;
    layerField<u8>(layer,0x16a7)=value;
    layerField<u32>(layer,0x170c)|=0x40; layerField<u32>(layer,0x17c4)|=0x40;
    if (value) {
        layerField<u32>(layer,0x170c)|=0x200; layerField<u32>(layer,0x17c4)|=0x200;
        if (layerField<u8>(layer,0x16a6)) { layerField<u32>(layer,0x170c)|=0x100; layerField<u32>(layer,0x17c4)|=0x100; }
    }
    layerField<u32>(layer,0x16a8)|=0x40; layerField<u32>(layer,0x1760)|=0x40;
}

void SetupFifo__10GSgfxLayerFv(void* object) {
    GraphicsLayerState* layer = static_cast<GraphicsLayerState*>(object);
    if (gsgfx_gpu_mode == 2 && gsgfx_layer_activeFifo != layer->currentBlend) {
        GSgfxLayerUpdateActiveFifoStats__Fv();
        GXSetCPUFifo(sdk(&layer->currentBlend->fifoObject));
        gsgfx_layer_activeFifo = layer->currentBlend;
        gsgfxState->layer = layer;
    }
}

void SetPassRedirect__10GSgfxLayerF14GSgfxLayerPassbP10GSgfxLayer14GSgfxLayerPass16GSgfxLayerOffset(void* layer,s32 pass,bool enabled,LayerNode* other,s32 otherPass,s32 offset) {
    if (enabled==1) {
        u8* fifo=static_cast<u8*>(layer)+0x1818+pass*0xbc;
        u8* target=reinterpret_cast<u8*>(other)+0x1818+otherPass*0xbc;
        void** link=offset==1 ? &layerField<void*>(target,0xa4) : &layerField<void*>(target,0xa8);
        layerField<u8>(fifo,0x94)=1; layerField<s32>(fifo,0x98)=other->id;
        layerField<s32>(fifo,0x9c)=otherPass; layerField<s32>(fifo,0xa0)=offset; *link=fifo; return;
    }
    if (layerField<void*>((u8*)layer+0x1818,pass*0xbc)) {
        u8* fifo=static_cast<u8*>(layer)+0x1818+pass*0xbc;
        if (layerField<u8>(fifo,0x94)) {
            LayerNode* targetLayer=GSgfxLayerFindByID(layerField<s32>(fifo,0x98));
            u8* target=reinterpret_cast<u8*>(targetLayer)+0x1818+layerField<s32>(fifo,0x9c)*0xbc;
            void** link=layerField<s32>(fifo,0xa0)==1 ? &layerField<void*>(target,0xa4) : &layerField<void*>(target,0xa8);
            layerField<u8>(fifo,0x94)=0; layerField<s32>(fifo,0x98)=-1;
            layerField<s32>(fifo,0x9c)=2; layerField<s32>(fifo,0xa0)=0; *link=0;
        }
    }
}

void PrerenderPass__10GSgfxLayerF14GSgfxLayerPass(GraphicsLayerState* layer, s32 pass) {
    BlendRecord* active;
    BlendRecord* fifo;
    u32 visible;
    if (layer->blendRecords[pass].buffer) {
        visible = 5;
        if (pass == 0) visible = 3;
        if (visible == (visible & layerField<u32>(layer, 4))) {
            selectLayerPass(layer, pass);
            SetupFifo__10GSgfxLayerFv(layer);
            GSgfxRenderModuleDoRender__FP10GSgfxLayer14GSgfxLayerPass(layer, pass);
            return;
        }
        fifo = &layer->blendRecords[pass];
        if (fifo == (active = static_cast<BlendRecord*>(gsgfx_layer_activeFifo))) {
            updateLayerFifo(active);
        }
        GSgfxGPUSetFifoWritePtr__FP15GSgfx_GCFifoObjPv(&fifo->fifoObject, layer->blendRecords[pass].start);
        layer->blendRecords[pass].end = layer->blendRecords[pass].start;
        layer->blendRecords[pass].wrapCount = 0;
        layer->blendRecords[pass].overflow = 0;
        InvalidateState__10GSgfxLayerFv(layer);
    }
}

static inline void getWantClearFlags(void* layer, bool* color, bool* alpha, bool* depth) {
    if (color) *color = (layerField<u32>(layer,4) >> 6) & 1;
    if (alpha) *alpha = (layerField<u32>(layer,4) >> 7) & 1;
    if (depth) *depth = (layerField<u32>(layer,4) >> 8) & 1;
}
static inline void getNextClearFlags(void* layer, bool* color, bool* alpha, bool* depth) {
    LayerNode* next = layerField<LayerNode*>(layer,0);
    bool c, a, d;
    if (!next) { c = false; a = false; d = false; }
    else {
        bool wc, wa, wd;
        getWantClearFlags(next, &wc, &wa, &wd);
        c = (u8)((layerField<u32>(layer,4) & 8) || wc) != 0;
        a = (u8)((layerField<u32>(layer,4) & 0x10) || wa) != 0;
        d = (u8)((layerField<u32>(layer,4) & 0x20) || wd) != 0;
    }
    if (color) *color = c;
    if (alpha) *alpha = a;
    if (depth) *depth = d;
}

void Prerender__10GSgfxLayerFv(void* layer) {
    PrerenderPass__10GSgfxLayerF14GSgfxLayerPass(static_cast<GraphicsLayerState*>(layer),0);
    PrerenderPass__10GSgfxLayerF14GSgfxLayerPass(static_cast<GraphicsLayerState*>(layer),1);
    bool color,alpha,depth;
    getNextClearFlags(layer, &color, &alpha, &depth);
    if (layerField<void*>(layer,0x18d4)) selectLayerPass(static_cast<GraphicsLayerState*>(layer),1);
    else selectLayerPass(static_cast<GraphicsLayerState*>(layer),0);
    if (layerField<u32>(layer,4)&1) switch (layerField<s32>(layer,0x2c)) {
    case 1: EffectDistortion__10GSgfxLayerFv(layer); break;
    case 0: break;
    case 4: break;
    }
    if (layerField<u32>(layer,4)&0x200) switch (layerField<s32>(layer,0x19a8)) {
    case 0: EffectTextureCopy__10GSgfxLayerFP9GStexturebPUcbbb(layer,layerField<void*>(layer,0x19a4),0,0,color,alpha,depth); return;
    case 1: EffectTextureCopy__10GSgfxLayerFP9GStexturebPUcbbb(layer,layerField<void*>(layer,0x19a4),1,0,color,alpha,depth); return;
    case 2: EffectTextureCopy__10GSgfxLayerFP9GStexturebPUcbbb(layer,layerField<void*>(layer,0x19a4),1,static_cast<u8*>(layer)+0x19ac,color,alpha,depth); return;
    }
    else EffectScreenClear__10GSgfxLayerFbbb(layer,color,alpha,depth);
}

static inline bool isEmptyFifoBlock(const u32* words, u32 bytes) {
    if (bytes == 0) return true;
    if (bytes != 32) return false;

    u32 combined = 0;
    for (u32 i = 0; i < 8; ++i) {
        combined |= words[i];
    }
    return combined == 0;
}

#pragma push
#pragma opt_unroll_loops off
void SendFifoToRenderer__10GSgfxLayerFP15_gsgfxLayerFifo(void* layer,void* object) {
    u8* fifo=static_cast<u8*>(object);
    if (layerField<void*>(fifo,0)) {
        if (reinterpret_cast<GXFifoObj*>(fifo+8)==GXGetCPUFifo()) updateRenderFifo(fifo);
        layerField<void*>(fifo,0x8c)=layerField<void*>(fifo,0x20);
    }
    u32* begin = layerField<u32*>(fifo, 0x88);
    u32 bytes = static_cast<u8*>(layerField<void*>(fifo, 0x8c)) - reinterpret_cast<u8*>(begin);
    if (isEmptyFifoBlock(begin, bytes) == true) {
        GSgfxGPUSetFifoWritePtr__FP15GSgfx_GCFifoObjPv(reinterpret_cast<GSgfx_GCFifoObj*>(fifo+8),begin);
        layerField<void*>(fifo,0x8c)=layerField<void*>(fifo,0x88);
        layerField<u16>(fifo,0xac)=0; layerField<u16>(fifo,0xae)=0;
    }
    updateLayerFifoUsage(fifo);
    if (layerField<u16>(fifo,0xae)==1) {
        GSlogWrite("fifo overflow in [%s]: %s pass", static_cast<LayerNode*>(layer)->name,
                   layerField<s32>(layer, 0x1994) == 0 ? "opaque" : "xluc");
        return;
    }
    void* start=layerField<void*>(fifo,0x88);
    for (s32 i=0;i<4;i++) {
        u8* entry=static_cast<u8*>(layer)+0x19d4+i*0x10;
        void (*callback)(void*)=layerField<void(*)(void*)>(entry,8);
        if (!callback) break;
        if (static_cast<u8*>(layer)+0x1818+layerField<s32>(entry,0)*0xbc==fifo) {
            GSgfxRenderAddToFifoList__FP15GSgfx_GCFifoObjPvPvUlPFPv_vPv(fifo+8,start,layerField<void*>(entry,4),layerField<u32>(fifo,0x90),callback,layerField<void*>(entry,0xc));
            start=layerField<void*>(entry,4);
        }
    }
    GSgfxRenderAddToFifoList__FP15GSgfx_GCFifoObjPvPvUlPFPv_vPv(fifo+8,start,layerField<void*>(fifo,0x8c),layerField<u32>(fifo,0x90),0,0);
}
#pragma pop

#pragma auto_inline off
void BuildRenderListPass__10GSgfxLayerF14GSgfxLayerPass(void* layer,s32 pass) {
    u8* fifo=static_cast<u8*>(layer)+0x1818+pass*0xbc;
    if (layerField<void*>(fifo,0xa4)) SendFifoToRenderer__10GSgfxLayerFP15_gsgfxLayerFifo(layer,layerField<void*>(fifo,0xa4));
    if (layerField<void*>((u8*)layer+0x1818,pass*0xbc) && !layerField<u8>(fifo,0x94)) SendFifoToRenderer__10GSgfxLayerFP15_gsgfxLayerFifo(layer,fifo);
    if (layerField<void*>(fifo,0xa8)) SendFifoToRenderer__10GSgfxLayerFP15_gsgfxLayerFifo(layer,layerField<void*>(fifo,0xa8));
}

void BuildRenderList__10GSgfxLayerFv(void* layer) {
    BuildRenderListPass__10GSgfxLayerF14GSgfxLayerPass(layer,0);
    BuildRenderListPass__10GSgfxLayerF14GSgfxLayerPass(layer,1);
}
#pragma auto_inline reset

void PrepareNextFrame__10GSgfxLayerFv(void* layer) {
    MarkAndInvalidate__10GSgfxLayerFv(layer);
    switch (layerField<s32>(layer,0x2c)) {
    case 1: PrepareDistortion__10GSgfxLayerFv(layer); break;
    case 4: PrepareFBCopy__10GSgfxLayerFv(layer); break;
    case 0: break;
    }
    layerField<void*>(layer,0x19dc)=0; layerField<void*>(layer,0x19ec)=0;
    layerField<void*>(layer,0x19fc)=0; layerField<void*>(layer,0x1a0c)=0;
}

LayerNode* GSgfxLayerPrerender__Fv() {
    // No value is assigned for an empty list in the original implementation.
    LayerNode* p;
    LayerNode* last;
    GSgfxRenderModuleDoRenderFast__Fv();
    for (p=_layerBottom;p;p=p->next) {
        if (layerField<u8>(p,0x19b3)) layerField<u32>(p,4)|=1;
        else layerField<u32>(p,4)&=~1;
    }
    for (p=_layerBottom;p;p=p->next) { Prerender__10GSgfxLayerFv(p); last=p; }
    return last;
}

void GSgfxLayerBuildRenderList__Fv() {
    if (_layerBottom) {
        if (gsgfx_gpu_mode!=1 && gsgfx_layer_activeFifo) updateLayerFifo(gsgfx_layer_activeFifo);
        for (LayerNode* p=_layerBottom;p;p=p->next) BuildRenderList__10GSgfxLayerFv(p);
    }
}

void GSgfxLayerPrepareNextFrame__Fv() {
    if (_layerBottom) for (LayerNode* p=_layerBottom;p;p=p->next) PrepareNextFrame__10GSgfxLayerFv(p);
}

void GSgfxLayerInvalidateAll__Fv() {
    for (LayerNode* p=_layerBottom;p;p=p->next) InvalidateState__10GSgfxLayerFv(p);
}

void GSgfxLayerSetStatsRenderMode(u8 enabled) { _layerRenderStats=enabled; }

u8 GSgfxLayerGetStatsRenderMode() { return _layerRenderStats; }

}

extern "C" {
void GSprimSetRenderLayer__FP10GSgfxLayer(void*);
void GSprimSetQuadVertexOrder(s32);
void GSprimSetLineWidth(float);
void GSprimSetTextSize(float,float);
void GSprimSetTextWidth(float);
void GSprimSetTextColor(GXColor);
void GSprimDraw2DQuadWH(float,float,float,float,GXColor);
void GSprimDraw2DHLine(float,float,float,GXColor);
void GSprimWriteStr(float,float,const char*,...);
void GSprimWriteChar(float,float,char);
void GSmtx44Ortho(Mtx44,float,float,float,float,float,float);
}
extern Mtx mtxIdent;
extern "C" inline GXColor GSgfxPerfColorToGSgfxCol(u32 packed)
{
    static GXColor c;
    c.b = packed & 0xff;
    c.g = (packed >> 8) & 0xff;
    c.r = (packed >> 16) & 0xff;
    c.a = 255;
    return c;
}
struct LayerStatsRedirect { char marker; u8 pad[3]; LayerNode* target; s32 pass,order; };
ABI_SIZE(LayerStatsRedirect,0x10);
// Direct offset views keep this large overlay below the compiler's inline budget.
#define STATS_FIELD(type, base, offset) (*reinterpret_cast<type*>(reinterpret_cast<u8*>(base)+(offset)))
static inline void GetPassVisibility(LayerNode* layer, bool* opaque, bool* xluc) {
    if (opaque) *opaque=(STATS_FIELD(u32,layer,4)>>1)&1;
    if (xluc) *xluc=(STATS_FIELD(u32,layer,4)>>2)&1;
}
static inline void GetWantClearFlags(LayerNode* layer, bool* color, bool* alpha, bool* depth) {
    if (color) *color=(STATS_FIELD(u32,layer,4)>>6)&1;
    if (alpha) *alpha=(STATS_FIELD(u32,layer,4)>>7)&1;
    if (depth) *depth=(STATS_FIELD(u32,layer,4)>>8)&1;
}
static inline void GetClearFlags(LayerNode* layer, bool* color, bool* alpha, bool* depth) {
    u32 flags;
    bool d,a,c;
    LayerNode* next=layer->next;
    if (!next) {
        c=false; a=false; d=false;
    } else {
        bool nc,na,nd;
        GetWantClearFlags(next,&nc,&na,&nd);
        flags=STATS_FIELD(u32,layer,4);
        c=static_cast<u8>((flags&8) || nc);
        a=static_cast<u8>((flags&0x10) || na);
        d=static_cast<u8>((flags&0x20) || nd);
    }
    if (color) *color=c;
    if (alpha) *alpha=a;
    if (depth) *depth=d;
}
static inline void GetFifoUsage(LayerNode* layer, u32* opaque, u32* xluc) {
    if (opaque) { if (STATS_FIELD(void*,layer,0x1818)) *opaque=STATS_FIELD(u32,layer,0x18C8); else *opaque=0; }
    if (xluc) { if (STATS_FIELD(void*,layer,0x18D4)) *xluc=STATS_FIELD(u32,layer,0x1984); else *xluc=0; }
}
static inline void GetFifoPeak(LayerNode* layer, u32* opaque, u32* xluc) {
    if (opaque) { if (STATS_FIELD(void*,layer,0x1818)) *opaque=STATS_FIELD(u32,layer,0x18D0); else *opaque=0; }
    if (xluc) { if (STATS_FIELD(void*,layer,0x18D4)) *xluc=STATS_FIELD(u32,layer,0x198C); else *xluc=0; }
}
static inline bool GetPassRedirect(LayerNode* layer, s32 pass, LayerNode** target, s32* targetPass, s32* order) {
    u8* fifo=reinterpret_cast<u8*>(layer)+0x1818+pass*0xBC;
    if (!STATS_FIELD(void*,fifo,0)) return false;
    if (!STATS_FIELD(u8,fifo,0x94)) return false;
    if (target) {
        s32 id=STATS_FIELD(s32,fifo,0x98);
        LayerNode* found;
        if (id==-1) found=0;
        else if (id<16) found=_layerIDTable[id];
        *target=found;
    }
    if (targetPass) *targetPass=STATS_FIELD(s32,fifo,0x9C);
    if (order) *order=STATS_FIELD(s32,fifo,0xA0);
    return true;
}
static inline bool IsLayerVisible(LayerNode* layer) { return STATS_FIELD(u32,layer,4)&1; }
extern "C" void GSgfxLayerRenderStats__FP10GSgfxLayer(void* layer) {
    struct {
        LayerNode* next;
        LayerNode* target;
    } nodes;
    LayerStatsRedirect redirects[4]={
        {'#',{0,0,0},0,2,0}, {'$',{0,0,0},0,2,0},
        {'=',{0,0,0},0,2,0}, {'+',{0,0,0},0,2,0}
    };
    const GXColor background={32,32,32,192};
    volatile u32 usedOpaque,usedXluc,peakOpaque,peakXluc;
    u32 used;
    u32 sizeOpaque,sizeXluc;
    const GXColor inactive={96,96,96,255};
    const GXColor empty={160,160,160,255};
    const GXColor white={255,255,255,255};
    const GXColor yellow={255,255,0,255};
    const GXColor red={224,64,64,255};
    if (!_layerRenderStats) return;
    s32 redirectCount=0;
    GSprimSetRenderLayer__FP10GSgfxLayer(layer);
    GSprimSetQuadVertexOrder(0);
    GSprimSetLineWidth(1.0f);
    GSprimSetTextSize(10.0f,10.0f);
    GSprimSetTextWidth(1.0f);
    GraphicsLayerState* state=static_cast<GraphicsLayerState*>(layer);
    state->blendMode=1; state->blendSource=4; state->blendDestination=5; state->logicOperation=5;
    state->pixelDirty|=1; state->dirty|=0x40; state->savedPixelDirty|=1; state->savedDirty|=0x40;
    Mtx44 projection;
    GSmtx44Ortho(projection,0.0f,480.0f,0.0f,640.0f,0.0f,-30000.0f);
    STATS_FIELD(s32,layer,0xD54)=1;
    STATS_FIELD(float,layer,0xD58)=projection[0][0];
    STATS_FIELD(float,layer,0xD5C)=projection[0][3];
    STATS_FIELD(float,layer,0xD60)=projection[1][1];
    STATS_FIELD(float,layer,0xD64)=projection[1][3];
    STATS_FIELD(float,layer,0xD68)=projection[2][2];
    STATS_FIELD(float,layer,0xD6C)=projection[2][3];
    GSgfxMatrixStack* matrixStack=state->matrixStack;
    memcpy(matrixStack->current->matrix,mtxIdent,sizeof(Mtx));
    matrixStack->current->flags|=1;
    STATS_FIELD(float,layer,0x1684)=0.0f;
    STATS_FIELD(float,layer,0x1688)=30000.0f;
    if (STATS_FIELD(u8,layer,0x16A7)) {
        if (STATS_FIELD(u8,layer,0x16A6)) { state->pixelDirty|=0x100; state->savedPixelDirty|=0x100; }
        state->pixelDirty|=0x40; state->dirty|=0x40; state->savedPixelDirty|=0x40; state->savedDirty|=0x40;
    }
    state->lineDirty|=0x20; state->dirty|=1; state->savedLineDirty|=0x20; state->savedDirty|=1;
    state->colorUpdate=1; state->alphaUpdate=0; state->depthBeforeTexture=0;
    state->pixelDirty|=4; state->dirty|=0x40; state->savedPixelDirty|=4; state->savedDirty|=0x40;
    state->depthEnable=0; state->depthCompare=3;
    state->pixelDirty|=8; state->dirty|=0x40; state->savedPixelDirty|=8; state->savedDirty|=0x40;
    state->alphaCompare0=7; state->alphaReference0=0; state->alphaCombine=0;
    state->alphaCompare1=7; state->alphaReference1=0; state->alphaDisabled=1;
    state->pixelDirty|=0x10; state->dirty|=0x40; state->savedPixelDirty|=0x10; state->savedDirty|=0x40;
    state->cullMode=0; state->cullDirty|=2; state->dirty|=2; state->savedCullDirty|=2; state->savedDirty|=2;
    STATS_FIELD(s32,layer,0xD90)=1; state->cullDirty|=4; state->dirty|=2; state->savedCullDirty|=4; state->savedDirty|=2;
    s32 id;
    s32 count=0;
    for (LayerNode* p=_layerBottom;p;p=p->next) ++count;
    GSprimDraw2DQuadWH(10.0f,22.0f,620.0f,12.0f*count+28.0f,background);
    GSprimSetTextColor(white);
    GSprimSetTextSize(10.0f,10.0f);
    GSprimWriteStr(25.0f,29.0f,"#"); GSprimWriteStr(50.0f,29.0f,"ID");
    GSprimWriteStr(85.0f,29.0f,"Name"); GSprimWriteStr(245.0f,29.0f,"TCAZ");
    GSprimWriteStr(295.0f,29.0f,"Opaque"); GSprimWriteStr(470.0f,29.0f,"Xluc");
    GSprimDraw2DHLine(20.0f,620.0f,42.0f,yellow);
    s32 row=0;
    float y;
    char name[32];
    for (LayerNode* p=_layerBottom;p;p=nodes.next,++row) {
        id=p->id;
        nodes.next=p->next;
        y=12.0f*row+47.0f;
        u32 packed=id<8 ? _layerPerfColor[id] : _layerPerfUserColor;
        GSprimDraw2DQuadWH(20.0f,y-1.0f,50.0f,12.0f,GSgfxPerfColorToGSgfxCol(packed));
        GSprimSetTextColor(white);
        GSprimWriteStr(25.0f,y,"%d",row); GSprimWriteStr(55.0f,y,"%d",id);
        bool opaqueVisible,xlucVisible;
        GetPassVisibility(p,&opaqueVisible,&xlucVisible);
        if (IsLayerVisible(p)!=true) { GSprimSetTextColor(inactive); opaqueVisible=false; xlucVisible=false; }
        GSprimSetTextSize(8.5f,10.0f);
        if ((s32)((u8)strlen(p->name)+1)<=19) memcpy(name,p->name,(u8)strlen(p->name)+1);
        else { memcpy(name,p->name,18); name[18]=0; }
        GSprimWriteStr(85.0f,y,"%s",name);
        GSprimSetTextSize(10.0f,10.0f);
        char status[5];
        status[0]=GetTextureCopy__10GSgfxLayerFv(p) ? 'O':'X';
        bool clearColor,clearAlpha,clearDepth;
        GetClearFlags(p,&clearColor,&clearAlpha,&clearDepth);
        if (clearColor==true) status[1]='O'; else status[1]='X';
        if (clearAlpha==true) status[2]='O'; else status[2]='X';
        if (clearDepth==true) status[3]='O'; else status[3]='X';
        if (nodes.next && IsLayerVisible(nodes.next)==true) {
            switch (STATS_FIELD(s32,nodes.next,0x2C)) {
            case 1: status[1]='+'; status[2]='+';
            case 4: status[0]='+'; break;
            }
        }
        status[4]=0;
        GSprimWriteStr(245.0f,y,status);
        GetFifoUsage(p,(u32*)&usedOpaque,(u32*)&usedXluc);
        GetFifoPeak(p,(u32*)&peakOpaque,(u32*)&peakXluc);
        GetFifoSize__10GSgfxLayerFPUlPUl(p,(s32*)&sizeOpaque,(s32*)&sizeXluc);
        float x=295.0f;
        if (GetPassRedirect(p,0,&redirects[redirectCount].target,&redirects[redirectCount].pass,&redirects[redirectCount].order)==true) {
            GSprimSetTextColor(red);
            GSprimWriteChar(x,y,redirects[redirectCount].marker);
            ++redirectCount; x+=11.0f;
        }
        GSprimSetTextColor(white);
        if (sizeOpaque) {
            if (opaqueVisible==false) GSprimSetTextColor(inactive);
            else if (!usedOpaque) GSprimSetTextColor(empty);
            used=usedOpaque;
            if (used) GSprimWriteStr(x,y,"%.1f/%dK (%dK)",used/1024.0f,static_cast<u32>(sizeOpaque/1024.0f),static_cast<u32>(peakOpaque/1024.0f+0.5f));
            else GSprimWriteStr(x,y,"---/%dK (%dK)",static_cast<u32>(sizeOpaque/1024.0f),static_cast<u32>(peakOpaque/1024.0f+0.5f));
        }
        x=470.0f;
        if (GetPassRedirect(p,1,&redirects[redirectCount].target,&redirects[redirectCount].pass,&redirects[redirectCount].order)==true) {
            GSprimSetTextColor(red);
            GSprimWriteChar(x,y,redirects[redirectCount].marker);
            ++redirectCount; x+=11.0f;
        }
        GSprimSetTextColor(white);
        if (sizeXluc) {
            if (xlucVisible==false) GSprimSetTextColor(inactive);
            else if (!usedXluc) GSprimSetTextColor(empty);
            used=usedXluc;
            if (used) GSprimWriteStr(x,y,"%.1f/%dK (%dK)",used/1024.0f,static_cast<u32>(sizeXluc/1024.0f),static_cast<u32>(peakXluc/1024.0f+0.5f));
            else GSprimWriteStr(x,y,"---/%dK (%dK)",static_cast<u32>(sizeXluc/1024.0f),static_cast<u32>(peakXluc/1024.0f+0.5f));
        }
    }
    if (redirectCount>0) {
        GSprimDraw2DQuadWH(10.0f,12.0f*row+50.0f,620.0f,12.0f*redirectCount+4.0f,background);
        y+=18.0f;
        for (s32 i=0;i<redirectCount;i++,y+=12.0f) {
            GSprimSetTextColor(red); GSprimWriteChar(40.0f,y,redirects[i].marker);
            GSprimSetTextColor(white);
            nodes.target=redirects[i].target;
            if ((s32)((u8)strlen(nodes.target->name)+1)<=19) memcpy(name,nodes.target->name,(u8)strlen(nodes.target->name)+1);
            else { memcpy(name,nodes.target->name,18); name[18]=0; }
            const char* pass=redirects[i].pass==0?"opaque":"xluc";
            const char* order=redirects[i].order==1?"before":"after";
            GSprimWriteStr(60.0f,y,"redirected %s: %s %s pass",order,name,pass);
        }
    }
}
#undef STATS_FIELD
