#include <game/pxdvs/GSAPI/GSgfxM/copyFilter.hpp>
#include "graphics_round1.h"
#include <dolphin/gx/GXVert.h>
// This revision's VI mode uses the original 0x3c-byte GX layout.
struct VideoMode { u32 tv; u16 width,height,xfbHeight,xOrigin,yOrigin,viWidth,viHeight; u8 pad12[2]; u32 xfbMode; u8 field,aa; u8 samples[12][2]; u8 filter[7]; u8 pad39[3]; };
enum videoXFBStatus {
    XfbUnused, XfbDisplayed, XfbQueued, XfbFree, XfbCopying
};
struct VideoBuffer { videoXFBStatus state; void *ptr; };
struct Viewport { float x,y,width,height,nearZ,farZ; };
struct VideoState { VideoMode mode; VideoBuffer buffers[3]; VideoBuffer * volatile displayed; volatile u8 count; u8 rate,field,pad5b; volatile u16 requestedHeight;u16 maxHeight; volatile s32 vsync; GSgfxVideoMode system; void(* volatile callback)(u32); s32 missed,presented; float elapsed,lastElapsed; u8 pad7c[4]; s64 lastTime; volatile s32 lockRate; volatile u8 lockCount; u8 lockActive; u8 pad8e[2]; s32 gamma,pixelFormat; float yScale; union { volatile GXColor color; u32 clearColorWord; }; u32 depth; u8 padA4[4]; };
ABI_SIZE(VideoMode,0x3c); ABI_OFF(VideoMode,samples,0x1a); ABI_OFF(VideoMode,filter,0x32);
ABI_SIZE(VideoBuffer,8); ABI_SIZE(Viewport,0x18); ABI_SIZE(VideoState,0xa8); ABI_OFF(VideoState,count,0x58); ABI_OFF(VideoState,lastTime,0x80); ABI_OFF(VideoState,color,0x9c);
struct ModeEntry { s32 id; GXRenderModeObj *ntsc,*pal,*eurgb,*mpal; };
ABI_SIZE(ModeEntry,0x14);
enum GSgfxVideoFrame { VideoHalfFrame, VideoFullFrame };
enum GSgfxVideoFilter { VideoFilterNone, VideoFilterSoft, VideoFilterAA };

static u8 _videoSetupRenderMode(GSgfxVideoMode mode, GSgfxVideoFrame frame, bool interlace,
                                GSgfxVideoFilter filter, bool progressive);
static void _videoUpdateViewport(bool noOffset);
static void _videoPostRetraceFunc(u32 count);
static void _videoPreRetraceFunc(u32 count);

extern "C" {
extern GXRenderModeObj GXPal264Ds,GXPal264DsAa,GXPal264Int,GXPal264IntAa,GXPal528Int,GXPal528IntDf,GXPal524IntAa,GXNtsc480ProgSoft;


void GSgfxSSGetViewportOffset__FPfPf(float*,float*);
void GSgfxVideoSetViewport__Fffffb(float,float,float,float,bool);
}
static ModeEntry _videoModeList[]={
 {1,&GXNtsc240Ds,&GXPal264Ds,&GXEurgb60Hz240Ds,&GXMpal240Ds},
 {2,&GXNtsc240DsAa,&GXPal264DsAa,&GXEurgb60Hz240DsAa,&GXMpal240DsAa},
 {3,&GXNtsc240Int,&GXPal264Int,&GXEurgb60Hz240Int,&GXMpal240Int},
 {4,&GXNtsc240IntAa,&GXPal264IntAa,&GXEurgb60Hz240IntAa,&GXMpal240IntAa},
 {5,&GXNtsc480Int,&GXPal528Int,&GXEurgb60Hz480Int,&GXMpal480Int},
 {6,&GXNtsc480IntDf,&GXPal528IntDf,&GXEurgb60Hz480IntDf,&GXMpal480IntDf},
 {7,&GXNtsc480IntAa,&GXPal524IntAa,&GXEurgb60Hz480IntAa,&GXMpal480IntAa},
 {8,&GXNtsc480Prog,0,0,0},{9,&GXNtsc480ProgSoft,0,0,0},{10,&GXNtsc480ProgAa,0,0,0},{0,0,0,0,0}
};
static VideoState _videoState; static Viewport _viewport; static u8 _videoDefaultFilter[7]={8,8,10,12,10,8,8};
static void (*volatile _videoOneShotPostCB)(void*);
static inline VideoBuffer* _videoFindXFBByPtr(void* pointer) {
    VideoState* video = &_videoState;
    for (s32 i = 0; i < _videoState.count; ++i) {
        if (video->buffers[i].ptr == pointer) {
            return &_videoState.buffers[i];
        }
    }
    return 0;
}

