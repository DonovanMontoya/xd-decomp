// Needs extra cflags: -opt nopeephole
extern "C" {
#include <dolphin/types.h>
#include <libc/stddef.h>
#include <dolphin/os/OSFastCast.h>
}

#include <game/maximum/GSAPI/baselib/math_support.h>
#include <game/pxdvs/GSAPI/GStexture/GStexture.hpp>
#include <game/pxdvs/app/flashmenu/flashShape.hpp>

struct VEC_GRAPH_DATA {
    s32 fill[2],shift[2],previous[2];
    struct Bounds {
        s16 minX, minY;
        s16 maxX, maxY;
        s16 centerX, centerY;
        s16 width, height;
    } bounds;
    u32 color;
    FLASHCXFORM* colorTransform;
    u32 lineColor,styleCount;
    void* fillStyles;
    void* lineStyles;
    VecGradient* gradient;
    s32 originX,originY;
    struct GradientTransform {
        f32 scale, angle;
        f32 sinAngle, cosAngle;
        f32 inverseSin, inverseCos;
    } transform;
    u32 gradientColors[256];
    s16 crossPoints[256][8];
};
typedef char VecGraphDataSize[sizeof(VEC_GRAPH_DATA)==0x1464?1:-1];
typedef char VecGraphFillOffset[(u32)&((VEC_GRAPH_DATA*)0)->fill==0?1:-1];
typedef char VecGraphShiftOffset[(u32)&((VEC_GRAPH_DATA*)0)->shift==8?1:-1];
typedef char VecGraphPreviousOffset[(u32)&((VEC_GRAPH_DATA*)0)->previous==16?1:-1];
extern "C" {
GStexture *FlashSystemGetGStexture(u32 id, long index);
void GSprimDraw2DTexQuad4V(const GSvec2 *, const GSvec2 *, GStexture *, const GXColor *);
void GSprimDraw2DTexQuad4VCA(const GSvec2 *, const GSvec2 *, GStexture *, const GXColor *, const GXColorS10 *);
}

struct VEC_RECT {
    s16 x0, y0, x1, y1;
    s16 twiceX, twiceY;
    s16 dx, dy;
};

struct SBRow {
    s8 count;
    u8 pad;
    s16 pts[33];
    VEC_GRAPH_DATA data;
};

typedef char SBRowSize[sizeof(SBRow) == 0x14A8 ? 1 : -1];

s32 bit_value[32] = {
    0x00000001,
    0x00000002,
    0x00000004,
    0x00000008,
    0x00000010,
    0x00000020,
    0x00000040,
    0x00000080,
    0x00000100,
    0x00000200,
    0x00000400,
    0x00000800,
    0x00001000,
    0x00002000,
    0x00004000,
    0x00008000,
    0x00010000,
    0x00020000,
    0x00040000,
    0x00080000,
    0x00100000,
    0x00200000,
    0x00400000,
    0x00800000,
    0x01000000,
    0x02000000,
    0x04000000,
    0x08000000,
    0x10000000,
    0x20000000,
    0x40000000,
    0x80000000
};

u8 gVecDat[0x1464];
u8 scanline_buffer[0x25800];
static VEC_RECT vecRect;
SBRow lPoint[4];
static u32 lList[0x601];

static s32 debugstep = 1;
static s32 _type = 1;
static s32 _src = 4;
static s32 _dst = 5;
static s32 _typemask = 1;
static s32 _srcmask = 4;
static s32 _dstmask = 5;

static void SBdec(u32 bits, s16 idx, u32 n) {
    u32 i;
    if ((bits & 0xFF) != 0) {
        s32 base = idx * 8;
        for (i = 0; i < n; i++) {
            if ((bits & bit_value[i]) != 0) {
                lPoint[i].pts[lPoint[i].count++] = (s16)base;
            }
            if ((bits & bit_value[i + 4]) != 0) {
                lPoint[i].pts[lPoint[i].count++] = (s16)base + 1;
            }
        }
    }
    if ((bits & 0xFF00) != 0) {
        s32 base = idx * 8;
        for (i = 0; i < n; i++) {
            if ((bits & bit_value[i + 8]) != 0) {
                lPoint[i].pts[lPoint[i].count++] = (s16)base + 2;
            }
            if ((bits & bit_value[i + 12]) != 0) {
                lPoint[i].pts[lPoint[i].count++] = (s16)base + 3;
            }
        }
    }
    if ((bits & 0xFF0000) != 0) {
        s32 base = idx * 8;
        for (i = 0; i < n; i++) {
            if ((bits & bit_value[i + 16]) != 0) {
                lPoint[i].pts[lPoint[i].count++] = (s16)base + 4;
            }
            if ((bits & bit_value[i + 20]) != 0) {
                lPoint[i].pts[lPoint[i].count++] = (s16)base + 5;
            }
        }
    }
    if ((bits & 0xFF000000) != 0) {
        s32 base = idx * 8;
        for (i = 0; i < n; i++) {
            if ((bits & bit_value[i + 24]) != 0) {
                lPoint[i].pts[lPoint[i].count++] = (s16)base + 6;
            }
            if ((bits & bit_value[i + 28]) != 0) {
                lPoint[i].pts[lPoint[i].count++] = (s16)base + 7;
            }
        }
    }
}

