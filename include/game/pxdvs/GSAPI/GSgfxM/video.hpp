#ifndef GSGFX_VIDEO_HPP
#define GSGFX_VIDEO_HPP

#include <dolphin/types.h>

#ifdef __cplusplus
struct GSgfxColAu8;

enum GSgfxVideoMode { VideoNtsc, VideoPal, VideoEuRgb60, VideoMpal };
enum GSgfxVideoFrame { VideoHalfFrame, VideoFullFrame };
enum GSgfxVideoFilter { VideoFilterNone, VideoFilterSoft, VideoFilterAA };

// This revision's VI mode uses the original 0x3c-byte GX layout.
struct GSgfxRenderMode {
    u32 tv;
    u16 width, height, xfbHeight, xOrigin, yOrigin, viWidth, viHeight;
    u8 pad12[2];
    u32 xfbMode;
    u8 field, aa;
    u8 samples[12][2];
    u8 filter[7];
    u8 pad39[3];
};

struct GSgfxViewport {
    f32 x, y, width, height, nearZ, farZ;
};

typedef void (*GSgfxVSyncCallback)(u32 count);

void GSgfxVideoInit(u8 count, u16 height, GSgfxVideoMode mode);
void GSgfxVideoSecondInit();
void GSgfxVideoShutdown();
GSgfxRenderMode* GSgfxVideoGetRenderMode();
void GSgfxVideoResetViewport(bool noOffset);
void GSgfxVideoSetViewport(f32 x, f32 y, f32 right, f32 bottom, bool noOffset);
void GSgfxVideoSetupNextFrame();
void* GSgfxVideoFindFreeXFB(bool wait);
void* GSgfxVideoCopyEFBToXFB();
u32 GSgfxVideoBuildEFB2XFBCopy(void* cmd, void* xfb);
u8 GSgfxVideoSetXFBReady(void* pointer);
void GSgfxVideoSetOneShotPostCallback(void (*callback)(void*));

extern "C" {
u8 GSgfxVideoSetMode(GSgfxVideoMode mode, GSgfxVideoFrame frame, bool interlace,
                     GSgfxVideoFilter filter, bool progressive);
GSgfxViewport* GSgfxVideoGetViewport();
void GSgfxVideoGetEFBSize(u16* width, u16* height);
void GSgfxVideoGetClearColor(GSgfxColAu8* color);
void GSgfxVideoSetClearColor(GSgfxColAu8 color);
void GSgfxVideoSetFilter(u8* filter);
u8 GSgfxVideoGetXFBCount();
GSgfxVSyncCallback GSgfxVideoSetVSyncCallback(GSgfxVSyncCallback callback);
u8 GSgfxVideoGetLockFrameActive();
s32 GSgfxVideoGetLockFrameRate();
void GSgfxVideoSetLockFrameActive(bool active);
void GSgfxVideoSetLockFrameRate(s32 rate);
#endif

f32 GSgfxVideoGetLastRealRenderTime(void);
f32 GSgfxVideoGetLastRenderTime(void);
s32 GSgfxVideoGetVsyncCount(void);
u8 GSgfxVideoGetVsyncRate(void);

#ifdef __cplusplus
}
#endif

#endif