static inline VideoBuffer* _videoFindXFBByStatus(videoXFBStatus state) {
    VideoState* video = &_videoState;
    for (s32 i = 0; i < video->count; ++i) {
        if (video->buffers[i].state == state) {
            return &_videoState.buffers[i];
        }
    }
    return 0;
}

static inline void _videoApplyNewMode(bool unblack) {
    VISetBlack(1);
    VIConfigure((GXRenderModeObj*)&_videoState.mode);
    VIFlush();
    VIWaitForRetrace();
    VIWaitForRetrace();
    if (unblack == 1) {
        VISetBlack(0);
        VIFlush();
    }
}

static inline void _videoClearXFB(void* buffer, u32 bytes) {
    u32* pixel = static_cast<u32*>(buffer);
    u32 count = bytes / sizeof(*pixel);
    while (count != 0) {
        *pixel++ = 0x10801080;
        --count;
    }
    DCFlushRange(buffer, bytes);
}

static inline VideoBuffer* _videoFindFreeXFB(bool wait) {
    if (_videoState.count == 1) return 0;

    GSgfxRenderWaitData data;
    GSgfxRenderWaitInit__FP19GSgfxRenderWaitData(&data);
    for (;;) {
        BOOL interrupts = OSDisableInterrupts();
        VideoBuffer* buffer = _videoFindXFBByStatus(XfbFree);
        OSRestoreInterrupts(interrupts);
        if (buffer) {
            GSgfxRenderWaitExit__FP19GSgfxRenderWaitData(&data);
            return buffer;
        }
        if (!wait) {
            GSgfxRenderWaitExit__FP19GSgfxRenderWaitData(&data);
            return 0;
        }
        GSgfxRenderWaitTick__FP19GSgfxRenderWaitData(&data);
    }
}

inline VideoBuffer* freeBuffer(bool wait) {
    if (_videoState.count == 3) {
        bool copying = _videoFindXFBByStatus(XfbCopying) != 0;
        (void)copying;
    }
    return _videoFindFreeXFB(wait);
}

inline void copyParams(GCCopyDisplayInfo& p) {
    p.x = 0;
    p.y = 0;
    p.width = 640;
    p.height = 480;
    p.stride = 640;
    p.clamp = GX_CLAMP_TOP | GX_CLAMP_BOTTOM;
    p.frameToField = GX_COPY_PROGRESSIVE;
    p.gamma = static_cast<GXGamma>(_videoState.gamma);
    p.scale = _videoState.yScale;
    p.clear = 1;
    p.color.value = _videoState.clearColorWord;
    p.depth = _videoState.depth;
}
static inline void _videoCopyEFBToXFB(void* destination) {
    GCCopyDisplayInfo params;
    copyParams(params);
    GSgfx_GCWriteCopyFilter(_videoState.mode.aa, _videoState.mode.samples, 1, _videoState.mode.filter);
    GSgfx_GCWriteCopyDisp(&params, destination, 1, 1, 1);
}