static void getUV(GSvec2 *, GSvec2 *, GSvec2 *, FLASHMATRIXF *, FLASHMATRIXF *, GStexture *);
static void SpriteDisp(GStexture *, FLASHMATRIXF *, FLASHMATRIX *, GSvec2 *, VEC_GRAPH_DATA *, FLASHCXFORM *);

static _SHAPERECORD *SpriteCode(u32 id, _SHAPERECORD *rec, u16 index, FLASHMATRIXF *m, FLASHMATRIX *fm, long x, long y,
                                VEC_GRAPH_DATA *vg, FLASHCXFORM *cx) {
    GSvec2 pts[4];
    GSvec2 *q;
    u8 more = 1;
    _SHAPERECORD *last = 0;
    s32 n = 0;
    do {
        if (rec->type == 2) {
            x += ((SRecordLine*)rec->data)->x;
            y += ((SRecordLine*)rec->data)->y;
            last = rec;
            q = &pts[n++];
            q->x = (f32)x / 20.0f;
            q->y = (f32)y / 20.0f;
            rec = rec->next;
        } else {
            more = 0;
        }
    } while (more);
    SpriteDisp(FlashSystemGetGStexture(id, index), m, fm, pts, vg, cx);
    return last;
}

static void SpriteDisp(GStexture *tex, FLASHMATRIXF *m, FLASHMATRIX *fm, GSvec2 *vec, VEC_GRAPH_DATA *vg, FLASHCXFORM *cx) {
    if (tex != 0) {
        FLASHMATRIXF fl;
        GSvec2 uv[4];
        GSvec2 pos[4];
        GXColorS10 add;
        GXColor col;
        fl.m[0] = (f32)fm->m[0] / 1310720.0f;
        fl.m[1] = (f32)fm->m[1] / 1310720.0f;
        fl.m[2] = (f32)fm->m[2] / 1310720.0f;
        fl.m[3] = (f32)fm->m[3] / 1310720.0f;
        fl.m[4] = (f32)fm->m[4] / 20.0f;
        fl.m[5] = (f32)fm->m[5] / 20.0f;
        getUV(pos, uv, vec, m, &fl, tex);
        col.a = (cx->alpha.multiplier * 0xff) >> 8;
        col.r = (cx->red.multiplier * 0xff) >> 8;
        col.g = (cx->green.multiplier * 0xff) >> 8;
        col.b = (cx->blue.multiplier * 0xff) >> 8;
        add.a = cx->alpha.offset;
        add.r = cx->red.offset;
        add.g = cx->green.offset;
        add.b = cx->blue.offset;
        if (((s16)add.a | (s16)add.r | (s16)add.g | (s16)add.b) == 0) {
            GXColor c = col;
            GSprimDraw2DTexQuad4V(pos, uv, tex, &c);
            return;
        }
        {
            GXColorS10 a = add;
            GXColor c = col;
            GSprimDraw2DTexQuad4VCA(pos, uv, tex, &c, &a);
        }
    }
}

extern "C" void vectroGraphSetBlendMode(s32 src, s32 dst) {
    _src = src;
    _dst = dst;
}

void getCrossPoint(long column,short y,short x1,short x2,short originX,short originY,VEC_GRAPH_DATA* data) {
    s32 dy0 = x1 - originY;
    s32 dy1 = x2 - originY;
    s32 dx = y - originX;
    f32 cosine = data->transform.cosAngle;
    s16 leftX = __fmsubs(cosine, (f32)dx, data->transform.sinAngle * (f32)dy0);
    s16 leftY = __fmadds(data->transform.sinAngle, (f32)dx, cosine * (f32)dy0);
    s16 rightX = __fmsubs(cosine, (f32)dx, data->transform.sinAngle * (f32)dy1);
    s16 rightY = __fmadds(data->transform.sinAngle, (f32)dx, cosine * (f32)dy1);
    vecRect.x0 = leftX;
    vecRect.y0 = leftY;
    vecRect.x1 = rightX;
    vecRect.y1 = rightY;
    vecRect.dx = rightX > leftX ? rightX - leftX : leftX - rightX;
    s16 height = vecRect.y1 > vecRect.y0 ? vecRect.y1 - vecRect.y0 : vecRect.y0 - vecRect.y1;
    vecRect.dy = height;
    if (vecRect.dx == 0 || height == 0) {
        s16 value = vecRect.x0 + originX;
        for (s32 i=0;i<256;i++) data->crossPoints[i][column] = value;
    } else {
        for (s32 i=0;i<256;i++) {
            s16 position = i + data->originY - originY;
            s16 distance = position > vecRect.y0 ? position - vecRect.y0 : vecRect.y0 - position;
            f32 fraction = (f32)distance / (f32)vecRect.dy;
            s16 value;
            if (vecRect.x0 < vecRect.x1) {
                f32 interpolated = (f32)vecRect.dx * fraction + (f32)vecRect.x0;
                value = interpolated;
                if (vecRect.x1 < (s16)interpolated) value = vecRect.x1;
            } else {
                f32 interpolated = -((f32)vecRect.dx * fraction - (f32)vecRect.x0);
                value = interpolated;
                if (vecRect.x1 > (s16)interpolated) value = vecRect.x1;
            }
            value += originX;
            data->crossPoints[i][column] = value;
        }
    }
}

