#include <dolphin/types.h>
#include <libc/string.h>
#include <dolphin/gx.h>
#include <game/pxdvs/GSAPI/GSgfxM/resetPrivate.hpp>

template <int Count>
struct GSgfxPerfTimes {
    s64 start;
    f32 total;
    u32 count;
    f32 time[Count];
    u32 color[Count];
};

struct GSgfxPerfFrame {
    GSgfxPerfTimes<1024> cpu;
    GSgfxPerfTimes<64> gpu;
    f32 renderTime;
};

static GSgfxPerfFrame _perfLastFrame;
static GSgfxPerfFrame _perfCurFrame;
static f32 _perfPERFMtx[4][4];
static s32 _perfRenderMode = 1;
static GXColor _perfBkgnd = { 0x20, 0x20, 0x20, 0xC0 };
static u8 _perfFrameCount;
static f32 _perfPixelSkip;
static f32 _perfPeakCPU;
static f32 _perfPeakGPU;
static s32 _perfPeakCPUTimer;
static s32 _perfPeakGPUTimer;
static s32 _perfUpdateCount;
static f32 _perfUpdateTime;
static f32 _perfUpdateFPS;
static u32 _perfDisplayList;
static u32 _perfDListSize;
static u8 _perfFullStarted;
static s16 _perfDListToken;
extern "C" inline GXColor GSgfxPerfColorToGSgfxCol(u32 packed)
{
    static GXColor c;
    c.b = packed & 0xff;
    c.g = (packed >> 8) & 0xff;
    c.r = (packed >> 16) & 0xff;
    c.a = 255;
    return c;
}

extern "C" {
void GSprimSetRenderLayer__FP10GSgfxLayer(GSgfxLayer *);
void GSprimSetQuadVertexOrder(s32);
void GSprimSetLineWidth(f32);
void GSprimSetTextSize(f32, f32);
void GSprimSetTextWidth(f32);
void GSmtx44Ortho(f32 *, f32, f32, f32, f32, f32, f32);
void GSprimDraw2DQuadWH(GXColor, f32, f32, f32, f32);
void GSprimDraw2DHLine(GXColor, f32, f32, f32);
void GSprimDraw2DVLine(GXColor, f32, f32, f32);
void GSprimWriteStr(f32, f32, const char *, ...);
s32 GSgfxVideoGetLockFrameRate(void);
f32 GSgfxVideoGetLastRenderTime(void);
u8 GSgfxVideoGetVsyncRate(void);
extern const f32 __float_epsilon[];
void GSgfxGPUGetBPTick__FPlPl(s32 *, s32 *);
void FlushState__10GSgfxLayerFv(GSgfxLayer *);
void InvalidateState__10GSgfxLayerFv(GSgfxLayer *);
s16 tokenMark__10GSgfxLayerFv(GSgfxLayer *);
void PERFPreDraw(void);
void PERFPostDraw(void);
void GXCallDisplayList(void *, u32);
}