extern "C" {
u32 GSgfxVideoBuildEFB2XFBCopy__FPvPv(void *cmd,void *xfb) {
    VideoBuffer *b=_videoFindXFBByPtr(xfb); b->state=XfbCopying; GCCopyDisplayInfo p;copyParams(p);
    u8 *out=GSgfx_GCWriteCopyFilterDirect(static_cast<u8*>(cmd),_videoState.mode.aa,_videoState.mode.samples,1,_videoState.mode.filter);
    u8 *end=GSgfx_GCWriteCopyDispDirect(out,&p,b->ptr,1,1,1); u32 size=end-(u8*)cmd; u32 rounded=(size+31)&~31; if(rounded-size) memset(end,0,rounded-size); DCFlushRange(cmd,rounded); return rounded;
}
VideoMode *GSgfxVideoGetRenderMode__Fv() { return &_videoState.mode; }
Viewport *GSgfxVideoGetViewport() { return &_viewport; }
void GSgfxVideoResetViewport__Fb(bool noOffset) { GSgfxVideoSetViewport__Fffffb(0,0,0.5f*_videoState.mode.width,0.5f*_videoState.mode.height,noOffset); }
void GSgfxVideoSetViewport__Fffffb(float x,float y,float right,float bottom,bool noOffset) {
    _viewport.x=x; _viewport.y=y; _viewport.width=2.0f*(right-x); _viewport.height=2.0f*(bottom-y); _viewport.nearZ=0; _viewport.farZ=1; _videoUpdateViewport(noOffset);
}
inline void GSgfx_GCWritePixelFmt(s32 format,u8 depth) {
    static u8 pxf2hw[8]={0,1,2,3,4,4,4,5}; static u8 yuvmap[4]={0,1,2,2};
    _gcGlobalRegState.pixelFormat=pxf2hw[format]; _gcGlobalRegState.depthFormat=depth; if(format<4) _gcGlobalRegState.field4=0;else _gcGlobalRegState.field4=yuvmap[format-4];gsgfxState->dirty|=0x18;
}
void GSgfxVideoSetupNextFrame__Fv() {
    u8 f0=(_videoState.mode.viHeight>=2*_videoState.mode.xfbHeight); _videoState.lastElapsed=_videoState.elapsed; _gcGlobalRegState.field1=_videoState.mode.field; _gcGlobalRegState.field0=f0; gsgfxState->dirty|=0x1400;
    if(_videoState.mode.aa==1) GSgfx_GCWritePixelFmt(2,0);else GSgfx_GCWritePixelFmt(_videoState.pixelFormat,0);
    _videoState.field=VIGetNextField(); GSgfxVideoResetViewport__Fb(false); GSgfx_GCFlushState();
}
static inline void replaceQueuedFrame() {
    if (_videoState.count == 3) {
        VideoBuffer* previous = _videoFindXFBByStatus(XfbQueued);
        if (previous) previous->state = XfbFree;
    }
    s64 now = OSGetTime();
    _videoState.elapsed = (f32)(now - _videoState.lastTime) /
        (f32)(OS_TIMER_CLOCK / _videoState.rate);
    _videoState.lastTime = now;
}
static inline void readyForRetrace() {
    VideoBuffer* buffer;
    BOOL interrupts = OSDisableInterrupts();
    if (_videoState.count == 1) {
        buffer = _videoState.displayed;
    } else {
        buffer = _videoFindXFBByPtr(0);
        if (!buffer) {
            OSRestoreInterrupts(interrupts);
            return;
        }
        replaceQueuedFrame();
    }
    buffer->state = XfbQueued;
    OSRestoreInterrupts(interrupts);
}
#pragma push
#pragma opt_common_subs off
#pragma opt_dead_assignments off
void *GSgfxVideoCopyEFBToXFB__Fv() {
    if (_videoState.count == 1) {
        readyForRetrace();
        VIWaitForRetrace();
        return 0;
    }
    VideoBuffer* buffer = freeBuffer(true);
    buffer->state = XfbCopying;
    _videoCopyEFBToXFB(buffer->ptr);
    return buffer->ptr;
}
#pragma pop
void GSgfxVideoGetEFBSize(u16 *width,u16 *height) { if(width) *width=_videoState.mode.width; if(height) *height=_videoState.mode.height; }
float GSgfxVideoGetLastRealRenderTime() { return _videoState.lastElapsed; }
float GSgfxVideoGetLastRenderTime() { if(GSgfxRenderIsPaused()==1) return 0; if(_videoState.lockActive==1) return _videoState.lastElapsed; return (float)(u32)(_videoState.lockRate+1); }
s32 GSgfxVideoGetVsyncCount() { return _videoState.vsync; }
u8 GSgfxVideoGetVsyncRate() { return _videoState.rate; }
#pragma opt_common_subs off
u8 GSgfxVideoSetXFBReady__FPv(void* pointer) {
    VideoBuffer* buffer;
    BOOL interrupts = OSDisableInterrupts();
    if (_videoState.count == 1) {
        buffer = _videoState.displayed;
    } else {
        buffer = _videoFindXFBByPtr(pointer);
        if (!buffer) {
            OSRestoreInterrupts(interrupts);
            return 0;
        }
        replaceQueuedFrame();
    }
    buffer->state = XfbQueued;
    OSRestoreInterrupts(interrupts);
    return 1;
}
#pragma push
#pragma opt_dead_assignments off
void* GSgfxVideoFindFreeXFB__Fb(bool wait) {
    VideoBuffer* buffer = freeBuffer(wait);
    return buffer == 0 ? 0 : buffer->ptr;
}
#pragma pop
#pragma opt_common_subs reset
u8 GSgfxVideoGetXFBCount() { return _videoState.count; }
u8 GSgfxVideoGetLockFrameActive() { return _videoState.lockActive; }
s32 GSgfxVideoGetLockFrameRate() { return _videoState.lockRate; }
void GSgfxVideoSetLockFrameActive(bool active) { _videoState.lockActive=active; }
void GSgfxVideoSetLockFrameRate(s32 rate) { if(_videoState.lockRate!=rate) { _videoState.lockRate=rate;_videoState.lockCount=_videoState.lockRate; } }
void GSgfxVideoSetFilter(u8 *filter) { VideoState *state=&_videoState; if(!filter) { memcpy(state->mode.filter,_videoDefaultFilter,7);return; } memcpy(state->mode.filter,filter,7); }
void GSgfxVideoGetClearColor(GXColor *color) { VideoState *state=&_videoState; u8 r=state->color.r; u8 g=state->color.g; u8 b=state->color.b; u8 a=state->color.a; color->r=r;color->g=g;color->b=b;color->a=a; }
void GSgfxVideoSetClearColor(GXColor *color) { _videoState.color.r=color->r;_videoState.color.g=color->g;_videoState.color.b=color->b;_videoState.color.a=color->a; }
void (*GSgfxVideoSetVSyncCallback(void(*cb)(u32)))(u32) { void(*old)(u32)=_videoState.callback;_videoState.callback=cb;return old; }
void GSgfxVideoSetOneShotPostCallback__FPFPv_v(void(*cb)(void*)) { _videoOneShotPostCB=cb; }
u8 GSgfxVideoSetMode(GSgfxVideoMode mode, GSgfxVideoFrame frame, bool interlace,
                     GSgfxVideoFilter filter, bool progressive) {
    if (progressive == 1) {
        if (mode != VideoNtsc) return 0;
        if (frame != VideoFullFrame) return 0;
    }
    if (mode == VideoPal && _videoState.maxHeight != 528) return 0;
    if (!_videoSetupRenderMode(mode, frame, interlace, filter, progressive)) return 0;
    _videoApplyNewMode(true);
    return 1;
}
void GSgfxVideoShutdown__Fv() { VISetPreRetraceCallback(0);VISetPostRetraceCallback(0);VISetBlack(1);VIFlush();VIWaitForRetrace(); }
#pragma opt_common_subs off
void GSgfxVideoSecondInit__Fv() {
    _videoCopyEFBToXFB(_videoState.displayed->ptr);
    _videoCopyEFBToXFB(_videoState.displayed->ptr);
    GXDrawDone();
    VISetBlack(0);
    VIFlush();
}
}