static void getUV(GSvec2* output, GSvec2* uv, GSvec2* quad, FLASHMATRIXF* transform,
                  FLASHMATRIXF* textureTransform, GStexture* texture) {
    GSvec2 origin;
    FLASHMATRIXF* matrix = textureTransform;
    GSvec2* currentOutput;
    origin.x = 0.0f;
    origin.y = 0.0f;
    flcalcMatrix(uv, matrix, &origin);
    struct {
        f32 distance;
        s32 index;
    } nearest;
    f32 x = uv->x, y = uv->y;
    f32 scaleX = hsdSqrt(matrix->m[0] * matrix->m[0] + matrix->m[1] * matrix->m[1]);
    f32 scaleY = hsdSqrt(matrix->m[2] * matrix->m[2] + matrix->m[3] * matrix->m[3]);
    nearest.distance = 1.0e9f;
    GSvec2* point = quad;
    for (s32 i = 0; i < 4; point++, i++) {
        f32 dx = point->x - x, dy = point->y - y;
        f32 distance = hsdSqrt(dx * dx + dy * dy);
        if (nearest.distance > distance) {
            nearest.index = i;
            nearest.distance = distance;
        }
    }
    currentOutput = output;
    for (s32 i = 0; i < 4; currentOutput++, uv++, i++) {
        *currentOutput = quad[(nearest.index + i) & 3];
        uv->x = (currentOutput->x - x) / (f32)texture->width;
        uv->x /= scaleX;
        if (uv->x < 0.0f)
            uv->x = -uv->x;
        if (uv->x > 1.0f)
            uv->x = 1.0f;
        uv->y = (currentOutput->y - y) / (f32)texture->height;
        uv->y /= scaleY;
        if (uv->y < 0.0f)
            uv->y = -uv->y;
        if (uv->y > 1.0f)
            uv->y = 1.0f;
        flcalcMatrix(currentOutput, transform, currentOutput);
    }
}

static void vecExec(u32,_FILLSTYLEARRAY*,_LINESTYLEARRAY*,_SHAPERECORD*,FLASHMATRIXF*,FLASHMATRIXF*,FLASHCXFORM*);
struct GSgfxLayer {
    u8 reserved0[0x1644];
    s32 blendMode,blendSource,blendDestination,blendLogic;
    u8 reserved1654[0x20];
    u8 dithering;
    u8 reserved1675[0x33];
    u32 dirty;
    u8 reserved16AC[0x60];
    u32 pixelDirty;
    u8 reserved1710[0x50];
    u32 savedDirty;
    u8 reserved1764[0x60];
    u32 savedPixelDirty;
    u8 reserved17C8[0x1C8];
    void* shader;
    s32 shaderIndex;
};
extern "C" {
void GSprimSetup2DRender__FP10GSgfxLayer(GSgfxLayer*);
s32 GSgfxLayerGetActive();
GSgfxLayer* GSgfxLayerFindByID(s32);
void GSprimSetQuadVertexOrder(s32);
void* memset(void*,int,unsigned long);
}
static inline void vecPixelDirty(GSgfxLayer* layer,u32 bits) {
    layer->pixelDirty|=bits;layer->dirty|=0x40;layer->savedPixelDirty|=bits;layer->savedDirty|=0x40;
}
static inline void vecSelectShader(GSgfxLayer* layer,s32 index) {
    if(layer->shaderIndex!=index) {
        layer->shaderIndex=index;layer->shader=(u8*)layer+0x1818+layer->shaderIndex*0xbc;
    }
}
static inline void vecBlend(GSgfxLayer* layer,s32 type,s32 source,s32 destination) {
    if(type==0) {vecSelectShader(layer,0);layer->blendMode=0;layer->blendSource=1;layer->blendDestination=1;layer->blendLogic=5;}
    else {vecSelectShader(layer,1);layer->blendMode=type;layer->blendSource=source;layer->blendDestination=destination;layer->blendLogic=5;}
    vecPixelDirty(layer,1);
}
extern "C" void vectorGraph(u32 id,_FILLSTYLEARRAY* fills,_LINESTYLEARRAY* lines,_SHAPERECORD* shapes,FLASHMATRIXF* matrix,FLASHMATRIXF* textureMatrix,FLASHCXFORM* colors,u8 flags) {
    if(debugstep!=0x18) {
        GSprimSetup2DRender__FP10GSgfxLayer(0);
        GSgfxLayer* layer=GSgfxLayerFindByID(GSgfxLayerGetActive());
        layer->dithering=1;vecPixelDirty(layer,0x20);
        if(flags&0x40)vecBlend(layer,_typemask,_srcmask,_dstmask);
        else vecBlend(layer,_type,_src,_dst);
        GSprimSetQuadVertexOrder(1);
        ((VEC_GRAPH_DATA*)gVecDat)->fill[0]=0;((VEC_GRAPH_DATA*)gVecDat)->shift[0]=-1;((VEC_GRAPH_DATA*)gVecDat)->previous[0]=-1;
        ((VEC_GRAPH_DATA*)gVecDat)->fill[1]=0;((VEC_GRAPH_DATA*)gVecDat)->shift[1]=-1;((VEC_GRAPH_DATA*)gVecDat)->previous[1]=-1;
        ((VEC_GRAPH_DATA*)gVecDat)->styleCount=fills->count;((VEC_GRAPH_DATA*)gVecDat)->colorTransform=colors;
        ((VEC_GRAPH_DATA*)gVecDat)->lineColor=flcalcMultiTransformColor(colors,0xffffffff);
        ((VEC_GRAPH_DATA*)gVecDat)->fillStyles=fills->styles;((VEC_GRAPH_DATA*)gVecDat)->lineStyles=lines->styles;
        ((VEC_GRAPH_DATA*)gVecDat)->bounds.minY=0x7fff;((VEC_GRAPH_DATA*)gVecDat)->bounds.minX=0x7fff;((VEC_GRAPH_DATA*)gVecDat)->bounds.maxY=-0x8000;((VEC_GRAPH_DATA*)gVecDat)->bounds.maxX=-0x8000;
        memset(scanline_buffer,0,sizeof(scanline_buffer));
        vecExec(id,fills,lines,shapes,matrix,textureMatrix,colors);
    }
}