extern "C" {
s64 OSGetTime(void);
void PERFStartFrame(void);
void PERFStartAutoSampling(f32);
u32 PERFInit(u32, u32, u32, void *(*)(u32), void (*)(void *), void (*)(void));
void PERFSetDrawBWBarKey(BOOL);
void PERFSetDrawSyncCallback(void (*)(u16));
void GSgfxTokenSetDrawSyncCBFunc__FPFPFUs_v_v(void (*)(void (*)(u16)));
void *GSmemAlloc(u32);
void GSmemFree(void *);
f32 __cvt_sll_flt(s64);
void GSgfxTokenWaitForClearAndReset(u16 *);
void *GSmemAllocAlign(u32, u32);
void DCFlushRange(void *, u32);
void GXBeginDisplayList(void *, u32);
void GXResetWriteGatherPipe(void);
void PERFDumpScreen(void);
void GXFlush(void);
u32 GXEndDisplayList(void);
void PERFEndFrame(void);
void PERFStopAutoSampling(void);


static void _perfRestoreGPU__Fv(void);
void GSgfxPerfbarGPUStart__Fv(void);

void GSgfxPerfbarRender__FP10GSgfxLayer(GSgfxLayer *layer)
{
    OSTime start;
    f32 projection[16];
    f32 x;
    f32 nextX;
    f32 maxTime;
    f32 prev;
    f32 cur;
    u32 i;
    int line;
    u32 color;
    GXColor c;
    long gpTick;
    long bpTick;

    if (_perfRenderMode == 0) {
        return;
    }

    start = OSGetTime();

    _perfLastFrame.cpu.total += _perfLastFrame.renderTime;
    if (_perfLastFrame.cpu.total > _perfPeakCPU || _perfPeakCPUTimer-- < 0) {
        _perfPeakCPU = _perfLastFrame.cpu.total;
        _perfPeakCPUTimer = 60;
    }
    if (_perfLastFrame.gpu.total > _perfPeakGPU || _perfPeakGPUTimer-- < 0) {
        _perfPeakGPU = _perfLastFrame.gpu.total;
        _perfPeakGPUTimer = 60;
    }

    if (_perfUpdateCount-- < 0) {
        _perfUpdateTime = GSgfxVideoGetLastRenderTime();
        if (_perfUpdateTime > __float_epsilon[0]) {
            _perfUpdateFPS = 0.1f + GSgfxVideoGetVsyncRate() / _perfUpdateTime;
            if (_perfUpdateFPS > 60.0f) {
                _perfUpdateFPS = 60.0f;
            }
        } else {
            _perfUpdateFPS = 0.0f;
        }
        _perfUpdateCount = 6;
    }

    GSprimSetRenderLayer__FP10GSgfxLayer(layer);
    GSprimSetQuadVertexOrder(0);
    GSprimSetLineWidth(1.0f);
    GSprimSetTextSize(10.0f, 10.0f);
    GSprimSetTextWidth(1.0f);

    layer->unk1644 = 1;
    layer->unk1648 = 4;
    layer->unk164C = 5;
    layer->unk1650 = 5;
    layer->unk170C |= 1;
    layer->unk16A8 |= 0x40;
    layer->unk17C4 |= 1;
    layer->unk1760 |= 0x40;
    GSmtx44Ortho(projection, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, -30000.0f);
    layer->unkD54 = 1;
    layer->unkD58 = projection[0];
    layer->unkD5C = projection[3];
    layer->unkD60 = projection[5];
    layer->unkD64 = projection[7];
    layer->unkD68 = projection[10];
    layer->unkD6C = projection[11];
    SpriteMatrixStack *stack = (SpriteMatrixStack *)layer->unk19A0;
    memcpy((u8 *)stack->frame + 4, mtxIdent, 0x30);
    stack->frame->flags |= 1;
    layer->unk1684 = 0.0f;
    layer->unk1688 = 30000.0f;
    if (layer->unk16A7 != 0) {
        if (layer->unk16A6 != 0) {
            layer->unk170C |= 0x100;
            layer->unk17C4 |= 0x100;
        }
        layer->unk170C |= 0x40;
        layer->unk16A8 |= 0x40;
        layer->unk17C4 |= 0x40;
        layer->unk1760 |= 0x40;
    }
    layer->unk16AC |= 0x20;
    layer->unk16A8 |= 1;
    layer->unk1764 |= 0x20;
    layer->unk1760 |= 1;
    layer->unk1656 = 1;
    layer->unk1657 = 0;
    layer->unk1658 = 0;
    layer->unk170C |= 4;
    layer->unk16A8 |= 0x40;
    layer->unk17C4 |= 4;
    layer->unk1760 |= 0x40;
    layer->unk165C = 0;
    layer->unk1660 = 3;
    layer->unk170C |= 8;
    layer->unk16A8 |= 0x40;
    layer->unk17C4 |= 8;
    layer->unk1760 |= 0x40;
    layer->unk1664 = 7;
    layer->unk1670 = 0;
    layer->unk1668 = 0;
    layer->unk166C = 7;
    layer->unk1671 = 0;
    layer->unk1672 = 1;
    layer->unk170C |= 0x10;
    layer->unk16A8 |= 0x40;
    layer->unk17C4 |= 0x10;
    layer->unk1760 |= 0x40;
    layer->unkD8C = 0;
    layer->unk16B8 |= 2;
    layer->unk16A8 |= 2;
    layer->unk1770 |= 2;
    layer->unk1760 |= 2;
    layer->unkD90 = 1;
    layer->unk16B8 |= 4;
    layer->unk16A8 |= 2;
    layer->unk1770 |= 4;
    layer->unk1760 |= 2;
    GSprimDraw2DQuadWH(_perfBkgnd, 10.0f, 420.0f, 620.0f, 40.0f);

    x = 20.0f;
    for (line = 0; line < _perfFrameCount; line++) {
        if (line < (u32)(GSgfxVideoGetLockFrameRate() + 1)) {
            color = 0x00ff00;
        } else if (line >= 3) {
            color = 0xff0000;
        } else {
            color = 0xffff00;
        }
        c = GSgfxPerfColorToGSgfxCol(color);
        nextX = x + _perfPixelSkip;
        GSprimDraw2DHLine(c, x, nextX, 455.0f);
        GSprimDraw2DVLine(c, x, 450.0f, 455.0f);
        GSprimDraw2DVLine(c, nextX, 450.0f, 455.0f);
        x = nextX;
    }

    maxTime = _perfLastFrame.cpu.total;
    if (_perfLastFrame.gpu.total > maxTime) {
        maxTime = _perfLastFrame.gpu.total;
    }
    GSprimDraw2DQuadWH(GSgfxPerfColorToGSgfxCol(0x008080), 20.0f, 446.0f,
                       _perfPixelSkip * (int)(0.9999f + maxTime), 5.0f);

    GSprimDraw2DQuadWH(GSgfxPerfColorToGSgfxCol(0x00ffff), 20.0f, 446.0f,
                       _perfPixelSkip * _perfLastFrame.gpu.total, 5.0f);
    prev = _perfPixelSkip * _perfLastFrame.gpu.time[0];
    for (i = 1; i < _perfLastFrame.gpu.count; i++) {
        cur = _perfPixelSkip * _perfLastFrame.gpu.time[i];
        if ((int)(cur - prev) >= 1) {
            GSprimDraw2DQuadWH(GSgfxPerfColorToGSgfxCol(_perfLastFrame.gpu.color[i - 1]),
                               20.0f + prev, 446.0f, cur - prev, 5.0f);
        }
        prev = cur;
        if (cur > 640.0f) {
            break;
        }
    }

    GSprimDraw2DQuadWH(GSgfxPerfColorToGSgfxCol(0xffffff), 20.0f, 440.0f,
                       _perfPixelSkip * _perfLastFrame.cpu.total, 5.0f);
    prev = _perfPixelSkip * _perfLastFrame.cpu.time[0];
    for (i = 1; i < _perfLastFrame.cpu.count; i++) {
        cur = _perfPixelSkip * _perfLastFrame.cpu.time[i];
        if ((int)(cur - prev) >= 1) {
            GSprimDraw2DQuadWH(GSgfxPerfColorToGSgfxCol(_perfLastFrame.cpu.color[i - 1]),
                               20.0f + prev, 440.0f, cur - prev, 5.0f);
        }
        prev = cur;
        if (cur > 640.0f) {
            break;
        }
    }

    GSgfxGPUGetBPTick__FPlPl(&gpTick, &bpTick);
    if (gpTick == -1 && bpTick == -1) {
        GSprimWriteStr(30.0f, 425.0f,
                       "|00ff00CUR: |ffffff%2.3f |00ffff%2.3f  |00ff00PK: |ffffff%2.3f |00ffff%2.3f  |00ff00VUPD: |ffffff%1.3f  |ffff00%2.1f FPS",
                       _perfLastFrame.cpu.total, _perfLastFrame.gpu.total, _perfPeakCPU, _perfPeakGPU,
                       _perfUpdateTime, _perfUpdateFPS);
    } else {
        GSprimWriteStr(30.0f, 425.0f, "|ffffff%d    |ffff00%d",
                       OSTicksToMicroseconds(gpTick), OSTicksToMicroseconds(bpTick));
    }

    if (_perfRenderMode == 2 && _perfDListSize != 0) {
        FlushState__10GSgfxLayerFv(layer);
        PERFPreDraw();
        GXSetProjection(_perfPERFMtx, GX_ORTHOGRAPHIC);
        GXCallDisplayList((void*)_perfDisplayList, _perfDListSize);
        PERFPostDraw();
        InvalidateState__10GSgfxLayerFv(layer);
        _perfDListToken = tokenMark__10GSgfxLayerFv(layer);
    }

    _perfCurFrame.renderTime = (f32)(OSGetTime() - start) / (OS_TIMER_CLOCK / 60);
    _perfLastFrame.renderTime = _perfCurFrame.renderTime;
}

s32 GSgfxPerfbarGPUEntry__FUl(u32 color)
{
    u32 index = _perfCurFrame.gpu.count;
    if (index >= 0x40) return 0;
    u32 previous;
    if (_perfCurFrame.cpu.count == 0) previous = 0xFFFF;
    else previous = _perfCurFrame.gpu.color[index - 1];
    s64 now = OSGetTime();
    f32 elapsed = __cvt_sll_flt(now - _perfCurFrame.gpu.start);
    _perfCurFrame.gpu.time[_perfCurFrame.gpu.count] =
        elapsed /
        (f32)(*(volatile u32 *)0x800000F8 / 4 / 60);
    _perfCurFrame.gpu.color[_perfCurFrame.gpu.count] = color;
    _perfCurFrame.gpu.count += 1;
    return previous;
}

s32 GSgfxPerfbarCPUEntry(s32 color)
{
    u32 index = _perfCurFrame.cpu.count;
    if (index >= 0x400) return 0;
    u32 previous;
    if (_perfCurFrame.cpu.count == 0) previous = 0xFFFFFF;
    else previous = _perfCurFrame.cpu.color[index - 1];
    s64 now = OSGetTime();
    f32 elapsed = __cvt_sll_flt(now - _perfCurFrame.cpu.start);
    _perfCurFrame.cpu.time[_perfCurFrame.cpu.count] =
        elapsed /
        (f32)(*(volatile u32 *)0x800000F8 / 4 / 60);
    _perfCurFrame.cpu.color[_perfCurFrame.cpu.count] = color;
    _perfCurFrame.cpu.count += 1;
    return previous;
}

void GSgfxPerfbarGPUEnd__Fv(void)
{
    if (_perfCurFrame.gpu.count < 0x40) {
        s64 now = OSGetTime();
        f32 elapsed = __cvt_sll_flt(now - _perfCurFrame.gpu.start);
        _perfCurFrame.gpu.time[_perfCurFrame.gpu.count] =
            elapsed / (f32)(*(volatile u32 *)0x800000F8 / 4 / 60);
        _perfCurFrame.gpu.color[_perfCurFrame.gpu.count] = 0;
        _perfCurFrame.gpu.count += 1;
    }
    s64 now = OSGetTime();
    f32 elapsed = __cvt_sll_flt(now - _perfCurFrame.gpu.start);
    _perfCurFrame.gpu.total = elapsed / (f32)(*(volatile u32 *)0x800000F8 / 4 / 60);
    memcpy(&_perfLastFrame.gpu, &_perfCurFrame.gpu, sizeof(_perfCurFrame.gpu));
    memset(&_perfCurFrame.gpu, 0, sizeof(_perfCurFrame.gpu));
}

void GSgfxPerfbarGPUStart__Fv(void)
{
    s64 time = OSGetTime();
    _perfCurFrame.gpu.start = time;
    _perfCurFrame.gpu.count = 0;
}

void GSgfxPerfbarCPUEnd__Fv(void)
{
    if (_perfCurFrame.cpu.count < 0x400) {
        s64 now = OSGetTime();
        f32 elapsed = __cvt_sll_flt(now - _perfCurFrame.cpu.start);
        _perfCurFrame.cpu.time[_perfCurFrame.cpu.count] =
            elapsed / (f32)(*(volatile u32 *)0x800000F8 / 4 / 60);
        _perfCurFrame.cpu.color[_perfCurFrame.cpu.count] = 0;
        _perfCurFrame.cpu.count += 1;
    }
    s64 now = OSGetTime();
    f32 elapsed = __cvt_sll_flt(now - _perfCurFrame.cpu.start);
    _perfCurFrame.cpu.total = elapsed / (f32)(*(volatile u32 *)0x800000F8 / 4 / 60);
    memcpy(&_perfLastFrame.cpu, &_perfCurFrame.cpu, sizeof(_perfCurFrame.cpu));
    memset(&_perfCurFrame.cpu, 0, sizeof(_perfCurFrame.cpu));
    _perfDListSize = 0;
    if (_perfFullStarted == 1) {
        PERFEndFrame();
        PERFStopAutoSampling();
        _perfFullStarted = 0;
        if (_perfRenderMode == 2) {
            GSgfxTokenWaitForClearAndReset((u16 *)&_perfDListToken);
            if (_perfDisplayList == 0) {
                _perfDisplayList = (u32)GSmemAllocAlign(0x8000, 0x20);
                DCFlushRange((void *)_perfDisplayList, 0x8000);
            }
            GXBeginDisplayList((void *)_perfDisplayList, 0x8000);
            GXResetWriteGatherPipe();
            PERFDumpScreen();
            GXFlush();
            _perfDListSize = GXEndDisplayList();
        }
    }
}

void GSgfxPerfbarCPUStart__Fv(void)
{
    s64 time = OSGetTime();
    _perfCurFrame.cpu.start = time;
    _perfCurFrame.cpu.count = 0;
    if (_perfRenderMode == 2) {
        PERFStartFrame();
        PERFStartAutoSampling(1.0f);
        _perfFullStarted = 1;
    }
}

s32 GSgfxPerfbarGetRenderMode(void)
{
    return _perfRenderMode;
}

void GSgfxPerfbarSetRenderMode(s32 mode)
{
    _perfRenderMode = mode;
}

void GSgfxPerfbarInit__FUc(u8 frameCount)
{
    _perfFrameCount = frameCount;
    if (_perfFrameCount == 0) _perfFrameCount = 1;
    _perfPixelSkip = 600.0f / _perfFrameCount;
    memset(&_perfLastFrame, 0, sizeof(_perfLastFrame));
    memset(&_perfCurFrame, 0, sizeof(_perfCurFrame));
    _perfPeakCPU = 0.0f;
    _perfPeakCPUTimer = 0;
    _perfPeakGPUTimer = 0;
    _perfUpdateTime = 0.0f;
    _perfUpdateFPS = 0.0f;
    _perfUpdateCount = 0;
    PERFInit(60, 1, 1, GSmemAlloc, GSmemFree, _perfRestoreGPU__Fv);
    PERFSetDrawBWBarKey(1);
    GSgfxTokenSetDrawSyncCBFunc__FPFPFUs_v_v(PERFSetDrawSyncCallback);
    for (s32 i = 0; i < 4; i++) for (s32 j = 0; j < 4; j++) _perfPERFMtx[i][j] = 0.0f;
    _perfPERFMtx[0][0] = 0.003125f;
    _perfPERFMtx[1][1] = 0.00416667f;
    _perfPERFMtx[2][2] = 1.0f;
    _perfPERFMtx[3][3] = 1.0f;
    _perfPERFMtx[0][3] = -0.95f;
    _perfPERFMtx[1][3] = -0.6250007f;
    _perfDisplayList = 0;
    _perfDListSize = 0;
    _perfFullStarted = 0;
    _perfDListToken = 0;
    s64 time = OSGetTime();
    _perfCurFrame.cpu.start = time;
    _perfCurFrame.cpu.count = 0;
    if (_perfRenderMode == 2) {
        PERFStartFrame();
        PERFStartAutoSampling(1.0f);
        _perfFullStarted = 1;
    }
    GSgfxPerfbarGPUStart__Fv();
}

static void _perfRestoreGPU__Fv(void)
{
}

}