void GSgfxVideoInit(u8 count, u16 height, GSgfxVideoMode mode) {
    if (count != 0 && count <= 3 && height <= 528) {
        VIInit();
        _videoState.count = count;
        _videoState.requestedHeight = height;
        _videoState.callback = 0;
        _videoState.vsync = 0;
        _videoOneShotPostCB = 0;
        _videoSetupRenderMode(mode, VideoFullFrame, false, VideoFilterSoft, false);
        switch (mode) {
        case VideoNtsc:
            _videoState.maxHeight = 480;
            break;
        case VideoPal:
        case VideoEuRgb60:
            _videoState.maxHeight = 528;
            break;
        case VideoMpal:
            _videoState.maxHeight = 480;
            break;
        }
        VideoState* state = &_videoState;
        u32 area = ((state->mode.width + 15) & 0xfff0) * state->maxHeight;
        u32 bytes = area * 2;
        for (s32 i = 0; i < 3; ++i) {
            if (i < state->count) {
                state->buffers[i].ptr = GSmemAlloc(bytes);
                state->buffers[i].state = XfbFree;
                _videoClearXFB(state->buffers[i].ptr, bytes);
            } else {
                state->buffers[i].ptr = 0;
                state->buffers[i].state = XfbUnused;
            }
        }

        VISetPreRetraceCallback(_videoPreRetraceFunc);
        VISetPostRetraceCallback(_videoPostRetraceFunc);
        _videoState.buffers[0].state = XfbDisplayed;
        VISetNextFrameBuffer(_videoState.buffers[0].ptr);

        volatile VideoState& video = _videoState;
        video.displayed = &_videoState.buffers[0];
        video.gamma = 0;
        video.color.r = 0;
        video.color.g = 0;
        video.color.b = 0;
        video.color.a = 0;
        video.depth = 0xffffff;
        video.pixelFormat = 0;
        video.missed = 0;
        video.presented = 0;
        video.elapsed = 0;
        video.lastElapsed = 0;
        video.lastTime = OSGetTime();
        video.lockRate = 0;
        video.lockCount = 0;
        video.lockActive = 0;
        _videoApplyNewMode(false);
    }
}
#pragma opt_common_subs reset