extern "C" {
int printf(const char*,...);
void* memcpy(void*,const void*,u32);
void GSprimSetLineWidth(f32);
void GSprimDraw2DLineListC(const GSvec2*,u32,const GXColor*);
}
static void calcVecRect(VEC_RECT*,VEC_GRAPH_DATA*,long);
static void gradientline(s16,s16,s16,VEC_GRAPH_DATA*);

static inline void vecTogglePoint(s16 x, s16 y, u32* row, VEC_GRAPH_DATA* data, bool calculateRow = false) {
    if (x < 0)
        x = 0;
    if (x >= 640)
        x = 639;
    s32 rowIndex = y;
    if (rowIndex >= 0 && rowIndex < 480) {
        u32* bits = (calculateRow ? (u32*)(scanline_buffer + rowIndex * 0x140) : row) + x / 8;
        if (data->fill[0]) {
            u32 mask = bit_value[data->shift[0] + (x % 8) * 4];
            if (*bits & mask)
                *bits ^= mask;
            else
                *bits |= mask;
        }
        if (data->fill[1]) {
            u32 mask = bit_value[data->shift[1] + (x % 8) * 4];
            if (*bits & mask)
                *bits ^= mask;
            else
                *bits |= mask;
        }
        if (debugstep == 0)
            printf("x = %3d\t\ty = %3d\n", x, y);
    }
}

static void SBline(GSvec2* first, GSvec2* second) {
    s16 error;
    s16 i;
    u32* row;
    s16 x;
    s16 y;
    s16 previousY = -1;
    if (debugstep == 0x77F)
        return;
    if (first->y < second->y) {
        vecRect.x0 = __OSf32tos16(first->x);
        vecRect.y0 = __OSf32tos16(first->y);
        vecRect.x1 = __OSf32tos16(second->x);
        vecRect.y1 = __OSf32tos16(second->y);
    } else if (first->y > second->y) {
        vecRect.x0 = __OSf32tos16(second->x);
        vecRect.y0 = __OSf32tos16(second->y);
        vecRect.x1 = __OSf32tos16(first->x);
        vecRect.y1 = __OSf32tos16(first->y);
    } else
        return;
    vecRect.dy = vecRect.y1 - vecRect.y0;
    if (vecRect.dy == 0)
        return;
    s16 direction = vecRect.x1 > vecRect.x0 ? 1 : -1;
    s16 width = vecRect.x1 > vecRect.x0 ? vecRect.x1 - vecRect.x0 : vecRect.x0 - vecRect.x1;
    vecRect.dx = width;
    x = vecRect.x0;
    y = vecRect.y0;
    vecRect.twiceX = width * 2;
    vecRect.twiceY = vecRect.dy * 2;
    if (vecRect.dx == 0) {
        for (s16 step = 0; step < vecRect.dy; ++step) {
            vecTogglePoint(x, y++, 0, (VEC_GRAPH_DATA*)gVecDat, true);
        }
        return;
    }
    if (vecRect.dy < 2) {
        vecTogglePoint(x, y, 0, (VEC_GRAPH_DATA*)gVecDat, true);
        return;
    }
    if (vecRect.dx >= vecRect.dy) {
        error = -width;
        row = (u32*)(scanline_buffer + y * 0x140);
        for (i = 0; i <= vecRect.dx; ++i) {
            if (y == vecRect.y1)
                return;
            if (previousY != y) {
                vecTogglePoint(x, y, row, (VEC_GRAPH_DATA*)gVecDat);
                previousY = y;
            }
            x += direction;
            error += vecRect.twiceY;
            if (error >= 0) {
                row += 0x50;
                ++y;
                error -= vecRect.twiceX;
            }
        }
    } else {
        error = -vecRect.dy;
        row = (u32*)(scanline_buffer + y * 0x140);
        for (i = 0; i < vecRect.dy; ++i) {
            vecTogglePoint(x, y, row, (VEC_GRAPH_DATA*)gVecDat);
            row += 0x50;
            ++y;
            error += vecRect.twiceX;
            if (error >= 0) {
                x += direction;
                error -= vecRect.twiceY;
            }
        }
    }
}

static inline void vecFlushLines() {
    if(debugstep==0x1229)lList[0]=0;
    else {
        if(lList[0])GSprimDraw2DLineListC((GSvec2*)&lList[0x201],lList[0]>>1,(GXColor*)&lList[1]);
        lList[0]=0;
    }
}
static inline void vecLineVertex(s16 x,s16 y,u32 color) {
    if(lList[0]>=0x200)vecFlushLines();
    memcpy(&lList[lList[0]]+1,&color,4);
    ((GSvec2*)((u8*)lList+lList[0]*sizeof(GSvec2)+0x804))->x=__OSs16tof32(&x);
    ((GSvec2*)((u8*)lList+lList[0]*sizeof(GSvec2)+0x804))->y=__OSs16tof32(&y);
    ++lList[0];
}

// Keeping the index in SBscan and the byte cursor here preserves MWCC register allocation.
static inline void vecDrawScanline(SBRow* points, s16 y, s32& pointIndex) {
    u32* color;
    VEC_GRAPH_DATA* styleData;
    VecGradient** gradient;
    u8* pair;
    s16 right;
    if (points->count % 2 == 0) {
        pair = (u8*)points;
        gradient = &points->data.gradient;
        styleData = &points->data;
        color = &points->data.color;
        for (pointIndex = 0; pointIndex < points->count; pair += 2 * sizeof(s16), pointIndex += 2) {
            right = ((s16*)(pair + offsetof(SBRow, pts)))[1];
            s16 left = ((s16*)(pair + offsetof(SBRow, pts)))[0];
            if (*gradient) {
                gradientline(left, right, y, styleData);
            } else {
                vecLineVertex(left, y, *color);
                vecLineVertex(right, y, *color);
            }
        }
    }
}

static void SBscan() {
    u32* bits;
    u32 styleIndex;
    s32 pointIndex;
    s16 y;
    s16 block;
    VEC_GRAPH_DATA* data = (VEC_GRAPH_DATA*)gVecDat;
    if (data->styleCount > 4) {
        printf("ERROR:style count %d\n", data->styleCount);
        return;
    }
    if (debugstep == 0x174B || debugstep == 0x77F) return;

    GSprimSetLineWidth(1.0f);
    lList[0] = 0;
    for (u32 style = 0; style < data->styleCount; ++style) {
        calcVecRect(&vecRect, data, style);
        lPoint[style].data = *data;
    }

    y = vecRect.y0;
    u32* row = (u32*)(scanline_buffer + y * 0x140);
    for (; y <= vecRect.y1; row += 0x50, ++y) {
        lPoint[3].count = 0;
        lPoint[2].count = 0;
        lPoint[1].count = 0;
        lPoint[0].count = 0;
        block = vecRect.x0 / 8;
        bits = row + block;
        for (; block <= vecRect.x1 / 8; ++bits, ++block) {
            if (*bits) SBdec(*bits, block, data->styleCount);
        }
        for (styleIndex = 0; styleIndex < data->styleCount; ++styleIndex) {
            SBRow* points = &lPoint[styleIndex];
            vecDrawScanline(points, y, pointIndex);
        }
    }
    vecFlushLines();
}