inline void writeViewport(f32 x, f32 y, f32 width, f32 height, f32 nearZ, f32 farZ, u32 field) {
    if (gsgfxState->viewportX != x || gsgfxState->viewportY != y ||
        gsgfxState->viewportWidth != width || gsgfxState->viewportHeight != height ||
        gsgfxState->viewportNear != nearZ || gsgfxState->viewportFar != farZ ||
        gsgfxState->viewportField != field) {
        GSgfx_GCWriteViewport(x, y, width, height, nearZ, farZ, field);
    }
}

static void _videoUpdateViewport(bool noOffset) {
    VideoState* state = &_videoState;
    f32 x, y;
    if (!noOffset) {
        GSgfxSSGetViewportOffset__FPfPf(&x, &y);
    } else {
        x = 0;
        y = 0;
    }
    if (state->mode.field) {
        writeViewport(_viewport.x + x, _viewport.y + y, _viewport.width, _viewport.height,
                      _viewport.nearZ, _viewport.farZ, _videoState.field);
    } else {
        writeViewport(_viewport.x + x, _viewport.y + y, _viewport.width, _viewport.height,
                      _viewport.nearZ, _viewport.farZ, 1);
    }
}

static u8 _videoSetupRenderMode(GSgfxVideoMode mode, GSgfxVideoFrame frame, bool interlace,
                                GSgfxVideoFilter filter, bool progressive) {
    s32 id = 0;
    if (frame == VideoHalfFrame) {
        if (!interlace) {
            if (filter != VideoFilterAA) id = 1;
            else id = 2;
        } else if (filter != VideoFilterAA) id = 3;
        else id = 4;
    } else if (!progressive) {
        switch (filter) {
        case VideoFilterNone: id = 5; break;
        case VideoFilterSoft: id = 6; break;
        case VideoFilterAA: id = 7; break;
        }
    } else {
        switch (filter) {
        case VideoFilterNone: id = 8; break;
        case VideoFilterSoft: id = 9; break;
        case VideoFilterAA: id = 10; break;
        }
    }
    if (id == 0) return 0;

    GXRenderModeObj* chosen = 0;
    ModeEntry* entry = _videoModeList;
    s32 entryId;
    while ((entryId = entry->id) != 0) {
        if (entryId == id) {
            switch (mode) {
            case VideoNtsc: chosen = entry->ntsc; break;
            case VideoPal: chosen = entry->pal; break;
            case VideoEuRgb60: chosen = entry->eurgb; break;
            case VideoMpal: chosen = entry->mpal; break;
            }
            break;
        }
        entry++;
    }
    if (!chosen) return 0;

    VideoMode* renderMode = &_videoState.mode;
    memcpy(renderMode, chosen, sizeof(*renderMode));
    if (_videoState.requestedHeight != 0) renderMode->height = _videoState.requestedHeight;
    renderMode->xOrigin = 30;
    renderMode->viWidth = 660;
    _videoState.system = mode;
    if (mode == VideoPal) _videoState.rate = 50;
    else _videoState.rate = 60;
    _videoState.yScale = GXGetYScaleFactor(renderMode->height, renderMode->xfbHeight);
    return 1;
}

static void _videoPostRetraceFunc(u32 count) {
    _videoState.vsync++;
    if (_videoState.count == 1) {
        (void)_videoState.displayed;
    } else if (_videoOneShotPostCB) {
        VideoBuffer* buffer = _videoFindFreeXFB(false);
        if (buffer) {
            void (*callback)(void*) = _videoOneShotPostCB;
            _videoOneShotPostCB = 0;
            callback(buffer->ptr);
        }
    }
    if (_videoState.callback) _videoState.callback(count);
}

static void _videoPreRetraceFunc(u32) {
    if (_videoState.count != 1) {
        if (_videoState.lockActive == 1 && _videoState.lockCount != 0) {
            _videoState.lockCount--;
            return;
        }
        VideoBuffer* buffer = _videoFindXFBByStatus(XfbQueued);
        if (!buffer) {
            _videoState.missed++;
            return;
        }
        _videoState.presented++;
        VISetNextFrameBuffer(buffer->ptr);
        VIFlush();
        buffer->state = XfbDisplayed;
        _videoState.displayed->state = XfbFree;
        _videoState.displayed = buffer;
        _videoState.lockCount = _videoState.lockRate;
    }
}