extern "C" {
f64 acos(f64);
f64 sin(f64);
f64 cos(f64);
}
static inline void vecBounds(const GSvec2* point,VEC_GRAPH_DATA* data) {
    s16 x=__OSf32tos16(point->x),y=__OSf32tos16(point->y);
    if(x<data->bounds.minX)data->bounds.minX=x;
    if(x>data->bounds.maxX)data->bounds.maxX=x;
    if(y<data->bounds.minY)data->bounds.minY=y;
    if(y>data->bounds.maxY)data->bounds.maxY=y;
}
#pragma push
#pragma pool_strings off
static void vecExec(u32 id,_FILLSTYLEARRAY* fills,_LINESTYLEARRAY* lines,_SHAPERECORD* shape,FLASHMATRIXF* matrix,FLASHMATRIXF* parent,FLASHCXFORM* colors) {
    FLASHMATRIXF combined;
    GSvec2 points[3]; GSvec2 local;
    GSvec2 curve[3],current,previous;
    u8 sprite=0,more=1;
    s32 x,y;
    s32 side;
    if(fills->count==0 && fills->styles)fills->styles->color=0xffffffff;
    y = 0;
    x = 0;
    if(matrix)flcalcMulMatrixf(&combined,parent,matrix);
    else for(s32 component=0;component<6;++component)combined.m[component]=parent->m[component];
    do {
        switch(shape->type) {
        case 0:more=0;break;
        case 1: {
            VecStyleChange* change=(VecStyleChange*)shape->data;
            sprite=0;
            if(change->flags&1) {
                x=change->x;y=change->y;
                local.x=(f32)x/20.0f;local.y=(f32)y/20.0f;
                flcalcMatrix(&points[0],&combined,&local);
            }
            if(change->flags&4) {
                if(change->right) {((VEC_GRAPH_DATA*)gVecDat)->shift[1]=change->right-1;((VEC_GRAPH_DATA*)gVecDat)->fill[1]=1;}
                else ((VEC_GRAPH_DATA*)gVecDat)->fill[1]=0;
            }
            if(change->flags&2) {
                if(change->left) {((VEC_GRAPH_DATA*)gVecDat)->shift[0]=change->left-1;((VEC_GRAPH_DATA*)gVecDat)->fill[0]=1;}
                else ((VEC_GRAPH_DATA*)gVecDat)->fill[0]=0;
            }
            if(change->flags&8) {
                for(side=0;side<2;++side) {
                    if(((VEC_GRAPH_DATA*)gVecDat)->fill[side]) {
                        ((VEC_GRAPH_DATA*)gVecDat)->previous[side]=change->line;
                        if(change->line && !(change->flags&6))sprite=1;
                    }
                }
            }
            if((change->flags&16) && change->fills.styles) {
                SBscan();
                ((VEC_GRAPH_DATA*)gVecDat)->bounds.minY=0x7fff;((VEC_GRAPH_DATA*)gVecDat)->bounds.minX=0x7fff;((VEC_GRAPH_DATA*)gVecDat)->bounds.maxY=-0x8000;((VEC_GRAPH_DATA*)gVecDat)->bounds.maxX=-0x8000;
                memset(scanline_buffer,0,sizeof(scanline_buffer));
                ((VEC_GRAPH_DATA*)gVecDat)->fillStyles=change->fills.styles;
                ((VEC_GRAPH_DATA*)gVecDat)->shift[1]=0;((VEC_GRAPH_DATA*)gVecDat)->shift[0]=0;((VEC_GRAPH_DATA*)gVecDat)->fill[1]=0;((VEC_GRAPH_DATA*)gVecDat)->fill[0]=0;
                if(!(change->flags&4)){((VEC_GRAPH_DATA*)gVecDat)->shift[1]=0;((VEC_GRAPH_DATA*)gVecDat)->fill[1]=0;}
                if(!(change->flags&2)){((VEC_GRAPH_DATA*)gVecDat)->shift[0]=0;((VEC_GRAPH_DATA*)gVecDat)->fill[0]=0;}
            }else {
                for(side=0;side<2;++side) {
                    if(((VEC_GRAPH_DATA*)gVecDat)->fill[side]) {
                        s32 style = ((VEC_GRAPH_DATA*)gVecDat)->shift[side];
                        u8* styles = (u8*)((VEC_GRAPH_DATA*)gVecDat)->fillStyles;
                        if (styles[style * sizeof(VecFillStyle)] & 0x40) {
                            if (!(change->flags & 1)) {
                                y = 0;
                                x = 0;
                            }
                            VecFillStyle* fill = (VecFillStyle*)(styles + (style << 7));
                            shape=SpriteCode(id,shape->next,fill->texture,&combined,&fill->textureMatrix,x,y,(VEC_GRAPH_DATA*)gVecDat,colors);
                            sprite=1;
                        }
                    }
                }
            }
            break;
        }
        case 2:
            x+=((SRecordLine*)shape->data)->x;y+=((SRecordLine*)shape->data)->y;
            local.x=(f32)x/20.0f;local.y=(f32)y/20.0f;
            if(!sprite) {
                flcalcMatrix(&points[1],&combined,&local);
                SBline(&points[0],&points[1]);
                vecBounds(&points[1],(VEC_GRAPH_DATA*)gVecDat);
                points[0]=points[1];
            }
            break;
        case 3: {
            VecCurve* edge=(VecCurve*)shape->data;
            x += edge->controlX;
            y += edge->controlY;
            local.x=(f32)x/20.0f;local.y=(f32)y/20.0f;
            flcalcMatrix(&points[2],&combined,&local);
            x += edge->endX;
            y += edge->endY;
            local.x=(f32)x/20.0f;local.y=(f32)y/20.0f;
            if(!sprite) {
                flcalcMatrix(&points[1],&combined,&local);
                f32 fraction=0;
                curve[1]=points[2];
                if(points[0].y<points[1].y){
                    curve[0].x=points[0].x;curve[0].y=points[0].y;
                    curve[2].x=points[1].x;curve[2].y=points[1].y;
                } else {
                    curve[0].x=points[1].x;curve[0].y=points[1].y;
                    curve[2].x=points[0].x;curve[2].y=points[0].y;
                }
                previous=curve[0];
                for(s32 i=0;i<9;++i) {
                    fraction+=0.1f;
                    flcalcBezier3(&current,curve,fraction);
                    SBline(&previous,&current);
                    previous=current;
                    vecBounds(&current,(VEC_GRAPH_DATA*)gVecDat);
                }
                current=curve[2];
                SBline(&previous,&current);
                vecBounds(&current,(VEC_GRAPH_DATA*)gVecDat);
                points[0]=points[1];
            }
            break;
        }
        default:printf("error flash record!\n");break;
        }
        shape=shape->next;
        if(!shape->next)more=0;
    }while(more);
    if(!sprite)SBscan();
}

#pragma pop

static void calcVecRect(VEC_RECT* rect,VEC_GRAPH_DATA* data,long style) {
    data->bounds.centerX=(data->bounds.maxX+data->bounds.minX)/2;
    data->bounds.centerY=(data->bounds.maxY+data->bounds.minY)/2;
    data->bounds.width=data->bounds.maxX-data->bounds.minX;
    data->bounds.height=data->bounds.maxY-data->bounds.minY;
    if(data->fillStyles) {
        VecFillStyle* fill;
        if(style) {
            fill=&((VecFillStyle*)data->fillStyles)[style];
            switch(fill->type) {
            case 0:data->color=flcalcMultiTransformColor(data->colorTransform,fill->color);data->gradient=0;return;
            case 16: {
                    data->gradient=&fill->gradient;
                    if(data->transform.scale==0.0f)data->transform.scale=1.0f;
                    for(s16 i=0;i<data->gradient->count;++i) {
                        f32 distance=(f32)(data->gradient->stops[i].ratio-128);
                        getCrossPoint(i,data->originX+(s16)(distance*data->transform.scale+128.0f),-256,512,data->originX+128,128,data);
                    }

                    u32 oldColor;
                    memcpy(&oldColor,&data->gradient->stops[0].color,4);
                    s32 position=0;
                    for(s32 stop=0;stop<data->gradient->count;++stop) {
                        s32 length=data->gradient->stops[stop].ratio-position;
                        if(length!=0) {
                            u8* previous=(u8*)&oldColor;
                            u8* next=(u8*)&data->gradient->stops[stop].color;
                            f32 n0=__OSu8tof32(&next[0]);
                            f32 n1=__OSu8tof32(&next[1]);
                            f32 n2=__OSu8tof32(&next[2]);
                            f32 n3=__OSu8tof32(&next[3]);
                            f32 d0=(n0-(f32)previous[0])/(f32)length;
                            f32 d1=(n1-(f32)previous[1])/(f32)length;
                            f32 d2=(n2-(f32)previous[2])/(f32)length;
                            f32 d3=(n3-(f32)previous[3])/(f32)length;
                            for(s32 i=0;i<length;++i) {
                                u8 components[4];
                                components[0]=(u8)(s32)(d0*(f32)i+(f32)previous[0]);
                                components[1]=(u8)(s32)(d1*(f32)i+(f32)previous[1]);
                                components[2]=(u8)(s32)(d2*(f32)i+(f32)previous[2]);
                                components[3]=(u8)(s32)(d3*(f32)i+(f32)previous[3]);
                                u32 interpolated=((u32)components[0]<<24)|((u32)components[1]<<16)|((u32)components[2]<<8)|components[3];
                                ((u32*)data->gradientColors)[position+i]=flcalcMultiTransformColor(data->colorTransform,interpolated);
                            }
                        }
                        memcpy(&oldColor,&data->gradient->stops[stop].color,4);
                        position+=length;
                    }
                    memcpy(&oldColor,&((u32*)data->gradientColors)[position-1],4);
                    for(;position<256;++position)memcpy(&((u32*)data->gradientColors)[position],&oldColor,4);

                    break;
                }
            }
            return;
        }
        fill=&((VecFillStyle*)data->fillStyles)[style];
        f32 first=(f32)fill->matrix.m[0];
        f32 second=(f32)fill->matrix.m[1];
        data->originX=fill->matrix.m[4]/20-data->bounds.centerX;
        data->originY=((VecFillStyle*)data->fillStyles)[style].matrix.m[5]/20-data->bounds.centerY;
        f32 magnitude=hsdSqrt(first*first+second*second);
        data->transform.angle=(f32)acos((f32)first/magnitude);
        if(second<0.0f)data->transform.angle=-data->transform.angle;
        if(data->bounds.width-1)data->transform.scale=(1638.4f*(magnitude/65536.0f))/(f32)(data->bounds.width-1);
        else data->transform.scale=1638.4f*(magnitude/65536.0f);
        data->transform.sinAngle=(f32)sin(data->transform.angle);data->transform.cosAngle=(f32)cos(data->transform.angle);
        data->transform.inverseSin=(f32)sin(-data->transform.angle);data->transform.inverseCos=(f32)cos(-data->transform.angle);
        switch(fill->type) {
        case 0:data->color=flcalcMultiTransformColor(data->colorTransform,fill->color);data->gradient=0;break;
        case 16: {
                data->gradient=&fill->gradient;
                if(data->transform.scale==0.0f)data->transform.scale=1.0f;
                for(s16 i=0;i<data->gradient->count;++i) {
                    f32 distance=(f32)(data->gradient->stops[i].ratio-128);
                    getCrossPoint(i,data->originX+(s16)(distance*data->transform.scale+128.0f),-256,512,data->originX+128,128,data);
                }

                u32 oldColor;
                memcpy(&oldColor,&data->gradient->stops[0].color,4);
                s32 position=0;
                for(s32 stop=0;stop<data->gradient->count;++stop) {
                    s32 length=data->gradient->stops[stop].ratio-position;
                    if(length!=0) {
                        u8* previous=(u8*)&oldColor;
                        u8* next=(u8*)&data->gradient->stops[stop].color;
                        f32 n0=__OSu8tof32(&next[0]);
                        f32 n1=__OSu8tof32(&next[1]);
                        f32 n2=__OSu8tof32(&next[2]);
                        f32 n3=__OSu8tof32(&next[3]);
                        f32 d0=(n0-(f32)previous[0])/(f32)length;
                        f32 d1=(n1-(f32)previous[1])/(f32)length;
                        f32 d2=(n2-(f32)previous[2])/(f32)length;
                        f32 d3=(n3-(f32)previous[3])/(f32)length;
                        for(s32 i=0;i<length;++i) {
                            u8 components[4];
                            components[0]=(u8)(s32)(d0*(f32)i+(f32)previous[0]);
                            components[1]=(u8)(s32)(d1*(f32)i+(f32)previous[1]);
                            components[2]=(u8)(s32)(d2*(f32)i+(f32)previous[2]);
                            components[3]=(u8)(s32)(d3*(f32)i+(f32)previous[3]);
                            u32 interpolated=((u32)components[0]<<24)|((u32)components[1]<<16)|((u32)components[2]<<8)|components[3];
                            ((u32*)data->gradientColors)[position+i]=flcalcMultiTransformColor(data->colorTransform,interpolated);
                        }
                    }
                    memcpy(&oldColor,&data->gradient->stops[stop].color,4);
                    position+=length;
                }
                memcpy(&oldColor,&((u32*)data->gradientColors)[position-1],4);
                for(;position<256;++position)memcpy(&((u32*)data->gradientColors)[position],&oldColor,4);

                break;
            }
        }
    }else {
        data->originY=0;data->originX=0;data->transform.scale=0.0f;data->transform.angle=0.0f;
        data->transform.sinAngle=(f32)sin(data->transform.angle);data->transform.cosAngle=(f32)cos(data->transform.angle);
        data->transform.inverseSin=(f32)sin(-data->transform.angle);data->transform.inverseCos=(f32)cos(-data->transform.angle);
    }
    rect->y0=data->bounds.minY<0?0:data->bounds.minY;
    rect->y1=data->bounds.maxY>=480?479:data->bounds.maxY;
    rect->x0=data->bounds.minX<0?0:data->bounds.minX;
    rect->x1=data->bounds.maxX>=640?639:data->bounds.maxX;
}

static inline u32 getGradientColor(s16 x, s16 y, VEC_GRAPH_DATA* data) {
    s32 vertical = data->originY + ((y - data->bounds.minY) * 256) / data->bounds.height;
    s32 horizontal = ((x - data->bounds.minX) * 256) / data->bounds.width - data->originX;
    s16 index = __OSf32tos16(128.0f + (((f32)horizontal - 128.0f) * data->transform.inverseCos -
                                      ((f32)vertical - 128.0f) * data->transform.inverseSin) / data->transform.scale);
    if (index < 0) index = 0;
    if (index >= 256) index = 255;
    return data->gradientColors[index % 256];
}

static inline s16 ratio2pos(long stop, s16 y, VEC_GRAPH_DATA* data) {
    return data->bounds.minX + (data->crossPoints[((y - data->bounds.minY) * 256) / data->bounds.height][stop] * data->bounds.width) / 256;
}

static void gradientline(s16 left, s16 right, s16 y, VEC_GRAPH_DATA* data) {
    s16 points[8];
    s32 i, count;
    VecGradient* gradient = data->gradient;
    for (i = count = 0; i < gradient->count; ++i) {
        s16 x = ratio2pos(i, y, data);
        if (left < x && right > x) {
            points[count++] = x;
        }
    }

    for (i = 0; i < count - 1; ++i) {
        for (s32 j = i + 1; j < count; ++j) {
            if (points[i] > points[j]) {
                s16 temp = points[i];
                points[i] = points[j];
                points[j] = temp;
            }
        }
    }

    u32 color = getGradientColor(left, y, data);
    vecLineVertex(left, y, color);
    for (i = 0; i < count; ++i) {
        color = getGradientColor(points[i], y, data);
        vecLineVertex(points[i], y, color);
        vecLineVertex(points[i], y, color);
    }
    color = getGradientColor(right, y, data);
    vecLineVertex(right, y, color);
}
