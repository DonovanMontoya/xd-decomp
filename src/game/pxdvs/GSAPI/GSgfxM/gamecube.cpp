#pragma defer_codegen on
// MWCC emits these definitions in reverse order.
#include <game/pxdvs/GSAPI/GSgfxM/copyFilter.hpp>
#include <game/pxdvs/GSAPI/GSgfxM/gamecube_private.hpp>
#include <dolphin/gd/GDGeometry.h>
#include <libc/string.h>
#include <dolphin/os/OSFastCast.h>

extern "C" {

struct GCTmemRegion { u32 even, odd; };
GCTmemRegion GSgfx_GCTmemRegions[8] = {
    {0, 0x80000}, {0x10000, 0x88000}, {0x20000, 0x90000}, {0x30000, 0x98000},
    {0x40000, 0xa0000}, {0x50000, 0xa8000}, {0x60000, 0xb0000}, {0x70000, 0xb8000}
};
u32 GSgfx_GCTlutRegions[20] = {
    0xc0000, 0xc2000, 0xc4000, 0xc6000, 0xc8000, 0xca000, 0xcc000, 0xce000,
    0xd0000, 0xd2000, 0xd4000, 0xd6000, 0xd8000, 0xda000, 0xdc000, 0xde000,
    0xe0000, 0xe8000, 0xf0000, 0xf8000
};
static u8 _gcDefaultAASample[12][2] = {
    {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6},
    {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}
};
u8 GSgfx_GCTexMode0Ids[8] = {0x80, 0x81, 0x82, 0x83, 0xa0, 0xa1, 0xa2, 0xa3};
u8 GSgfx_GCTexMode1Ids[8] = {0x84, 0x85, 0x86, 0x87, 0xa4, 0xa5, 0xa6, 0xa7};
u8 GSgfx_GCTexImage0Ids[8] = {0x88, 0x89, 0x8a, 0x8b, 0xa8, 0xa9, 0xaa, 0xab};
u8 GSgfx_GCTexImage1Ids[8] = {0x8c, 0x8d, 0x8e, 0x8f, 0xac, 0xad, 0xae, 0xaf};
u8 GSgfx_GCTexImage2Ids[8] = {0x90, 0x91, 0x92, 0x93, 0xb0, 0xb1, 0xb2, 0xb3};
u8 GSgfx_GCTexImage3Ids[8] = {0x94, 0x95, 0x96, 0x97, 0xb4, 0xb5, 0xb6, 0xb7};
u8 GSgfx_GCTexTlutIds[8] = {0x98, 0x99, 0x9a, 0x9b, 0xb8, 0xb9, 0xba, 0xbb};

static u8 _gcDefaultVFilt[7] = {0,0,21,22,21,0,0};

static GXTlutObj *_gcLastTlutObj;
static GXTlut _gcLastTlutName;
GCGlobalRegisterState _gcGlobalRegState;

#define GC_REGISTER(offset) (*reinterpret_cast<GCBPRegister *>(reinterpret_cast<u8 *>(gsgfxState) + (offset)))
#define GC_BYTE(offset) (*(reinterpret_cast<u8 *>(gsgfxState) + (offset)))
#define GC_HALF(offset) (*reinterpret_cast<u16 *>(reinterpret_cast<u8 *>(gsgfxState) + (offset)))
#define GC_FLOAT(offset) (*reinterpret_cast<f32 *>(reinterpret_cast<u8 *>(gsgfxState) + (offset)))
// GEN_MODE (BP 0x00), most significant bit first.
struct GCGenModeRegister { u32 address:8, reserved20:4, coplanar:1, indirectStages:3, cullMode:2, tevStages:4, reserved6:4, channels:2, texGens:4; };
// SU_LPSIZE (BP 0x22).
struct GCLineSizeRegister { u32 address:8, reserved22:2, pointOffset:3, lineOffset:3, pointSize:8, lineWidth:8; };
// SU_SCIS0/SU_SCIS1 (BP 0x20/0x21).
struct GCScissorRegister { u32 address:8, x:12, y:12; };
// PE_CMODE0 (BP 0x41).
struct GCBlendModeRegister { u32 address:8, reserved:11, operation:1, subtract:1, source:3, destination:3, alpha:1, color:1, dither:1, logic:1, blend:1; };
// PE_CMODE1 (BP 0x42).
struct GCDstAlphaRegister { u32 address:8, reserved:15, enable:1, alpha:8; };
// TEV_ALPHAFUNC (BP 0xF3).
struct GCAlphaCompareRegister { u32 address:8, op:2, comp1:3, comp0:3, ref1:8, ref0:8; };
// TEV_Z_ENV_1 (BP 0xF5).
struct GCZTextureRegister { u32 address:8, reserved:20, op:2, format:2; };
// TEV_FOG_RANGE (BP 0xE8).
struct GCFogRangeRegister { u32 address:8, reserved:13, enable:1, center:10; };
// Second byte of SU_SSIZE/SU_TSIZE (BP 0x30-0x3F): the point/line offset enables.
struct GCTexCoordSizeFlags { u8 reserved:4, pointOffset:1, lineOffset:1, cylindricalWrap:1, bias:1; };
#define GC_REG(offset, type) (*reinterpret_cast<type *>(reinterpret_cast<u8 *>(gsgfxState) + (offset)))
// Cache field at gsgfxState + offset; offset is left unparenthesised so index * size + base keeps that form.
#define GC_FIELD(type, offset) (*reinterpret_cast<type *>(reinterpret_cast<u8 *>(gsgfxState) + offset))
#define GC_WORD(offset) (*reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(gsgfxState) + (offset)))

inline void GSgfx_GCWriteCullMode(GXCullMode mode) {
    GC_REG(0x30, GCGenModeRegister).cullMode = GCCullMode(mode);
    gsgfxState->dirty |= 1;
}

inline void GSgfx_GCWriteScissor(u32 left, u32 top, u32 wd, u32 ht) {
    GC_REG(0x4c, GCScissorRegister).x = left;
    GC_REG(0x4c, GCScissorRegister).y = top;
    GC_REG(0x50, GCScissorRegister).x = GC_REG(0x4c, GCScissorRegister).x + wd - 1;
    GC_REG(0x50, GCScissorRegister).y = GC_REG(0x4c, GCScissorRegister).y + ht - 1;
    gsgfxState->dirty |= 0x4000;
}
inline void GSgfx_GCSetScissorCached(u16 x, u16 y, u16 w, u16 h, s32 ox, s32 oy) {
    GSgfx_GCWriteScissor(x + ox + 342, y + oy + 342, w, h);
    GC_HALF(0x444) = x; GC_HALF(0x446) = y;
    GC_HALF(0x448) = w; GC_HALF(0x44a) = h;
    GC_WORD(0x44c) = ox; GC_WORD(0x450) = oy;
}
inline void GSgfx_GCWriteChanCtrl(s32 chan, u8 enable, s32 ambient, s32 material, s32 lights, s32 diffuse, s32 attenuation) {
    s32 diffuseFunction = diffuse;
    if (attenuation == 0) diffuseFunction = 0;
    GCWriteByte(0x10); GCWriteHalf(0); GCWriteHalf(0x100e + (chan & 3));
    GCWriteWord(((lights << 7) & 0x7800) | ((((u32)(-attenuation | attenuation) >> 21) & 0x400) |
        ((((u32)((2 - attenuation) | (attenuation - 2)) >> 22) & 0x200) |
        ((ambient << 6) | (((lights * 4) & 0x3c) | (material | ((enable * 2) & 0x1fe))) | (diffuseFunction << 7)))));
    GC_FIELD(u8, chan * 24 + 0x458) = enable; GC_FIELD(s32, chan * 24 + 0x45c) = ambient;
    GC_FIELD(s32, chan * 24 + 0x460) = material; GC_FIELD(s32, chan * 24 + 0x464) = lights;
    GC_FIELD(s32, chan * 24 + 0x468) = diffuse; GC_FIELD(s32, chan * 24 + 0x46c) = attenuation;
}

#pragma pack(push, 1)
struct GCDisplayListBP {
    u8 opcode;
    u32 value;
};
#pragma pack(pop)
typedef char GCDisplayListBPSizeCheck[sizeof(GCDisplayListBP) == 5 ? 1 : -1];

static inline u8* GCAppendBP(u8* destination, const void* registerValue) {
    GCDisplayListBP* command = reinterpret_cast<GCDisplayListBP*>(destination);
    command->opcode = GX_LOAD_BP_REG;
    command->value = *static_cast<const u32*>(registerValue);
    return destination + sizeof(*command);
}

static inline void GCFlushBP(u32 value) { GCWriteByte(GX_LOAD_BP_REG); GCWriteWord(value); }

static inline void GCFlushRegister(const GCBPRegister* reg) {
    GCWriteByte(GX_LOAD_BP_REG);
    GCWriteWord(reg->value);
}

static inline u8 gcCopyCompare() { return GC_BYTE(0xbf0); }
static inline s32 gcCopyBlend() { return GC_WORD(0xbb4); }
static inline u32 gcCopyTexFormat(const GCCopyTextureInfo* i) { return i->format; }

static inline void GCSetIndTexMtx(GXIndTexMtxID mtxId, const f32 offset[2][3], s8 scaleExp) {
    s32 mtx[6];
    u32 reg;
    u32 id;
    switch (mtxId) {
    case GX_ITM_0: id = 0; break;
    case GX_ITM_1: id = 3; break;
    case GX_ITM_2: id = 6; break;
    }
    scaleExp += 17;
    mtx[0] = (int)(1024.0f * offset[0][0]);
    mtx[1] = (int)(1024.0f * offset[1][0]);
    reg = (mtx[0] & 0x7FF) | ((mtx[1] & 0x7FF) << 11) | ((scaleExp & 3) << 22) | ((id + 6) << 24);
    GCWriteByte(GX_LOAD_BP_REG);
    GCWriteWord(reg);
    mtx[2] = (int)(1024.0f * offset[0][1]);
    mtx[3] = (int)(1024.0f * offset[1][1]);
    reg = (mtx[2] & 0x7FF) | ((mtx[3] & 0x7FF) << 11) | (((scaleExp >> 2) & 3) << 22) | ((id + 7) << 24);
    GCWriteByte(GX_LOAD_BP_REG);
    GCWriteWord(reg);
    mtx[4] = (int)(1024.0f * offset[0][2]);
    mtx[5] = (int)(1024.0f * offset[1][2]);
    reg = (mtx[4] & 0x7FF) | ((mtx[5] & 0x7FF) << 11) | (((scaleExp >> 4) & 3) << 22) | ((id + 8) << 24);
    GCWriteByte(GX_LOAD_BP_REG);
    GCWriteWord(reg);
}

static inline void GCSetTevIndirect(s32 tevStage, u8 indirectStage, u8 format, u8 bias, GXIndTexMtxID matrix, u8 wrapS, u8 wrapT, u8 addPrevious, u8 originalLod, GXIndTexAlphaSel alpha) {
    s32 stage = tevStage;
    gsgfxState->tevIndirect[stage].indirect.stage = indirectStage;
    gsgfxState->tevIndirect[stage].indirect.format = format;
    gsgfxState->tevIndirect[stage].indirect.bias = bias;
    gsgfxState->tevIndirect[stage].indirect.alpha = alpha;
    gsgfxState->tevIndirect[stage].indirect.matrix = matrix;
    gsgfxState->tevIndirect[stage].indirect.wrapS = wrapS;
    gsgfxState->tevIndirect[stage].indirect.wrapT = wrapT;
    gsgfxState->tevIndirect[stage].indirect.originalLod = originalLod;
    gsgfxState->tevIndirect[stage].indirect.addPrevious = addPrevious;
    gsgfxState->dirtyGroups[10] |= 1 << stage;
    gsgfxState->indirectMode[stage] = 2;
}

static inline void GCTileWriteBP(u32 v) {
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = v;
}
static inline void GCTileWriteIndTexMtx(u32 id, f32* m, s32 scaleExp) {
    s32 mtx[6];
    u32 reg;
    s8 scale;
    mtx[5] = (int)(1024.0f * m[5]) & 0x7FF;
    mtx[4] = (int)(1024.0f * m[2]) & 0x7FF;
    mtx[3] = (int)(1024.0f * m[4]) & 0x7FF;
    mtx[2] = (int)(1024.0f * m[1]) & 0x7FF;
    mtx[1] = (int)(1024.0f * m[3]) & 0x7FF;
    mtx[0] = (int)(1024.0f * m[0]) & 0x7FF;
    scale = scaleExp + 17;
    GCTileWriteBP(mtx[0] | (mtx[1] << 11) | ((scale & 3) << 22) | ((id + 6) << 24));
    GCTileWriteBP(mtx[2] | (mtx[3] << 11) | (((scale >> 2) & 3) << 22) | ((id + 7) << 24));
    GCTileWriteBP(mtx[4] | (mtx[5] << 11) | (((scale >> 4) & 3) << 22) | ((id + 8) << 24));
}
static inline void GCTileSetTevIndirect(u32 stage, u8 indId, u8 fmt, u8 bias, u8 mtx, u8 ws, u8 wt, u8 addPrev, u8 utc,
                                  u8 alpha) {
    gsgfxState->tevIndirect[stage].indirect.stage = indId;
    gsgfxState->tevIndirect[stage].indirect.format = fmt;
    gsgfxState->tevIndirect[stage].indirect.bias = bias;
    gsgfxState->tevIndirect[stage].indirect.alpha = alpha;
    gsgfxState->tevIndirect[stage].indirect.matrix = mtx;
    gsgfxState->tevIndirect[stage].indirect.wrapS = ws;
    gsgfxState->tevIndirect[stage].indirect.wrapT = wt;
    gsgfxState->tevIndirect[stage].indirect.originalLod = utc;
    gsgfxState->tevIndirect[stage].indirect.addPrevious = addPrev;
    gsgfxState->dirtyGroups[10] |= 1 << stage;
    gsgfxState->indirectMode[stage] = 2;
}

static inline void GCFlushXF(u16 address, u32 value) {
    GCWriteByte(0x10); GCWriteHalf(0); GCWriteHalf(address); GCWriteWord(value);
}
struct GCColor4 { u8 r, g, b, a; };
static inline void GCFlushXFColor(u16 address, GCColor4 c) {
    GCWriteByte(0x10); GCWriteHalf(0); GCWriteHalf(address);
    GCWriteWord((c.r << 24) | (c.g << 16) | (c.b << 8) | c.a);
}
inline void GSgfx_GCWriteAmbColor(s32 chan, GCColor4 color) {
    s32 idx = chan - 4;
    GCWriteByte(0x10); GCWriteHalf(0); GCWriteHalf(0x100a + (chan & 1));
    GCWriteWord((color.r << 24) | (color.g << 16) | (color.b << 8) | color.a);
    GC_FIELD(u32, idx * 5 + 0x4b9) = *(u32 *)&color;
    GC_FIELD(u8, idx * 5 + 0x4b8) = 0;
}
inline void GSgfx_GCWriteMatColor(s32 chan, GCColor4 color) {
    s32 idx = chan - 4;
    GCWriteByte(0x10); GCWriteHalf(0); GCWriteHalf(0x100c + (chan & 1));
    GCWriteWord((color.r << 24) | (color.g << 16) | (color.b << 8) | color.a);
    GC_FIELD(u32, idx * 5 + 0x4c3) = *(u32 *)&color;
    GC_FIELD(u8, idx * 5 + 0x4c2) = 0;
}
inline void GSgfx_GCWriteTevOrder(s32 stage, s32 coord, s32 map, s32 color) {
    s32 reg = stage >> 1;
    if (stage & 1) {
        gsgfxState->tevOrder[reg].order.texture1 = map & 7;
        gsgfxState->tevOrder[reg].order.coordinate1 = coord & 7;
        gsgfxState->tevOrder[reg].order.enabled1 = map != 255 && !(map & 0x100);
        gsgfxState->tevOrder[reg].order.channel1 = GCTevChannel(color);
    } else {
        gsgfxState->tevOrder[reg].order.texture0 = map & 7;
        gsgfxState->tevOrder[reg].order.coordinate0 = coord & 7;
        gsgfxState->tevOrder[reg].order.enabled0 = map != 255 && !(map & 0x100);
        gsgfxState->tevOrder[reg].order.channel0 = GCTevChannel(color);
    }
    gsgfxState->dirtyGroups[0] |= 1 << reg;
    if (coord != 255) gsgfxState->dirtyGroups[2] |= 1 << coord;
    GC_FIELD(s32, (u32)stage * 12 + 0x4cc) = coord;
    GC_FIELD(s32, (u32)stage * 12 + 0x4d0) = map;
    GC_FIELD(s32, (u32)stage * 12 + 0x4d4) = color;
}
union GCTevColorEnvRegister {
    u32 value;
    struct { u32 address:8, dest:2, shift:2, clamp:1, sub:1, bias:2, a:4, b:4, c:4, d:4; } fields;
};
union GCTevAlphaEnvRegister {
    u32 value;
    struct { u32 address:8, dest:2, shift:2, clamp:1, sub:1, bias:2, a:3, b:3, c:3, d:3, textureSwap:2, rasterSwap:2; } fields;
};
struct GCTevEnvRegisters { u8 reserved[0x224]; GCTevColorEnvRegister color[16]; GCTevAlphaEnvRegister alpha[16]; };
#define GC_TEV_ENV (reinterpret_cast<GCTevEnvRegisters *>(gsgfxState))
inline void GSgfx_GCWriteTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    GC_TEV_ENV->color[stage].fields.a = a;
    GC_TEV_ENV->color[stage].fields.b = b;
    GC_TEV_ENV->color[stage].fields.c = c;
    GC_TEV_ENV->color[stage].fields.d = d;
    gsgfxState->dirtyGroups[6] |= 1 << stage;
    gsgfxState->colorInputs[stage].a = a;
    gsgfxState->colorInputs[stage].b = b;
    gsgfxState->colorInputs[stage].c = c;
    gsgfxState->colorInputs[stage].d = d;
}
inline void GSgfx_GCWriteTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    GC_TEV_ENV->alpha[stage].fields.a = a;
    GC_TEV_ENV->alpha[stage].fields.b = b;
    GC_TEV_ENV->alpha[stage].fields.c = c;
    GC_TEV_ENV->alpha[stage].fields.d = d;
    gsgfxState->dirtyGroups[7] |= 1 << stage;
    gsgfxState->alphaInputs[stage].a = a;
    gsgfxState->alphaInputs[stage].b = b;
    gsgfxState->alphaInputs[stage].c = c;
    gsgfxState->alphaInputs[stage].d = d;
}
inline void GSgfx_GCWriteTevColorOp(s32 stage, s32 operation, s32 bias, s32 scale, u8 clamp, s32 output) {
    GC_TEV_ENV->color[stage].fields.bias = bias;
    GC_TEV_ENV->color[stage].fields.sub = operation;
    GC_TEV_ENV->color[stage].fields.clamp = clamp;
    GC_TEV_ENV->color[stage].fields.shift = scale;
    GC_TEV_ENV->color[stage].fields.dest = output;
    gsgfxState->dirtyGroups[6] |= 1 << stage;
    gsgfxState->colorOperations[stage].operation = operation;
    gsgfxState->colorOperations[stage].bias = bias;
    gsgfxState->colorOperations[stage].scale = scale;
    gsgfxState->colorOperations[stage].clamp = clamp;
    gsgfxState->colorOperations[stage].output = output;
}
inline void GSgfx_GCWriteTevAlphaOp(s32 stage, s32 operation, s32 bias, s32 scale, u8 clamp, s32 output) {
    GC_TEV_ENV->alpha[stage].fields.bias = bias;
    GC_TEV_ENV->alpha[stage].fields.sub = operation;
    GC_TEV_ENV->alpha[stage].fields.clamp = clamp;
    GC_TEV_ENV->alpha[stage].fields.shift = scale;
    GC_TEV_ENV->alpha[stage].fields.dest = output;
    gsgfxState->dirtyGroups[7] |= 1 << stage;
    gsgfxState->alphaOperations[stage].operation = operation;
    gsgfxState->alphaOperations[stage].bias = bias;
    gsgfxState->alphaOperations[stage].scale = scale;
    gsgfxState->alphaOperations[stage].clamp = clamp;
    gsgfxState->alphaOperations[stage].output = output;
}
union GCTevColorRegister {
    u32 value;
    struct { u32 address:8, bank:1, high:11, reserved:1, low:11; } fields;
};
struct GCTevColorRegisters { u8 reserved[0x2c4]; GCTevColorRegister ra[4]; GCTevColorRegister bg[4]; };
#define GC_TEV_COLOR (reinterpret_cast<GCTevColorRegisters *>(gsgfxState))
inline void GSgfx_GCWriteTevColor(s32 id, GCColor4 color) {
    GC_TEV_COLOR->ra[id].fields.low = color.r;
    GC_TEV_COLOR->ra[id].fields.high = color.a;
    GC_TEV_COLOR->bg[id].fields.low = color.b;
    GC_TEV_COLOR->bg[id].fields.high = color.g;
    gsgfxState->dirtyGroups[9] |= 1 << id;
    GC_FIELD(u32, (u32)id * 5 + 0xa11) = *(u32 *)&color;
    GC_FIELD(u8, (u32)id * 5 + 0xa10) = 0;
}
union GCTevKSelRegister {
    u32 value;
    struct { u32 address:8, kasel1:5, kcsel1:5, kasel0:5, kcsel0:5, swap1:2, swap0:2; } fields;
};
struct GCTevKSelRegisters { u8 reserved[0x204]; GCTevKSelRegister ksel[8]; };
#define GC_TEV_KSEL (reinterpret_cast<GCTevKSelRegisters *>(gsgfxState))
inline void GSgfx_GCWriteTevKColorSel(s32 stage, s32 sel) {
    s32 reg = stage >> 1;
    if (stage & 1) GC_TEV_KSEL->ksel[reg].fields.kcsel1 = sel;
    else GC_TEV_KSEL->ksel[reg].fields.kcsel0 = sel;
    gsgfxState->dirtyGroups[5] |= 1 << reg;
    GC_FIELD(s32, (u32)stage * 4 + 0xa24) = sel;
}
inline void GSgfx_GCWriteTevKAlphaSel(s32 stage, s32 sel) {
    s32 reg = stage >> 1;
    if (stage & 1) GC_TEV_KSEL->ksel[reg].fields.kasel1 = sel;
    else GC_TEV_KSEL->ksel[reg].fields.kasel0 = sel;
    gsgfxState->dirtyGroups[5] |= 1 << reg;
    GC_FIELD(s32, (u32)stage * 4 + 0xa64) = sel;
}
inline void GSgfx_GCWriteTevSwapMode(s32 stage, s32 raster, s32 texture) {
    GC_TEV_ENV->alpha[stage].fields.rasterSwap = raster;
    GC_TEV_ENV->alpha[stage].fields.textureSwap = texture;
    gsgfxState->dirtyGroups[7] |= 1 << stage;
    GC_FIELD(s32, (u32)stage * 8 + 0xaa4) = raster; GC_FIELD(s32, (u32)stage * 8 + 0xaa8) = texture;
}
inline void GSgfx_GCWriteTevSwapModeTable(s32 table, s32 red, s32 green, s32 blue, s32 alpha) {
    GC_TEV_KSEL->ksel[table * 2].fields.swap0 = red;
    GC_TEV_KSEL->ksel[table * 2].fields.swap1 = green;
    GC_TEV_KSEL->ksel[table * 2 + 1].fields.swap0 = blue;
    GC_TEV_KSEL->ksel[table * 2 + 1].fields.swap1 = alpha;
    gsgfxState->dirtyGroups[5] |= 1 << (table * 2);
    gsgfxState->dirtyGroups[5] |= 1 << (table * 2 + 1);
    GC_FIELD(s32, (u32)table * 16 + 0xb24) = red; GC_FIELD(s32, (u32)table * 16 + 0xb28) = green;
    GC_FIELD(s32, (u32)table * 16 + 0xb2c) = blue; GC_FIELD(s32, (u32)table * 16 + 0xb30) = alpha;
}
union GCIndScaleRegister {
    u32 value;
    struct { u32 address:8, reserved:8, t1:4, s1:4, t0:4, s0:4; } fields;
};
struct GCIndScaleRegisters { u8 reserved[0x7c]; GCIndScaleRegister scale[2]; };
#define GC_IND_SCALE (reinterpret_cast<GCIndScaleRegisters *>(gsgfxState))
inline void GSgfx_GCWriteIndTexOrder(s32 stage, s32 coord, s32 map) {
    switch (stage) {
    case 0: gsgfxState->indirectReference.indirectOrder.texture0 = map; gsgfxState->indirectReference.indirectOrder.coordinate0 = coord; break;
    case 1: gsgfxState->indirectReference.indirectOrder.texture1 = map; gsgfxState->indirectReference.indirectOrder.coordinate1 = coord; break;
    case 2: gsgfxState->indirectReference.indirectOrder.texture2 = map; gsgfxState->indirectReference.indirectOrder.coordinate2 = coord; break;
    case 3: gsgfxState->indirectReference.indirectOrder.texture3 = map; gsgfxState->indirectReference.indirectOrder.coordinate3 = coord; break;
    }
    gsgfxState->dirty |= 0x2000;
    gsgfxState->dirtyGroups[2] |= 1 << coord;
    GC_FIELD(s32, (u32)stage * 8 + 0xb74) = coord; GC_FIELD(s32, (u32)stage * 8 + 0xb78) = map;
}
inline void GSgfx_GCWriteIndTexCoordScale(s32 stage, s32 scaleS, s32 scaleT) {
    s32 reg = stage >> 1;
    if (stage & 1) {
        GC_IND_SCALE->scale[reg].fields.s1 = scaleS;
        GC_IND_SCALE->scale[reg].fields.t1 = scaleT;
    } else {
        GC_IND_SCALE->scale[reg].fields.s0 = scaleS;
        GC_IND_SCALE->scale[reg].fields.t1 = scaleT;
    }
    gsgfxState->dirtyGroups[1] |= 1 << reg;
    GC_FIELD(s32, (u32)stage * 8 + 0xb94) = scaleS; GC_FIELD(s32, (u32)stage * 8 + 0xb98) = scaleT;
}
inline void GSgfx_GCWriteFogColor(GCColor4 color) {
    gsgfxState->fogColor.bytes.payload[0] = color.r;
    gsgfxState->fogColor.bytes.payload[1] = color.g;
    gsgfxState->fogColor.bytes.payload[2] = color.b;
    gsgfxState->dirty |= 0x20000;
    GC_FIELD(u32, 0xc09) = *(u32 *)&color;
    GC_FIELD(u8, 0xc08) = 0;
}
static inline void GCFlushCP(u8 address, u32 value) {
    GCWriteByte(8); GCWriteByte(address); GCWriteWord(value);
}

extern void GSgfxVideoGetEFBSize(u16 *width, u16 *height);

void GSgfx_GCWriteFog(u32 type, f32 start, f32 end, f32 nearPlane, f32 farPlane);
void GSgfx_GCWriteTexCoordGen(u32 coordinate, s32 type, u32 source, s32 matrix, u8 normalize, s32 postMatrix);
void GSgfx_GCFlushState(void);

void GSgfx_GCFirstInit(void) {
    memset(&_gcGlobalRegState, 0, sizeof(_gcGlobalRegState));
    _gcGlobalRegState.field0 = 0;
    _gcGlobalRegState.field1 = 0;
    _gcGlobalRegState.pixelFormat = 0;
    _gcGlobalRegState.depthFormat = 0;
    _gcGlobalRegState.field4 = 0;
}

void GSgfx_GCInitState(void) {
    u32 i = 0;
    gsgfxState->bp30[0].value = 0;
    gsgfxState->bp30[0].fields.address = 0x0;
    gsgfxState->bp30[1].value = 0;
    gsgfxState->bp30[1].fields.address = 0x40;
    gsgfxState->bp30[2].value = 0;
    gsgfxState->bp30[2].fields.address = 0x41;
    gsgfxState->bp30[3].value = 0;
    gsgfxState->bp30[3].fields.address = 0x42;
    gsgfxState->bp30[4].value = 0;
    gsgfxState->bp30[4].fields.address = 0x43;
    gsgfxState->bp30[5].value = 0;
    gsgfxState->bp30[5].fields.address = 0x47;
    gsgfxState->bp30[6].value = 0;
    gsgfxState->bp30[6].fields.address = 0x48;
    gsgfxState->tevOrder[0].value = 0;
    gsgfxState->tevOrder[0].fields.address = 0x28;
    gsgfxState->tevOrder[1].value = 0;
    gsgfxState->tevOrder[1].fields.address = 0x29;
    gsgfxState->tevOrder[2].value = 0;
    gsgfxState->tevOrder[2].fields.address = 0x2a;
    gsgfxState->tevOrder[3].value = 0;
    gsgfxState->tevOrder[3].fields.address = 0x2b;
    gsgfxState->tevOrder[4].value = 0;
    gsgfxState->tevOrder[4].fields.address = 0x2c;
    gsgfxState->tevOrder[5].value = 0;
    gsgfxState->tevOrder[5].fields.address = 0x2d;
    gsgfxState->tevOrder[6].value = 0;
    gsgfxState->tevOrder[6].fields.address = 0x2e;
    gsgfxState->tevOrder[7].value = 0;
    gsgfxState->tevOrder[7].fields.address = 0x2f;
    gsgfxState->indirectReference.value = 0;
    gsgfxState->indirectReference.fields.address = 0x27;
    gsgfxState->indirectScale[0].value = 0;
    gsgfxState->indirectScale[0].fields.address = 0x25;
    gsgfxState->indirectScale[1].value = 0;
    gsgfxState->indirectScale[1].fields.address = 0x26;
    for (; i < 8; ++i) {
        gsgfxState->textureMode0[i].value = 0;
        gsgfxState->textureMode1[i].value = 0;
        gsgfxState->textureImage0[i].value = 0;
        gsgfxState->textureImage1[i].value = 0;
        gsgfxState->textureImage2[i].value = 0;
        gsgfxState->textureImage3[i].value = 0;
        gsgfxState->textureTlut[i].value = 0;
        gsgfxState->textureMode0[i].fields.address = GSgfx_GCTexMode0Ids[i];
        gsgfxState->textureMode1[i].fields.address = GSgfx_GCTexMode1Ids[i];
        gsgfxState->textureImage0[i].fields.address = GSgfx_GCTexImage0Ids[i];
        gsgfxState->textureImage1[i].fields.address = GSgfx_GCTexImage1Ids[i];
        gsgfxState->textureImage2[i].fields.address = GSgfx_GCTexImage2Ids[i];
        gsgfxState->textureImage3[i].fields.address = GSgfx_GCTexImage3Ids[i];
        gsgfxState->textureTlut[i].fields.address = GSgfx_GCTexTlutIds[i];
    }
    gsgfxState->bp1A4[0].value = 0;
    gsgfxState->bp1A4[0].fields.address = 0x64;
    gsgfxState->bp1A4[1].value = 0;
    gsgfxState->bp1A4[1].fields.address = 0x65;
    gsgfxState->textureSizeS[0].value = 0;
    gsgfxState->textureSizeT[0].value = 0;
    gsgfxState->textureSizeS[0].fields.address = 0x30;
    gsgfxState->textureSizeT[0].fields.address = 0x31;
    gsgfxState->textureSizeS[1].value = 0;
    gsgfxState->textureSizeT[1].value = 0;
    gsgfxState->textureSizeS[1].fields.address = 0x32;
    gsgfxState->textureSizeT[1].fields.address = 0x33;
    gsgfxState->textureSizeS[2].value = 0;
    gsgfxState->textureSizeT[2].value = 0;
    gsgfxState->textureSizeS[2].fields.address = 0x34;
    gsgfxState->textureSizeT[2].fields.address = 0x35;
    gsgfxState->textureSizeS[3].value = 0;
    gsgfxState->textureSizeT[3].value = 0;
    gsgfxState->textureSizeS[3].fields.address = 0x36;
    gsgfxState->textureSizeT[3].fields.address = 0x37;
    gsgfxState->textureSizeS[4].value = 0;
    gsgfxState->textureSizeT[4].value = 0;
    gsgfxState->textureSizeS[4].fields.address = 0x38;
    gsgfxState->textureSizeT[4].fields.address = 0x39;
    gsgfxState->textureSizeS[5].value = 0;
    gsgfxState->textureSizeT[5].value = 0;
    gsgfxState->textureSizeS[5].fields.address = 0x3a;
    gsgfxState->textureSizeT[5].fields.address = 0x3b;
    gsgfxState->textureSizeS[6].value = 0;
    gsgfxState->textureSizeT[6].value = 0;
    gsgfxState->textureSizeS[6].fields.address = 0x3c;
    gsgfxState->textureSizeT[6].fields.address = 0x3d;
    gsgfxState->textureSizeS[7].value = 0;
    gsgfxState->textureSizeT[7].value = 0;
    gsgfxState->textureSizeS[7].fields.address = 0x3e;
    gsgfxState->textureSizeT[7].fields.address = 0x3f;
    gsgfxState->bp1EC.value = 0;
    gsgfxState->bp1EC.fields.address = 0x22;
    GC_REGISTER(0x1f0).value = 0;
    GC_REGISTER(0x1f4).value = 0;
    gsgfxState->bp1F8[0].value = 0;
    gsgfxState->bp1F8[0].fields.address = 0xf3;
    gsgfxState->tevColorA[0].value = 0;
    gsgfxState->tevColorB[0].value = 0;
    gsgfxState->tevColorA[0].fields.address = 0xe0;
    gsgfxState->tevColorB[0].fields.address = 0xe1;
    gsgfxState->tevColorA[0].color.bank = 0;
    gsgfxState->tevColorB[0].color.bank = 0;
    gsgfxState->tevColorA[1].value = 0;
    gsgfxState->tevColorB[1].value = 0;
    gsgfxState->tevColorA[1].fields.address = 0xe2;
    gsgfxState->tevColorB[1].fields.address = 0xe3;
    gsgfxState->tevColorA[1].color.bank = 0;
    gsgfxState->tevColorB[1].color.bank = 0;
    gsgfxState->tevColorA[2].value = 0;
    gsgfxState->tevColorB[2].value = 0;
    gsgfxState->tevColorA[2].fields.address = 0xe4;
    gsgfxState->tevColorB[2].fields.address = 0xe5;
    gsgfxState->tevColorA[2].color.bank = 0;
    gsgfxState->tevColorB[2].color.bank = 0;
    gsgfxState->tevColorA[3].value = 0;
    gsgfxState->tevColorB[3].value = 0;
    gsgfxState->tevColorA[3].fields.address = 0xe6;
    gsgfxState->tevColorB[3].fields.address = 0xe7;
    gsgfxState->tevColorA[3].color.bank = 0;
    gsgfxState->tevColorB[3].color.bank = 0;
    gsgfxState->tevConstantColorA[0].value = 0;
    gsgfxState->tevConstantColorB[0].value = 0;
    gsgfxState->tevConstantColorA[0].fields.address = 0xe0;
    gsgfxState->tevConstantColorB[0].fields.address = 0xe1;
    gsgfxState->tevConstantColorA[0].color.bank = 1;
    gsgfxState->tevConstantColorB[0].color.bank = 1;
    gsgfxState->tevConstantColorA[1].value = 0;
    gsgfxState->tevConstantColorB[1].value = 0;
    gsgfxState->tevConstantColorA[1].fields.address = 0xe2;
    gsgfxState->tevConstantColorB[1].fields.address = 0xe3;
    gsgfxState->tevConstantColorA[1].color.bank = 1;
    gsgfxState->tevConstantColorB[1].color.bank = 1;
    gsgfxState->tevConstantColorA[2].value = 0;
    gsgfxState->tevConstantColorB[2].value = 0;
    gsgfxState->tevConstantColorA[2].fields.address = 0xe4;
    gsgfxState->tevConstantColorB[2].fields.address = 0xe5;
    gsgfxState->tevConstantColorA[2].color.bank = 1;
    gsgfxState->tevConstantColorB[2].color.bank = 1;
    gsgfxState->tevConstantColorA[3].value = 0;
    gsgfxState->tevConstantColorB[3].value = 0;
    gsgfxState->tevConstantColorA[3].fields.address = 0xe6;
    gsgfxState->tevConstantColorB[3].fields.address = 0xe7;
    gsgfxState->tevConstantColorA[3].color.bank = 1;
    gsgfxState->tevConstantColorB[3].color.bank = 1;
    gsgfxState->bp1F8[1].value = 0;
    gsgfxState->bp1F8[1].fields.address = 0xf4;
    gsgfxState->bp200.value = 0;
    gsgfxState->bp200.fields.address = 0xf5;
    gsgfxState->tevConstantSelect[0].value = 0;
    gsgfxState->tevConstantSelect[0].fields.address = 0xf6;
    gsgfxState->tevConstantSelect[1].value = 0;
    gsgfxState->tevConstantSelect[1].fields.address = 0xf7;
    gsgfxState->tevConstantSelect[2].value = 0;
    gsgfxState->tevConstantSelect[2].fields.address = 0xf8;
    gsgfxState->tevConstantSelect[3].value = 0;
    gsgfxState->tevConstantSelect[3].fields.address = 0xf9;
    gsgfxState->tevConstantSelect[4].value = 0;
    gsgfxState->tevConstantSelect[4].fields.address = 0xfa;
    gsgfxState->tevConstantSelect[5].value = 0;
    gsgfxState->tevConstantSelect[5].fields.address = 0xfb;
    gsgfxState->tevConstantSelect[6].value = 0;
    gsgfxState->tevConstantSelect[6].fields.address = 0xfc;
    gsgfxState->tevConstantSelect[7].value = 0;
    gsgfxState->tevConstantSelect[7].fields.address = 0xfd;
    for (i = 0; i < 8; i += 2) {
        gsgfxState->tevConstantSelect[i].swap.selector0 = 0;
        gsgfxState->tevConstantSelect[i].swap.selector1 = 1;
        gsgfxState->tevConstantSelect[i + 1].swap.selector0 = 2;
        gsgfxState->tevConstantSelect[i + 1].swap.selector1 = 3;
    }
    for (i = 0; i < 16; ++i) {
        gsgfxState->tevColorEnvironment[i].value = 0;
        gsgfxState->tevAlphaEnvironment[i].value = 0;
        gsgfxState->tevColorEnvironment[i].fields.address = 0xC0 + i * 2;
        gsgfxState->tevAlphaEnvironment[i].fields.address = 0xC1 + i * 2;
    }
    for (i = 0; i < 16; ++i) {
        gsgfxState->tevIndirect[i].value = 0;
        gsgfxState->tevIndirect[i].fields.address = 0x10 + i;
    }
    gsgfxState->bp350.value = 0;
    gsgfxState->bp350.fields.address = 0xf;
    *reinterpret_cast<u32 *>(&gsgfxState->fogA) = 0;
    *reinterpret_cast<u32 *>(&gsgfxState->fogB) = 0;
    *reinterpret_cast<u32 *>(&gsgfxState->fogExponent) = 0;
    *reinterpret_cast<u32 *>(&gsgfxState->fogC) = 0;
    gsgfxState->fogA.address = 0xee;
    gsgfxState->fogB.address = 0xef;
    gsgfxState->fogExponent.address = 0xf0;
    gsgfxState->fogC.address = 0xf1;
    gsgfxState->fogColor.value = 0;
    gsgfxState->fogColor.fields.address = 0xf2;
    gsgfxState->bp2F8[0].value = 0;
    gsgfxState->bp2F8[0].fields.address = 0xe8;
    gsgfxState->bp2F8[1].value = 0;
    gsgfxState->bp2F8[1].fields.address = 0xe9;
    gsgfxState->bp2F8[2].value = 0;
    gsgfxState->bp2F8[2].fields.address = 0xea;
    gsgfxState->bp2F8[3].value = 0;
    gsgfxState->bp2F8[3].fields.address = 0xeb;
    gsgfxState->bp2F8[4].value = 0;
    gsgfxState->bp2F8[4].fields.address = 0xec;
    gsgfxState->bp2F8[5].value = 0;
    gsgfxState->bp2F8[5].fields.address = 0xed;
    gsgfxState->bp354.value = 0;
    gsgfxState->bp354.fields.address = 0x68;
    gsgfxState->bp30[7].value = 0;
    gsgfxState->bp30[7].fields.address = 0x20;
    gsgfxState->bp30[8].value = 0;
    gsgfxState->bp30[8].fields.address = 0x21;
    gsgfxState->dirty = 0;
    gsgfxState->dirtyGroups[0] = 0;
    gsgfxState->dirtyGroups[1] = 0;
    gsgfxState->dirtyGroups[2] = 0;
    gsgfxState->dirtyGroups[3] = 0;
    gsgfxState->dirtyGroups[4] = 0;
    gsgfxState->dirtyGroups[6] = 0;
    gsgfxState->dirtyGroups[7] = 0;
    gsgfxState->dirtyGroups[8] = 0;
    gsgfxState->dirtyGroups[9] = 0;
    gsgfxState->dirtyGroups[5] = 0;
    gsgfxState->dirtyGroups[10] = 0;
}

void GSgfx_GCReset(void) {
    u32 i;
    GCColor4 colorA = {0, 0, 0, 0};
    GCColor4 colorB = {255, 255, 255, 255};
    for (i = 0; (s32)i < 8; ++i) {
        gsgfxState->textureGenerators[i].type = 1;
        gsgfxState->textureGenerators[i].source = i + 4;
        gsgfxState->textureGenerators[i].matrix = 60;
        gsgfxState->textureGenerators[i].normalize = 0;
        gsgfxState->textureGenerators[i].postMatrix = 125;
        GSgfx_GCWriteTexCoordGen(i, 1, i + 4, 60, 0, 125);
    }
    GC_BYTE(0x3f8) = 1;
    GC_REG(0x30, GCGenModeRegister).texGens = 1;
    gsgfxState->dirty |= 0x02000001;
    GC_BYTE(0x3f8) = 1;
    GC_BYTE(0x3fc) = 6; GC_WORD(0x400) = 0;
    GC_BYTE(0x1ef) = 6; GC_REG(0x1ec, GCLineSizeRegister).lineOffset = 0;
    gsgfxState->dirty |= 0x400;
    GC_BYTE(0x3fc) = 6; GC_WORD(0x400) = 0;
    GC_BYTE(0x404) = 6; GC_WORD(0x408) = 0;
    GC_BYTE(0x1ee) = 6; GC_REG(0x1ec, GCLineSizeRegister).pointOffset = 0;
    gsgfxState->dirty |= 0x400;
    GC_BYTE(0x404) = 6; GC_WORD(0x408) = 0;
    for (i = 0; i < 8; ++i) {
        GC_BYTE(0x40c + i * 2) = 0; GC_BYTE(0x40d + i * 2) = 0;
        GC_REG(0x1ad + i * 4, GCTexCoordSizeFlags).lineOffset = 0;
        GC_REG(0x1ad + i * 4, GCTexCoordSizeFlags).pointOffset = 0;
        gsgfxState->dirtyGroups[2] |= 1 << i;
        GC_BYTE(0x40c + i * 2) = 0; GC_BYTE(0x40d + i * 2) = 0;
    }
    GC_BYTE(0x438) = 0; GC_REG(0x30, GCGenModeRegister).coplanar = 0;
    gsgfxState->dirty |= 1; GC_BYTE(0x438) = 0;
    GC_WORD(0x43c) = 2; GSgfx_GCWriteCullMode(GX_CULL_BACK); GC_WORD(0x43c) = 2;
    GC_WORD(0x440) = 0; GC_WORD(0x54) = 0;
    gsgfxState->dirty |= 0x04000000; GC_WORD(0x440) = 0;
    GC_HALF(0x444) = 0; GC_HALF(0x446) = 0;
    GC_WORD(0x44c) = 0; GC_WORD(0x450) = 0;
    GSgfxVideoGetEFBSize(&GC_HALF(0x448), &GC_HALF(0x44a));
    GSgfx_GCSetScissorCached(0, 0, GC_HALF(0x448), GC_HALF(0x44a), 0, 0);
    gsgfxState->viewportX = 0.0f; gsgfxState->viewportY = 0.0f;
    u16 efbWidth = GC_HALF(0x448);
    gsgfxState->viewportWidth = __OSu16tof32(&efbWidth);
    u16 efbHeight = GC_HALF(0x44a);
    gsgfxState->viewportHeight = __OSu16tof32(&efbHeight);
    gsgfxState->viewportNear = 0.0f; gsgfxState->viewportFar = 1.0f;
    gsgfxState->viewportField = 1;
    GSgfx_GCWriteViewport(gsgfxState->viewportX, gsgfxState->viewportY, gsgfxState->viewportWidth, gsgfxState->viewportHeight, gsgfxState->viewportNear, gsgfxState->viewportFar, gsgfxState->viewportField);
    GC_BYTE(0x454) = 0; GC_REG(0x30, GCGenModeRegister).channels = 0;
    gsgfxState->dirty |= 0x01000001; GC_BYTE(0x454) = 0;
    for (i = 0; i < 4; ++i) {
        GC_FIELD(u8, i * 24 + 0x458) = 0; GC_FIELD(s32, i * 24 + 0x45c) = 0;
        GC_FIELD(s32, i * 24 + 0x460) = 1; GC_FIELD(s32, i * 24 + 0x464) = 0;
        GC_FIELD(s32, i * 24 + 0x468) = 0; GC_FIELD(s32, i * 24 + 0x46c) = 2;
        GSgfx_GCWriteChanCtrl(i, 0, 0, 1, 0, 0, 2);
    }
    for (i = 0; i < 4; ++i) {
        GC_FIELD(u32, i * 5 + 0x4b9) = *(u32 *)&colorA;
        GSgfx_GCWriteAmbColor(i + 4, colorA);
    }
    for (i = 0; i < 4; ++i) {
        GC_FIELD(u32, i * 5 + 0x4c3) = *(u32 *)&colorB;
        GSgfx_GCWriteMatColor(i + 4, colorB);
    }
    // Keep the cache and register indices separate for MWCC strength reduction.
    struct { u32 cache; u32 stage; } tev;
    for (i = 0, tev.stage = 0; i < 16; ++tev.stage, ++i) {
        if ((s32)i < 8) {
            GC_FIELD(s32, tev.stage * 12 + 0x4cc) = i;
            GC_FIELD(s32, tev.stage * 12 + 0x4d0) = i;
            GC_FIELD(s32, tev.stage * 12 + 0x4d4) = 4;
            GSgfx_GCWriteTevOrder(i, i, i, 4);
        } else {
            GC_FIELD(s32, tev.stage * 12 + 0x4cc) = 255;
            GC_FIELD(s32, tev.stage * 12 + 0x4d0) = 255;
            GC_FIELD(s32, tev.stage * 12 + 0x4d4) = 255;
            GSgfx_GCWriteTevOrder(i, 255, 255, 255);
        }
    }
    GC_BYTE(0x58c) = 1; GC_REG(0x30, GCGenModeRegister).tevStages = 0;
    gsgfxState->dirty |= 1; GC_BYTE(0x58c) = 1;
    for (tev.cache = 0, tev.stage = 0; tev.stage < 16; ++tev.cache, ++tev.stage) {
        gsgfxState->colorInputs[tev.cache].a = 15;
        gsgfxState->colorInputs[tev.cache].b = 10;
        gsgfxState->colorInputs[tev.cache].c = 8;
        gsgfxState->colorInputs[tev.cache].d = 15;
        GSgfx_GCWriteTevColorIn(tev.stage, 15, 10, 8, 15);
        gsgfxState->alphaInputs[tev.cache].a = 7;
        gsgfxState->alphaInputs[tev.cache].b = 5;
        gsgfxState->alphaInputs[tev.cache].c = 4;
        gsgfxState->alphaInputs[tev.cache].d = 7;
        GSgfx_GCWriteTevAlphaIn(tev.stage, 7, 5, 4, 7);
        gsgfxState->colorOperations[tev.cache].operation = 0;
        gsgfxState->colorOperations[tev.cache].bias = 0;
        gsgfxState->colorOperations[tev.cache].scale = 0;
        gsgfxState->colorOperations[tev.cache].clamp = 1;
        gsgfxState->colorOperations[tev.cache].output = 0;
        GSgfx_GCWriteTevColorOp(tev.stage, 0, 0, 0, 1, 0);
        gsgfxState->alphaOperations[tev.cache].operation = 0;
        gsgfxState->alphaOperations[tev.cache].bias = 0;
        gsgfxState->alphaOperations[tev.cache].scale = 0;
        gsgfxState->alphaOperations[tev.cache].clamp = 1;
        gsgfxState->alphaOperations[tev.cache].output = 0;
        GSgfx_GCWriteTevAlphaOp(tev.stage, 0, 0, 0, 1, 0);
    }
    for (i = 0; i < 4; ++i) {
        GC_FIELD(u32, i * 5 + 0xa11) = *(u32 *)&colorA;
        GSgfx_GCWriteTevColor(i, colorA);
    }
    for (i = 0; i < 16; ++i) {
        GC_FIELD(s32, i * 4 + 0xa24) = 12;
        GSgfx_GCWriteTevKColorSel(i, 12);
        GC_FIELD(s32, i * 4 + 0xa64) = 28;
        GSgfx_GCWriteTevKAlphaSel(i, 28);
        GC_FIELD(s32, i * 8 + 0xaa4) = 0; GC_FIELD(s32, i * 8 + 0xaa8) = 0;
        GSgfx_GCWriteTevSwapMode(i, 0, 0);
    }
    for (i = 0; i < 4; ++i) {
        GC_FIELD(s32, i * 16 + 0xb24) = 0; GC_FIELD(s32, i * 16 + 0xb28) = 1;
        GC_FIELD(s32, i * 16 + 0xb2c) = 2; GC_FIELD(s32, i * 16 + 0xb30) = 3;
        GSgfx_GCWriteTevSwapModeTable(i, 0, 1, 2, 3);
    }
    for (i = 0; i < 16; ++i) {
        gsgfxState->indirectMode[i] = 1;
        gsgfxState->tevIndirect[(s32)i].indirect.stage = 0;
        gsgfxState->tevIndirect[(s32)i].indirect.format = 0;
        gsgfxState->tevIndirect[(s32)i].indirect.bias = 0;
        gsgfxState->tevIndirect[(s32)i].indirect.alpha = 0;
        gsgfxState->tevIndirect[(s32)i].indirect.matrix = 0;
        gsgfxState->tevIndirect[(s32)i].indirect.wrapS = 0;
        gsgfxState->tevIndirect[(s32)i].indirect.wrapT = 0;
        gsgfxState->tevIndirect[(s32)i].indirect.originalLod = 0;
        gsgfxState->tevIndirect[(s32)i].indirect.addPrevious = 0;
        gsgfxState->dirtyGroups[10] |= 1 << i;
        gsgfxState->indirectMode[i] = 2; gsgfxState->indirectMode[i] = 1;
    }
    GC_BYTE(0x58d) = 0; GC_REG(0x30, GCGenModeRegister).indirectStages = 0;
    gsgfxState->dirty |= 1; GC_BYTE(0x58d) = 0;
    for (i = 0; i < 4; ++i) {
        GC_FIELD(s32, i * 8 + 0xb74) = i; GC_FIELD(s32, i * 8 + 0xb78) = i;
        GSgfx_GCWriteIndTexOrder(i, i, i);
        GC_FIELD(s32, i * 8 + 0xb94) = 0; GC_FIELD(s32, i * 8 + 0xb98) = 0;
        GSgfx_GCWriteIndTexCoordScale(i, 0, 0);
    }
    GC_WORD(0xbb4) = 0;
    GC_WORD(0xbb8) = 4;
    GC_WORD(0xbbc) = 5;
    GC_WORD(0xbc0) = 0;
    GC_REG(0x38, GCBlendModeRegister).blend = 0;
    GC_REG(0x38, GCBlendModeRegister).logic = 0;
    GC_REG(0x38, GCBlendModeRegister).source = 4;
    GC_REG(0x38, GCBlendModeRegister).destination = 5;
    GC_REG(0x38, GCBlendModeRegister).subtract = 0;
    GC_REG(0x38, GCBlendModeRegister).operation = 0;
    gsgfxState->dirty |= 4;
    GC_WORD(0xbb4) = 0;
    GC_WORD(0xbb8) = 4;
    GC_WORD(0xbbc) = 5;
    GC_WORD(0xbc0) = 0;
    GC_BYTE(0xbc4) = 1;
    GC_REG(0x38, GCBlendModeRegister).color = 1;
    gsgfxState->dirty |= 4;
    GC_BYTE(0xbc4) = 1;
    GC_BYTE(0xbc5) = 1;
    GC_REG(0x38, GCBlendModeRegister).alpha = 1;
    gsgfxState->dirty |= 4;
    GC_BYTE(0xbc5) = 1;
    GC_BYTE(0xbe4) = 1;
    GC_WORD(0xbe8) = 3;
    GC_BYTE(0xbec) = 1;
    gsgfxState->bp30[1].copyDepth.test = 1;
    gsgfxState->bp30[1].copyDepth.function = 3;
    gsgfxState->bp30[1].copyDepth.update = 1;
    gsgfxState->dirty |= 2;
    GC_BYTE(0xbe4) = 1;
    GC_WORD(0xbe8) = 3;
    GC_BYTE(0xbec) = 1;
    GC_BYTE(0xbf0) = 1;
    gsgfxState->bp30[4].copyPixel.compare = 1;
    gsgfxState->dirty |= 0x10;
    GC_BYTE(0xbf0) = 1;
    GC_BYTE(0xbf1) = 1;
    GC_REG(0x38, GCBlendModeRegister).dither = 1;
    gsgfxState->dirty |= 4;
    GC_BYTE(0xbf1) = 1;
    GC_BYTE(0xbf2) = 0;
    GC_BYTE(0xbf3) = 0;
    GC_REG(0x3c, GCDstAlphaRegister).enable = 0;
    GC_REG(0x3c, GCDstAlphaRegister).alpha = 0;
    gsgfxState->dirty |= 8;
    GC_BYTE(0xbf2) = 0;
    GC_BYTE(0xbf3) = 0;
    GC_WORD(0xbc8) = 7;
    GC_BYTE(0xbd4) = 0;
    GC_WORD(0xbcc) = 0;
    GC_WORD(0xbd0) = 7;
    GC_BYTE(0xbd5) = 0;
    GC_REG(0x1f8, GCAlphaCompareRegister).ref0 = 0;
    GC_REG(0x1f8, GCAlphaCompareRegister).ref1 = 0;
    GC_REG(0x1f8, GCAlphaCompareRegister).comp0 = 7;
    GC_REG(0x1f8, GCAlphaCompareRegister).comp1 = 7;
    GC_REG(0x1f8, GCAlphaCompareRegister).op = 0;
    gsgfxState->dirty |= 0x100;
    GC_WORD(0xbc8) = 7;
    GC_BYTE(0xbd4) = 0;
    GC_WORD(0xbcc) = 0;
    GC_WORD(0xbd0) = 7;
    GC_BYTE(0xbd5) = 0;
    GC_WORD(0xbd8) = 0;
    GC_WORD(0xbdc) = 0x11;
    GC_WORD(0xbe0) = 0;
    gsgfxState->bp1F8[1].fields.payload = 0;
    GC_REG(0x200, GCZTextureRegister).format = 0;
    GC_REG(0x200, GCZTextureRegister).op = 0;
    gsgfxState->dirty |= 0x200;
    GC_WORD(0xbd8) = 0;
    GC_WORD(0xbdc) = 0x11;
    GC_WORD(0xbe0) = 0;
    GC_WORD(0xbf4) = 0;
    GC_FLOAT(0xbf8) = 0.0f;
    GC_FLOAT(0xbfc) = 1000.0f;
    GC_FLOAT(0xc00) = 0.0f;
    GC_FLOAT(0xc04) = 1000.0f;
    GC_FIELD(u32, 0xc09) = *(u32 *)&colorA;
    GSgfx_GCWriteFog(0, 0.0f, 1000.0f, 0.0f, 1000.0f);
    GSgfx_GCWriteFogColor(colorA);
    GC_HALF(0xc0e) = 0;
    GC_BYTE(0xc0d) = 0;
    GC_REG(0x2f8, GCFogRangeRegister).enable = 0;
    GC_REG(0x2f8, GCFogRangeRegister).center = 342;
    gsgfxState->dirty |= 0x40000;
    GC_BYTE(0xc0d) = 0;
    GC_HALF(0xc0e) = 0;
    GSgfx_GCFlushState();
}

void GSgfx_GCInvalidateState(void) {
    u32 invalid = 0xFEFEFEFE;
    GC_WORD(0x358) = invalid;
    GC_WORD(0x35C) = invalid;
    GC_WORD(0x360) = invalid;
    GC_BYTE(0x364) = 0xFE;
    GC_WORD(0x368) = invalid;
    GC_WORD(0x36C) = invalid;
    GC_WORD(0x370) = invalid;
    GC_WORD(0x374) = invalid;
    GC_BYTE(0x378) = 0xFE;
    GC_WORD(0x37C) = invalid;
    GC_WORD(0x380) = invalid;
    GC_WORD(0x384) = invalid;
    GC_WORD(0x388) = invalid;
    GC_BYTE(0x38C) = 0xFE;
    GC_WORD(0x390) = invalid;
    GC_WORD(0x394) = invalid;
    GC_WORD(0x398) = invalid;
    GC_WORD(0x39C) = invalid;
    GC_BYTE(0x3A0) = 0xFE;
    GC_WORD(0x3A4) = invalid;
    GC_WORD(0x3A8) = invalid;
    GC_WORD(0x3AC) = invalid;
    GC_WORD(0x3B0) = invalid;
    GC_BYTE(0x3B4) = 0xFE;
    GC_WORD(0x3B8) = invalid;
    GC_WORD(0x3BC) = invalid;
    GC_WORD(0x3C0) = invalid;
    GC_WORD(0x3C4) = invalid;
    GC_BYTE(0x3C8) = 0xFE;
    GC_WORD(0x3CC) = invalid;
    GC_WORD(0x3D0) = invalid;
    GC_WORD(0x3D4) = invalid;
    GC_WORD(0x3D8) = invalid;
    GC_BYTE(0x3DC) = 0xFE;
    GC_WORD(0x3E0) = invalid;
    GC_WORD(0x3E4) = invalid;
    GC_WORD(0x3E8) = invalid;
    GC_WORD(0x3EC) = invalid;
    GC_BYTE(0x3F0) = 0xFE;
    GC_WORD(0x3F4) = invalid;
    GC_BYTE(0x3F8) = 0xFE;
    GC_BYTE(0x3FC) = 0;
    GC_WORD(0x400) = invalid;
    GC_BYTE(0x404) = 0;
    GC_WORD(0x408) = invalid;
    GC_BYTE(0x40C) = 0xFE;
    GC_BYTE(0x40D) = 0xFE;
    GC_BYTE(0x40E) = 0xFE;
    GC_BYTE(0x40F) = 0xFE;
    GC_BYTE(0x410) = 0xFE;
    GC_BYTE(0x411) = 0xFE;
    GC_BYTE(0x412) = 0xFE;
    GC_BYTE(0x413) = 0xFE;
    GC_BYTE(0x414) = 0xFE;
    GC_BYTE(0x415) = 0xFE;
    GC_BYTE(0x416) = 0xFE;
    GC_BYTE(0x417) = 0xFE;
    GC_BYTE(0x418) = 0xFE;
    GC_BYTE(0x419) = 0xFE;
    GC_BYTE(0x41A) = 0xFE;
    GC_BYTE(0x41B) = 0xFE;
    GC_WORD(0x41C) = invalid;
    GC_BYTE(0x438) = 0xFE;
    GC_WORD(0x43C) = invalid;
    GC_WORD(0x440) = invalid;
    GC_HALF(0x444) = 0xFEFE;
    GC_HALF(0x446) = 0xFEFE;
    GC_HALF(0x448) = 0xFEFE;
    GC_HALF(0x44A) = 0xFEFE;
    GC_WORD(0x44C) = invalid;
    GC_WORD(0x450) = invalid;
    gsgfxState->viewportX = -1.0f;
    gsgfxState->viewportY = -1.0f;
    gsgfxState->viewportWidth = -1.0f;
    gsgfxState->viewportHeight = -1.0f;
    gsgfxState->viewportNear = 0.0f;
    gsgfxState->viewportFar = 1.0f;
    gsgfxState->viewportField = invalid;
    GC_BYTE(0x454) = 0xFE;
    GC_BYTE(0x458) = 0xFE;
    GC_WORD(0x45C) = invalid;
    GC_WORD(0x460) = invalid;
    GC_WORD(0x464) = invalid;
    GC_WORD(0x468) = invalid;
    GC_WORD(0x46C) = invalid;
    GC_BYTE(0x470) = 0xFE;
    GC_WORD(0x474) = invalid;
    GC_WORD(0x478) = invalid;
    GC_WORD(0x47C) = invalid;
    GC_WORD(0x480) = invalid;
    GC_WORD(0x484) = invalid;
    GC_BYTE(0x488) = 0xFE;
    GC_WORD(0x48C) = invalid;
    GC_WORD(0x490) = invalid;
    GC_WORD(0x494) = invalid;
    GC_WORD(0x498) = invalid;
    GC_WORD(0x49C) = invalid;
    GC_BYTE(0x4A0) = 0xFE;
    GC_WORD(0x4A4) = invalid;
    GC_WORD(0x4A8) = invalid;
    GC_WORD(0x4AC) = invalid;
    GC_WORD(0x4B0) = invalid;
    GC_WORD(0x4B4) = invalid;
    GC_BYTE(0x4B8) = 1;
    GC_BYTE(0x4C2) = 1;
    GC_BYTE(0x4BD) = 1;
    GC_BYTE(0x4C7) = 1;
    for (u32 i = 0; i < 16; ++i) {
        gsgfxState->stageOrders[i].coordinate = invalid;
        gsgfxState->stageOrders[i].texture = invalid;
        gsgfxState->stageOrders[i].channel = invalid;
    }
    GC_BYTE(0x58C) = 0xFE;
    GC_BYTE(0x58D) = 0xFE;
    for (u32 i = 0; i < 16; ++i) {
        gsgfxState->colorInputs[i].a = invalid;
        gsgfxState->colorInputs[i].b = invalid;
        gsgfxState->colorInputs[i].c = invalid;
        gsgfxState->colorInputs[i].d = invalid;
    }
    for (u32 i = 0; i < 16; ++i) {
        gsgfxState->alphaInputs[i].a = invalid;
        gsgfxState->alphaInputs[i].b = invalid;
        gsgfxState->alphaInputs[i].c = invalid;
        gsgfxState->alphaInputs[i].d = invalid;
    }
    for (u32 i = 0; i < 16; ++i) {
        gsgfxState->colorOperations[i].operation = invalid;
        gsgfxState->colorOperations[i].bias = invalid;
        gsgfxState->colorOperations[i].scale = invalid;
        gsgfxState->colorOperations[i].clamp = 0xFE;
        gsgfxState->colorOperations[i].output = invalid;
    }
    for (u32 i = 0; i < 16; ++i) {
        gsgfxState->alphaOperations[i].operation = invalid;
        gsgfxState->alphaOperations[i].bias = invalid;
        gsgfxState->alphaOperations[i].scale = invalid;
        gsgfxState->alphaOperations[i].clamp = 0xFE;
        gsgfxState->alphaOperations[i].output = invalid;
    }
    GC_BYTE(0xA10) = 1;
    GC_BYTE(0xA15) = 1;
    GC_BYTE(0xA1A) = 1;
    GC_BYTE(0xA1F) = 1;
    GC_WORD(0xA24) = invalid;
    GC_WORD(0xA28) = invalid;
    GC_WORD(0xA2C) = invalid;
    GC_WORD(0xA30) = invalid;
    GC_WORD(0xA34) = invalid;
    GC_WORD(0xA38) = invalid;
    GC_WORD(0xA3C) = invalid;
    GC_WORD(0xA40) = invalid;
    GC_WORD(0xA44) = invalid;
    GC_WORD(0xA48) = invalid;
    GC_WORD(0xA4C) = invalid;
    GC_WORD(0xA50) = invalid;
    GC_WORD(0xA54) = invalid;
    GC_WORD(0xA58) = invalid;
    GC_WORD(0xA5C) = invalid;
    GC_WORD(0xA60) = invalid;
    GC_WORD(0xA64) = invalid;
    GC_WORD(0xA68) = invalid;
    GC_WORD(0xA6C) = invalid;
    GC_WORD(0xA70) = invalid;
    GC_WORD(0xA74) = invalid;
    GC_WORD(0xA78) = invalid;
    GC_WORD(0xA7C) = invalid;
    GC_WORD(0xA80) = invalid;
    GC_WORD(0xA84) = invalid;
    GC_WORD(0xA88) = invalid;
    GC_WORD(0xA8C) = invalid;
    GC_WORD(0xA90) = invalid;
    GC_WORD(0xA94) = invalid;
    GC_WORD(0xA98) = invalid;
    GC_WORD(0xA9C) = invalid;
    GC_WORD(0xAA0) = invalid;
    for (u32 i = 0; i < 16; ++i) {
        gsgfxState->stageSwaps[i].raster = invalid;
        gsgfxState->stageSwaps[i].texture = invalid;
    }
    GC_WORD(0xB24) = invalid;
    GC_WORD(0xB28) = invalid;
    GC_WORD(0xB2C) = invalid;
    GC_WORD(0xB30) = invalid;
    GC_WORD(0xB34) = invalid;
    GC_WORD(0xB38) = invalid;
    GC_WORD(0xB3C) = invalid;
    GC_WORD(0xB40) = invalid;
    GC_WORD(0xB44) = invalid;
    GC_WORD(0xB48) = invalid;
    GC_WORD(0xB4C) = invalid;
    GC_WORD(0xB50) = invalid;
    GC_WORD(0xB54) = invalid;
    GC_WORD(0xB58) = invalid;
    GC_WORD(0xB5C) = invalid;
    GC_WORD(0xB60) = invalid;
    for (u32 i = 0; i < 16; ++i) {
        gsgfxState->indirectMode[i] = 0xFE;
    }
    GC_WORD(0xB74) = invalid;
    GC_WORD(0xB78) = invalid;
    GC_WORD(0xB7C) = invalid;
    GC_WORD(0xB80) = invalid;
    GC_WORD(0xB84) = invalid;
    GC_WORD(0xB88) = invalid;
    GC_WORD(0xB8C) = invalid;
    GC_WORD(0xB90) = invalid;
    GC_WORD(0xB94) = invalid;
    GC_WORD(0xB98) = invalid;
    GC_WORD(0xB9C) = invalid;
    GC_WORD(0xBA0) = invalid;
    GC_WORD(0xBA4) = invalid;
    GC_WORD(0xBA8) = invalid;
    GC_WORD(0xBAC) = invalid;
    GC_WORD(0xBB0) = invalid;
    GC_WORD(0xBB4) = invalid;
    GC_WORD(0xBB8) = invalid;
    GC_WORD(0xBBC) = invalid;
    GC_WORD(0xBC0) = invalid;
    GC_BYTE(0xBC4) = 0xFE;
    GC_BYTE(0xBC5) = 0xFE;
    GC_WORD(0xBC8) = invalid;
    GC_WORD(0xBCC) = invalid;
    GC_WORD(0xBD0) = invalid;
    GC_BYTE(0xBD4) = 0xFE;
    GC_BYTE(0xBD5) = 0xFE;
    GC_WORD(0xBD8) = invalid;
    GC_WORD(0xBDC) = invalid;
    GC_WORD(0xBE0) = invalid;
    GC_BYTE(0xBE4) = 0xFE;
    GC_WORD(0xBE8) = invalid;
    GC_BYTE(0xBEC) = 0xFE;
    GC_BYTE(0xBF0) = 0xFE;
    GC_BYTE(0xBF1) = 0xFE;
    GC_BYTE(0xBF2) = 0xFE;
    GC_BYTE(0xBF3) = 0xFE;
    GC_WORD(0xBF4) = invalid;
    GC_FLOAT(0xBF8) = 4.2781243e9f;
    GC_FLOAT(0xBFC) = 4.2781243e9f;
    GC_FLOAT(0xC00) = 4.2781243e9f;
    GC_FLOAT(0xC04) = 4.2781243e9f;
    GC_BYTE(0xC08) = 1;
    GC_HALF(0xC0E) = 0xFEFE;
    GC_BYTE(0xC0D) = 0xFE;
}

void GSgfx_GCFlushState(void) {
    u32 i;
    gsgfxState->bp1EC.coordinateBias.flag = _gcGlobalRegState.field0;
    gsgfxState->bp354.mode.enabled = _gcGlobalRegState.field1;
    gsgfxState->bp30[4].pixel.pixelFormat = _gcGlobalRegState.pixelFormat;
    gsgfxState->bp30[4].pixel.depthFormat = _gcGlobalRegState.depthFormat;
    gsgfxState->bp30[3].field.mode = _gcGlobalRegState.field4;
    if (gsgfxState->dirty & 0x1000) GCFlushBP(gsgfxState->bp354.value);
    if (gsgfxState->dirtyGroups[3]) {
        for (i = 0; i < 8; ++i) {
            if (gsgfxState->dirtyGroups[3] & (1 << i)) {
                s32 format = gsgfxState->textureImage0[i].image.format;
                switch (format) {
                case 8: case 9: case 10:
                    GCFlushBP(gsgfxState->textureTlut[i].value);
                    break;
                default: break;
                }
                GCFlushBP(gsgfxState->textureMode0[i].value);
                GCFlushBP(gsgfxState->textureMode1[i].value);
                GCFlushBP(gsgfxState->textureImage0[i].value);
                GCFlushBP(gsgfxState->textureImage1[i].value);
                GCFlushBP(gsgfxState->textureImage2[i].value);
                GCFlushBP(gsgfxState->textureImage3[i].value);
            }
        }
        gsgfxState->dirtyGroups[3] = 0;
    }
    if (gsgfxState->dirtyGroups[2]) {
        for (i = 0; (s32)i < (GC_BYTE(0x31) & 7); ++i) {
            s32 coordinate = gsgfxState->indirectOrders[i].coordinate;
            if (gsgfxState->dirtyGroups[2] & (1 << coordinate)) {
                u32 texture = gsgfxState->indirectOrders[i].texture & 7;
                gsgfxState->textureSizeS[coordinate].dimension.size = gsgfxState->textureImage0[texture].image.width;
                gsgfxState->textureSizeT[coordinate].dimension.size = gsgfxState->textureImage0[texture].image.height;
            }
        }
        for (i = 0; (s32)i < ((GC_BYTE(0x32) >> 2) & 15) + 1; ++i) {
            s32 coordinate = gsgfxState->stageOrders[i].coordinate;
            if (coordinate != 255 && (gsgfxState->dirtyGroups[2] & (1 << coordinate))) {
                u32 texture = gsgfxState->stageOrders[i].texture & 7;
                gsgfxState->textureSizeS[coordinate].dimension.size = gsgfxState->textureImage0[texture].image.width;
                gsgfxState->textureSizeT[coordinate].dimension.size = gsgfxState->textureImage0[texture].image.height;
            }
        }
        for (i = 0; i < 8; ++i) {
            if (gsgfxState->dirtyGroups[2] & (1 << i)) {
                GCFlushBP(gsgfxState->textureSizeS[i].value);
                GCFlushBP(gsgfxState->textureSizeT[i].value);
            }
        }
        gsgfxState->dirtyGroups[2] = 0;
    }
    if (gsgfxState->dirtyGroups[4]) {
        i = 0;
        GCFlushBP(gsgfxState->bp350.value);
        for (; i < 8; ++i) {
            if (gsgfxState->dirtyGroups[4] & (1 << i)) {
                gsgfxState->bp1A4[0].tlutSource.source = gsgfxState->tlutUploads[i].source;
                gsgfxState->bp1A4[1].tlutRegion.count = gsgfxState->tlutUploads[i].count;
                gsgfxState->bp1A4[1].tlutRegion.region = gsgfxState->tlutUploads[i].region;
                GCFlushBP(gsgfxState->bp1A4[0].value);
                GCFlushBP(gsgfxState->bp1A4[1].value);
                GCFlushBP(gsgfxState->bp350.value);
            }
        }
        gsgfxState->dirty &= ~0x800;
        gsgfxState->dirtyGroups[4] = 0;
    }
    if (gsgfxState->dirty & 0x1) {
        GCFlushBP(GC_WORD(0x30));
    }
    if (gsgfxState->dirty & 0x2) {
        GCFlushBP(GC_WORD(0x34));
    }
    if (gsgfxState->dirty & 0x4) {
        GCFlushBP(GC_WORD(0x38));
    }
    if (gsgfxState->dirty & 0x8) {
        GCFlushBP(GC_WORD(0x3c));
    }
    if (gsgfxState->dirty & 0x10) {
        GCFlushBP(GC_WORD(0x40));
    }
    if (gsgfxState->dirty & 0x20) {
        GCFlushBP(GC_WORD(0x48));
        GCFlushBP(GC_WORD(0x44));
    }
    if (gsgfxState->dirty & 0x100) {
        GCFlushBP(GC_WORD(0x1f8));
    }
    if (gsgfxState->dirty & 0x200) {
        GCFlushBP(GC_WORD(0x1fc));
        GCFlushBP(GC_WORD(0x200));
    }
    if (gsgfxState->dirty & 0x400) {
        GCFlushBP(GC_WORD(0x1ec));
    }
    if (gsgfxState->dirtyGroups[0]) {
        for (i = 0; i < 8; ++i) {
            if (gsgfxState->dirtyGroups[0] & (1 << i)) {
                GCFlushBP(gsgfxState->tevOrder[i].value);
            }
        }
        gsgfxState->dirtyGroups[0] = 0;
    }
    if (gsgfxState->dirty & 0x2000) GCFlushBP(gsgfxState->indirectReference.value);
    if (gsgfxState->dirtyGroups[1]) {
        for (i = 0; i < 2; ++i) {
            if (gsgfxState->dirtyGroups[1] & (1 << i)) {
                GCFlushBP(gsgfxState->indirectScale[i].value);
            }
        }
        gsgfxState->dirtyGroups[1] = 0;
    }
    if (gsgfxState->dirtyGroups[6]) {
        for (i = 0; i < 16; ++i) {
            if (gsgfxState->dirtyGroups[6] & (1 << i)) {
                GCFlushBP(gsgfxState->tevColorEnvironment[i].value);
            }
        }
        gsgfxState->dirtyGroups[6] = 0;
    }
    if (gsgfxState->dirtyGroups[7]) {
        for (i = 0; i < 16; ++i) {
            if (gsgfxState->dirtyGroups[7] & (1 << i)) {
                GCFlushBP(gsgfxState->tevAlphaEnvironment[i].value);
            }
        }
        gsgfxState->dirtyGroups[7] = 0;
    }
    if (gsgfxState->dirtyGroups[8]) {
        for (i = 0; i < 4; ++i) {
            if (gsgfxState->dirtyGroups[8] & (1 << i)) {
                GCFlushBP(gsgfxState->tevColorA[i].value);
                GCFlushBP(gsgfxState->tevColorB[i].value);
                GCFlushBP(gsgfxState->tevColorB[i].value);
                GCFlushBP(gsgfxState->tevColorB[i].value);
            }
        }
        gsgfxState->dirtyGroups[8] = 0;
    }
    if (gsgfxState->dirtyGroups[9]) {
        for (i = 0; i < 4; ++i) {
            if (gsgfxState->dirtyGroups[9] & (1 << i)) {
                GCFlushBP(gsgfxState->tevConstantColorA[i].value);
                GCFlushBP(gsgfxState->tevConstantColorB[i].value);
            }
        }
        gsgfxState->dirtyGroups[9] = 0;
    }
    if (gsgfxState->dirtyGroups[5]) {
        for (i = 0; i < 8; ++i) {
            if (gsgfxState->dirtyGroups[5] & (1 << i)) {
                GCFlushBP(gsgfxState->tevConstantSelect[i].value);
            }
        }
        gsgfxState->dirtyGroups[5] = 0;
    }
    if (gsgfxState->dirtyGroups[10]) {
        for (i = 0; i < 16; ++i) {
            if (gsgfxState->dirtyGroups[10] & (1 << i)) {
                GCFlushBP(gsgfxState->tevIndirect[i].value);
            }
        }
        gsgfxState->dirtyGroups[10] = 0;
    }
    if (gsgfxState->dirty & 0x8000) {
        GCFlushBP(GC_WORD(0x2e4));
        GCFlushBP(GC_WORD(0x2e8));
        GCFlushBP(GC_WORD(0x2ec));
    }
    if (gsgfxState->dirty & 0x10000) {
        GCFlushBP(GC_WORD(0x2f0));
    }
    if (gsgfxState->dirty & 0x20000) {
        GCFlushBP(GC_WORD(0x2f4));
    }
    if (gsgfxState->dirty & 0x80000) {
        GCFlushBP(GC_WORD(0x2fc));
        GCFlushBP(GC_WORD(0x300));
        GCFlushBP(GC_WORD(0x304));
        GCFlushBP(GC_WORD(0x308));
        GCFlushBP(GC_WORD(0x30c));
    }
    if (gsgfxState->dirty & 0x40000) {
        GCFlushBP(GC_WORD(0x2f8));
    }
    if (gsgfxState->dirty & 0x4000) {
        GCFlushBP(GC_WORD(0x4c));
        GCFlushBP(GC_WORD(0x50));
    }
    if (gsgfxState->dirty & 0x800) {
        GCFlushBP(GC_WORD(0x350));
    }
    if (gsgfxState->dirty & 0x1000000) {
        GCFlushXF(0x1009, (GC_BYTE(0x33) >> 4) & 3);
    }
    if (gsgfxState->dirty & 0x2000000) {
        GCFlushXF(0x103f, GC_BYTE(0x33) & 15);
    }
    if (gsgfxState->dirty & 0x4000000) {
        GCFlushXF(0x1005, GC_WORD(0x54));
    }
    if (gsgfxState->dirty & 0xc0) {
        if (gsgfxState->dirty & 0x40) {
            GCFlushCP(0x30, gsgfxState->matrixIndices[0]);
        }
        if (gsgfxState->dirty & 0x80) {
            GCFlushCP(0x40, gsgfxState->matrixIndices[1]);
        }
        if ((gsgfxState->dirty & 0xc0) == 0xc0) {
            GCWriteByte(0x10);
            GCWriteHalf(1);
            GCWriteHalf(0x1018);
            GCWriteWord(gsgfxState->matrixIndices[0]);
            GCWriteWord(gsgfxState->matrixIndices[1]);
        } else if (gsgfxState->dirty & 0x40) {
            GCFlushXF(0x1018, gsgfxState->matrixIndices[0]);
        } else {
            GCFlushXF(0x1019, gsgfxState->matrixIndices[1]);
        }
    }
    gsgfxState->dirty = 0;
}

void GSgfx_GCWriteVtxDesc(const GCVertexDescriptor *descriptors) {
    s32 normalComponents;
    s32 colorComponents;
    s32 textureComponents;
    s32 positionMatrix;
    s32 textureMatrices;
    s32 position;
    s32 normal;
    s32 color0;
    s32 color1;
    s32 tex0;
    s32 tex1;
    s32 tex2;
    s32 tex3;
    s32 tex4;
    s32 tex5;
    s32 tex6;
    s32 tex7;
    s32 attribute;
    s32 normalType;
    s32 nbtType;
    const GCVertexDescriptor *descriptor;

    descriptor = descriptors;
    normalComponents = 0;
    colorComponents = 0;
    textureComponents = 0;
    positionMatrix = 0;
    textureMatrices = 0;
    position = 1;
    normal = 0;
    color0 = 0;
    color1 = 0;
    tex0 = 0;
    tex1 = 0;
    tex2 = 0;
    tex3 = 0;
    tex4 = 0;
    tex5 = 0;
    tex6 = 0;
    tex7 = 0;
    while ((attribute = descriptor->attribute) != 0xFF) {
        {
            switch (attribute) {
            case 0:
                positionMatrix = descriptor->type;
                break;
            case 1:
                textureMatrices = (textureMatrices & 0xFFFFFFFE) | descriptor->type;
                break;
            case 2:
                textureMatrices = (textureMatrices & 0xFFFFFFFD) | (descriptor->type * 2);
                break;
            case 3:
                textureMatrices = (textureMatrices & 0xFFFFFFFB) | (descriptor->type * 4);
                break;
            case 4:
                textureMatrices = (textureMatrices & 0xFFFFFFF7) | (descriptor->type * 8);
                break;
            case 5:
                textureMatrices = (textureMatrices & 0xFFFFFFEF) | (descriptor->type * 0x10);
                break;
            case 6:
                textureMatrices = (textureMatrices & 0xFFFFFFDF) | (descriptor->type << 5);
                break;
            case 7:
                textureMatrices = (textureMatrices & 0xFFFFFFBF) | (descriptor->type << 6);
                break;
            case 8:
                textureMatrices = (textureMatrices & 0xFFFFFF7F) | (descriptor->type << 7);
                break;
            case 9:
                position = descriptor->type;
                break;
            case 10:
                normalType = descriptor->type;
                if (normalType != 0) {
                    normal = normalType;
                    normalComponents = 1;
                }
                break;
            case 25:
                nbtType = descriptor->type;
                if (nbtType != 0) {
                    normal = nbtType;
                    normalComponents = 2;
                }
                break;
            case 11:
                color0 = descriptor->type;
                colorComponents += color0 != 0;
                break;
            case 12:
                color1 = descriptor->type;
                colorComponents += color1 != 0;
                break;
            case 13:
                tex0 = descriptor->type;
                textureComponents += tex0 != 0;
                break;
            case 14:
                tex1 = descriptor->type;
                textureComponents += tex1 != 0;
                break;
            case 15:
                tex2 = descriptor->type;
                textureComponents += tex2 != 0;
                break;
            case 16:
                tex3 = descriptor->type;
                textureComponents += tex3 != 0;
                break;
            case 17:
                tex4 = descriptor->type;
                textureComponents += tex4 != 0;
                break;
            case 18:
                tex5 = descriptor->type;
                textureComponents += tex5 != 0;
                break;
            case 19:
                tex6 = descriptor->type;
                textureComponents += tex6 != 0;
                break;
            case 20:
                tex7 = descriptor->type;
                textureComponents += tex7 != 0;
                break;
            }
        }
        ++descriptor;
    }
    GCWriteByte(8);
    GCWriteByte(0x50);
    GCWriteWord((s32) ((color1 << 0xF) | ((color0 << 0xD) | ((normal << 0xB) | ((position << 9) | (positionMatrix | (textureMatrices * 2)))))));
    GCWriteByte(8);
    GCWriteByte(0x60);
    GCWriteWord((s32) ((tex7 << 0xE) | ((tex6 << 0xC) | ((tex5 << 0xA) | ((tex4 << 8) | ((tex3 << 6) | ((tex2 * 0x10) | (tex0 | (tex1 * 4)))))))));
    GCWriteByte(0x10);
    GCWriteHalf(0);
    GCWriteHalf(0x1008);
    GCWriteWord((s32) ((textureComponents * 0x10) | (colorComponents | (normalComponents * 4))));
}

void GSgfx_GCWriteArray(GXAttr attribute, const void *base, u8 stride) {
    s32 index = 1;
    if (attribute != GX_VA_NBT) index = attribute - GX_VA_POS;
    GCWriteByte(GX_LOAD_CP_REG);
    GCWriteByte(index + 0xA0);
    GCWriteWord(reinterpret_cast<u32>(base) & 0x3FFFFFFF);
    GCWriteByte(GX_LOAD_CP_REG);
    GCWriteByte(index + 0xB0);
    GCWriteWord(stride);
}

void GSgfx_GCWriteVtxAttrFmt(GXVtxFmt formatIndex, const GXVtxAttrFmtList *format) {
    u32 positionCount = GX_POS_XYZ;
    u32 positionType = GX_F32;
    u32 positionFraction = 0;
    u32 normalCount = GX_NRM_XYZ;
    u32 normalType = GX_F32;
    u32 normalIndex3 = 0;
    u32 color0Count = GX_CLR_RGBA;
    u32 color0Type = GX_RGBA8;
    u32 color1Count = GX_CLR_RGBA;
    u32 color1Type = GX_RGBA8;
    u32 tex0Count = GX_TEX_ST;
    u32 tex0Type = GX_F32;
    u32 tex0Fraction = 0;
    u32 tex1Count = GX_TEX_ST;
    u32 tex1Type = GX_F32;
    u32 tex1Fraction = 0;
    u32 tex2Count = GX_TEX_ST;
    u32 tex2Type = GX_F32;
    u32 tex2Fraction = 0;
    u32 tex3Count = GX_TEX_ST;
    u32 tex3Type = GX_F32;
    u32 tex3Fraction = 0;
    u32 tex4Count = GX_TEX_ST;
    u32 tex4Type = GX_F32;
    u32 tex4Fraction = 0;
    u32 tex5Count = GX_TEX_ST;
    u32 tex5Type = GX_F32;
    u32 tex5Fraction = 0;
    u32 tex6Count = GX_TEX_ST;
    u32 tex6Type = GX_F32;
    u32 tex6Fraction = 0;
    u32 tex7Count = GX_TEX_ST;
    u32 tex7Type = GX_F32;
    u32 tex7Fraction = 0;

    for (; format->attr != GX_VA_NULL; ++format) {
        switch (format->attr) {
        case GX_VA_POS:
            positionCount = format->cnt;
            positionType = format->type;
            positionFraction = format->frac;
            break;
        case GX_VA_NRM:
        case GX_VA_NBT:
            normalType = format->type;
            if (format->cnt == GX_NRM_NBT3) {
                normalCount = GX_NRM_NBT;
                normalIndex3 = 1;
            } else {
                normalCount = format->cnt;
                normalIndex3 = 0;
            }
            break;
        case GX_VA_CLR0:
            color0Count = format->cnt;
            color0Type = format->type;
            break;
        case GX_VA_CLR1:
            color1Count = format->cnt;
            color1Type = format->type;
            break;
        case GX_VA_TEX0:
            tex0Count = format->cnt;
            tex0Type = format->type;
            tex0Fraction = format->frac;
            break;
        case GX_VA_TEX1:
            tex1Count = format->cnt;
            tex1Type = format->type;
            tex1Fraction = format->frac;
            break;
        case GX_VA_TEX2:
            tex2Count = format->cnt;
            tex2Type = format->type;
            tex2Fraction = format->frac;
            break;
        case GX_VA_TEX3:
            tex3Count = format->cnt;
            tex3Type = format->type;
            tex3Fraction = format->frac;
            break;
        case GX_VA_TEX4:
            tex4Count = format->cnt;
            tex4Type = format->type;
            tex4Fraction = format->frac;
            break;
        case GX_VA_TEX5:
            tex5Count = format->cnt;
            tex5Type = format->type;
            tex5Fraction = format->frac;
            break;
        case GX_VA_TEX6:
            tex6Count = format->cnt;
            tex6Type = format->type;
            tex6Fraction = format->frac;
            break;
        case GX_VA_TEX7:
            tex7Count = format->cnt;
            tex7Type = format->type;
            tex7Fraction = format->frac;
            break;
        }
    }

    GCFlushCP(formatIndex + CP_REG_VAT_GRP0_ID,
              CP_REG_VAT_GRP0(positionCount, positionType, positionFraction, normalCount, normalType,
                              color0Count, color0Type, color1Count, color1Type, tex0Count, tex0Type,
                              tex0Fraction, 1, normalIndex3));
    GCFlushCP(formatIndex + CP_REG_VAT_GRP1_ID,
              CP_REG_VAT_GRP1(tex1Count, tex1Type, tex1Fraction, tex2Count, tex2Type, tex2Fraction,
                              tex3Count, tex3Type, tex3Fraction, tex4Count, tex4Type, 1));
    GCFlushCP(formatIndex + CP_REG_VAT_GRP2_ID,
              CP_REG_VAT_GRP2(tex4Fraction, tex5Count, tex5Type, tex5Fraction, tex6Count, tex6Type,
                              tex6Fraction, tex7Count, tex7Type, tex7Fraction));
}

void GSgfx_GCWriteLoadTlut(GXTlutObj *object, GXTlut name) {
    _gcLastTlutObj = object;
    _gcLastTlutName = name;
}

void GSgfx_GCWriteLoadTexObj(const GXTexObj* object, s32 map) {
    gsgfxState->textureMode0[map].fields.payload = object->dummy[0];
    gsgfxState->textureMode1[map].fields.payload = object->dummy[1];
    gsgfxState->textureImage0[map].fields.payload = object->dummy[2];
    gsgfxState->textureImage1[map].imageCache.type = 0;
    gsgfxState->textureImage1[map].imageCache.base = GSgfx_GCTmemRegions[map].even >> 5;
    gsgfxState->textureImage1[map].imageCache.width = 3;
    gsgfxState->textureImage1[map].imageCache.height = 3;
    gsgfxState->textureImage2[map].imageCache.base = GSgfx_GCTmemRegions[map].odd >> 5;
    gsgfxState->textureImage2[map].imageCache.width = 3;
    gsgfxState->textureImage2[map].imageCache.height = 3;
    gsgfxState->textureImage3[map].fields.payload = object->dummy[3];
    switch (gsgfxState->textureImage0[map].image.format) {
    case 8: case 9: case 10: {
        u16 region = (GSgfx_GCTlutRegions[_gcLastTlutName] - 0x80000) >> 9;
        gsgfxState->textureTlut[map].fields.payload = _gcLastTlutObj->dummy[0];
        gsgfxState->textureTlut[map].texturePalette.region = region;
        gsgfxState->tlutUploads[map].source = _gcLastTlutObj->dummy[1] & 0xffffff;
        gsgfxState->tlutUploads[map].count = (s32)*reinterpret_cast<u16 *>(reinterpret_cast<u8 *>(_gcLastTlutObj) + 8) >> 4;
        gsgfxState->tlutUploads[map].region = region;
        gsgfxState->dirtyGroups[4] |= 1 << map;
        break;
    }
    default: break;
    }
    switch (GC_BYTE(0x31) & 7) {
    case 4:
        if (gsgfxState->indirectReference.indirectOrder.texture3 == map)
            gsgfxState->dirtyGroups[2] |= 1 << gsgfxState->indirectReference.indirectOrder.coordinate3;
    case 3:
        if (gsgfxState->indirectReference.indirectOrder.texture2 == map)
            gsgfxState->dirtyGroups[2] |= 1 << gsgfxState->indirectReference.indirectOrder.coordinate2;
    case 2:
        if (gsgfxState->indirectReference.indirectOrder.texture1 == map)
            gsgfxState->dirtyGroups[2] |= 1 << gsgfxState->indirectReference.indirectOrder.coordinate1;
    case 1:
        if (gsgfxState->indirectReference.indirectOrder.texture0 == map)
            gsgfxState->dirtyGroups[2] |= 1 << gsgfxState->indirectReference.indirectOrder.coordinate0;
        break;
    }
    for (u32 i = 0; (s32)i <= ((s32)((GC_BYTE(0x32) >> 2) & 15) >> 1); ++i) {
        if (gsgfxState->tevOrder[i].order.texture0 == map)
            gsgfxState->dirtyGroups[2] |= 1 << gsgfxState->tevOrder[i].order.coordinate0;
        if (gsgfxState->tevOrder[i].order.texture1 == map)
            gsgfxState->dirtyGroups[2] |= 1 << gsgfxState->tevOrder[i].order.coordinate1;
    }
    gsgfxState->dirtyGroups[3] |= 1 << map;
}

void GSgfx_GCWriteTexCoordGen(u32 coordinate, s32 type, u32 source, s32 matrix, u8 normalize, s32 postMatrix) {
    u32 inputForm = 0;
    u32 generationMode;
    u32 projection = 0;
    u32 sourceRow = 5;
    u32 embossSource = 5;
    u32 embossLight = 0;
    switch (source) {
    case 0: sourceRow = 0; inputForm = 1; break;
    case 1: sourceRow = 1; inputForm = 1; break;
    case 2: sourceRow = 3; inputForm = 1; break;
    case 3: sourceRow = 4; inputForm = 1; break;
    case 19: sourceRow = 2; break;
    case 20: sourceRow = 2; break;
    case 4: sourceRow = 5; break;
    case 5: sourceRow = 6; break;
    case 6: sourceRow = 7; break;
    case 7: sourceRow = 8; break;
    case 8: sourceRow = 9; break;
    case 9: sourceRow = 10; break;
    case 10: sourceRow = 11; break;
    case 11: sourceRow = 12; break;
    case 12: embossSource = 0; break;
    case 13: embossSource = 1; break;
    case 14: embossSource = 2; break;
    case 15: embossSource = 3; break;
    case 16: embossSource = 4; break;
    case 17: embossSource = 5; break;
    case 18: embossSource = 6; break;
    }
    switch (type) {
    case 1: generationMode = 0; break;
    case 0: generationMode = 0; projection = 1; break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        embossLight = type - 2; generationMode = 1; break;
    case 10:
        if (static_cast<s32>(source) == 19) generationMode = 2;
        else generationMode = 3;
        break;
    }
    switch (coordinate) {
    case 0:
        reinterpret_cast<GCTextureMatrixIndex0 *>(reinterpret_cast<u8 *>(gsgfxState) + 0x1f0)->texture0 = matrix;
        gsgfxState->dirty |= 0x40;
        break;
    case 1:
        reinterpret_cast<GCTextureMatrixIndex0 *>(reinterpret_cast<u8 *>(gsgfxState) + 0x1f0)->texture1 = matrix;
        gsgfxState->dirty |= 0x40;
        break;
    case 2:
        reinterpret_cast<GCTextureMatrixIndex0 *>(reinterpret_cast<u8 *>(gsgfxState) + 0x1f0)->texture2 = matrix;
        gsgfxState->dirty |= 0x40;
        break;
    case 3:
        reinterpret_cast<GCTextureMatrixIndex0 *>(reinterpret_cast<u8 *>(gsgfxState) + 0x1f0)->texture3 = matrix;
        gsgfxState->dirty |= 0x40;
        break;
    case 4:
        reinterpret_cast<GCTextureMatrixIndex1 *>(reinterpret_cast<u8 *>(gsgfxState) + 0x1f4)->texture4 = matrix;
        gsgfxState->dirty |= 0x80;
        break;
    case 5:
        reinterpret_cast<GCTextureMatrixIndex1 *>(reinterpret_cast<u8 *>(gsgfxState) + 0x1f4)->texture5 = matrix;
        gsgfxState->dirty |= 0x80;
        break;
    case 6:
        reinterpret_cast<GCTextureMatrixIndex1 *>(reinterpret_cast<u8 *>(gsgfxState) + 0x1f4)->texture6 = matrix;
        gsgfxState->dirty |= 0x80;
        break;
    case 7:
        reinterpret_cast<GCTextureMatrixIndex1 *>(reinterpret_cast<u8 *>(gsgfxState) + 0x1f4)->texture7 = matrix;
        gsgfxState->dirty |= 0x80;
        break;
    }
    GCWriteByte(GX_LOAD_XF_REG);
    GCWriteHalf(0);
    GCWriteHalf(coordinate + 0x1040);
    GCWriteWord((embossLight << 15) | ((embossSource << 12) | ((sourceRow << 7) | ((generationMode << 4) | ((projection * 2) | (inputForm * 4))))));
    GCWriteByte(GX_LOAD_XF_REG);
    GCWriteHalf(0);
    GCWriteHalf(coordinate + 0x1050);
    GCWriteWord((postMatrix - 0x40) | ((normalize << 8) & 0xFF00));
    gsgfxState->textureGenerators[coordinate].type = type;
    gsgfxState->textureGenerators[coordinate].source = source;
    gsgfxState->textureGenerators[coordinate].matrix = matrix;
    gsgfxState->textureGenerators[coordinate].normalize = normalize;
    gsgfxState->textureGenerators[coordinate].postMatrix = postMatrix;
}

void GSgfx_GCWriteIndTexMtx(GXIndTexMtxID index, const f32 offset[2][3], s8 scaleExp) {
    GCSetIndTexMtx(index, offset, scaleExp);
}

void GSgfx_GCWriteTevIndTile(u32 stage, u8 indId, u16 sizeS, u16 sizeT, u16 spaceS, u16 spaceT, u32 fmt, s32 mtx,
                             u32 bias, u32 alpha) {
    u32 ws, wt, id;
    f32 m[6];
    switch (sizeS) {
    case 0x100: ws = 1; break;
    case 0x80: ws = 2; break;
    case 0x40: ws = 3; break;
    case 0x20: ws = 4; break;
    case 0x10: ws = 5; break;
    default: return;
    }
    switch (sizeT) {
    case 0x100: wt = 1; break;
    case 0x80: wt = 2; break;
    case 0x40: wt = 3; break;
    case 0x20: wt = 4; break;
    case 0x10: wt = 5; break;
    default: return;
    }
    m[0] = spaceS / 1024.0f;
    m[4] = spaceT / 1024.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[5] = 0.0f;
    switch (mtx) {
    case 1: id = 0; break;
    case 2: id = 3; break;
    case 3: id = 6; break;
    }
    GCTileWriteIndTexMtx(id, m, 10);
    GCTileSetTevIndirect(stage, (u16)indId, fmt, bias, mtx, ws, wt, 0, 1, alpha);
}

void GSgfx_GCWriteTevIndBumpST(s32 stage, s32 indirectStage, s32 matrix) {
    s32 sMatrix;
    u8 tMatrix;
    switch (matrix) {
    case 1: sMatrix = 5; tMatrix = 9; break;
    case 2: sMatrix = 6; tMatrix = 10; break;
    case 3: sMatrix = 7; tMatrix = 11; break;
    default: return;
    }
    GCSetTevIndirect(stage, indirectStage, GX_ITF_8, GX_ITB_ST, (GXIndTexMtxID)sMatrix, GX_ITW_0, GX_ITW_0, 0, 0, GX_ITBA_OFF);
    GCSetTevIndirect(stage + 1, indirectStage, GX_ITF_8, GX_ITB_ST, (GXIndTexMtxID)tMatrix, GX_ITW_0, GX_ITW_0, 1, 0, GX_ITBA_OFF);
    GCSetTevIndirect(stage + 2, indirectStage, GX_ITF_8, GX_ITB_NONE, GX_ITM_OFF, GX_ITW_OFF, GX_ITW_OFF, 1, 0, GX_ITBA_OFF);
}

void GSgfx_GCWriteFog(u32 type, f32 start, f32 end, f32 nearPlane, f32 farPlane) {
    f32 c;
    f32 a;
    s32 exponent;
    s32 function = type & 7;
    u32 projection = (type >> 3) & 1;
    if (function != 0) {
        u32 magnitude;
        if (projection != 0) {
            if (farPlane == nearPlane || end == start) {
                a = 0.0f;
                c = 0.0f;
            } else {
                f32 reciprocal = 1.0f / (end - start);
                a = reciprocal * (farPlane - nearPlane);
                c = reciprocal * (start - nearPlane);
            }
            exponent = 0;
            magnitude = 0;
        } else {
            f32 numerator;
            f32 mantissa;
            if (farPlane == nearPlane || end == start) {
                numerator = 0.0f;
                mantissa = 0.5f;
                c = 0.0f;
            } else {
                f32 depthRange = farPlane - nearPlane;
                f32 fogRange = end - start;
                mantissa = farPlane / depthRange;
                numerator = (farPlane * nearPlane) / (depthRange * fogRange);
                c = start / fogRange;
            }
            exponent = 1;
            while (mantissa > 1.0f) {
                mantissa *= 0.5f;
                ++exponent;
            }
            while (mantissa > 0.0f && mantissa < 0.5f) {
                mantissa *= 2.0f;
                --exponent;
            }
            a = numerator / static_cast<f32>(1 << exponent);
            magnitude = static_cast<u32>(8.388638e6f * mantissa);
        }
        u32 aBits = *reinterpret_cast<u32 *>(&a);
        u32 cBits = *reinterpret_cast<u32 *>(&c);
        gsgfxState->fogA.parameter = aBits >> 12;
        gsgfxState->fogB.parameter = magnitude;
        gsgfxState->fogExponent.parameter = exponent;
        gsgfxState->fogC.parameter = cBits >> 12;
        gsgfxState->fogC.projection = projection;
        GC_WORD(0) |= 0x8000;
    }
    gsgfxState->fogC.function = function;
    GC_WORD(0) |= 0x10000;
    GC_WORD(0xBF4) = type;
    GC_FLOAT(0xBF8) = start;
    GC_FLOAT(0xBFC) = end;
    GC_FLOAT(0xC00) = nearPlane;
    GC_FLOAT(0xC04) = farPlane;
}

void GSgfx_GCWriteCopyFilter(u8 antialias, u8 samples[12][2], u8 verticalFilter, u8 filter[7]) {
    GCAASampleRegister sample;
    GCCopyFilterRegister coefficients;
    int offset, i;
    u8* positions = reinterpret_cast<u8*>(samples);
    if (!antialias) positions = reinterpret_cast<u8*>(_gcDefaultAASample);
    if (!verticalFilter) filter = _gcDefaultVFilt;
    for (i = 0; i < 4; i++) {
        offset = i * 3;
        offset *= 2;
        sample.fields.address = i + 1;
        sample.fields.sample0 = positions[offset];
        sample.fields.sample1 = positions[offset + 1];
        sample.fields.sample2 = positions[offset + 2];
        sample.fields.sample3 = positions[offset + 2];
        sample.fields.sample4 = positions[offset + 4];
        sample.fields.sample5 = positions[offset + 4];
        GCFlushBP(sample.value);
    }
    coefficients.fields.coefficient0 = filter[0];
    coefficients.fields.address = 0x53;
    coefficients.fields.coefficient1 = filter[1];
    coefficients.fields.coefficient2 = filter[2];
    coefficients.fields.coefficient3 = filter[3];
    GCFlushBP(coefficients.value);
    coefficients.fields.coefficient0 = filter[4];
    coefficients.fields.address = 0x54;
    coefficients.fields.coefficient1 = filter[5];
    coefficients.fields.coefficient2 = filter[6];
    coefficients.fields.coefficient3 = 0;
    GCFlushBP(coefficients.value);
}

void GSgfx_GCWriteCopyTex(GCCopyTextureInfo* info, u32 destination) {
    u32 savedFormat;
    u8 savedCompare = 0xfe;
    s32 savedBlend = 0xfefefefe;
    if (info->format & 0x10) {
        savedFormat = gsgfxState->bp30[4].pixel.pixelFormat;
        gsgfxState->bp30[4].pixel.pixelFormat = 3;
        gsgfxState->dirty |= 0x10;
    }
    if (info->clear == 1) {
        u8 compare = gcCopyCompare();
        if (compare != 0) {
            savedCompare = compare;
            gsgfxState->bp30[4].copyPixel.compare = 0;
            gsgfxState->dirty |= 0x10;
        }
        s32 blend = gcCopyBlend();
        if (blend != 0) {
            savedBlend = blend;
            gsgfxState->bp30[2].copyBlend.blend = 0;
            gsgfxState->dirty |= 4;
        }
        if (gsgfxState->dirty & 0x10) GCFlushBP(gsgfxState->bp30[4].value);
        if (gsgfxState->dirty & 4) GCFlushBP(gsgfxState->bp30[2].value);
        gsgfxState->dirty &= ~0x14;
    }
    GCBPRegister source, size, stride, address, control;
    stride.value = 0;
    source.value = 0;
    size.value = 0;
    source.fields.address = 0x49;
    address.value = 0;
    control.value = 0;
    size.fields.address = 0x4a;
    u32 format = gcCopyTexFormat(info);
    source.copyRectangle.x = info->x;
    stride.fields.address = 0x4d;
    address.fields.address = 0x4b;
    control.fields.address = 0x52;
    source.copyRectangle.y = info->y;
    size.copyRectangle.x = info->width - 1;
    size.copyRectangle.y = info->height - 1;
    s32 blockWidth;
    switch (format) {
    case 0: case 1: case 2: case 0xe: case 0x11: case 0x20: case 0x22:
    case 0x27: case 0x28: case 0x29: case 0x2a: case 0x30: case 0x39: case 0x3a:
        blockWidth = 8; break;
    case 3: case 4: case 5: case 0x13: case 0x23: case 0x2b: case 0x2c: case 0x3c:
        blockWidth = 4; break;
    case 6: case 0x16: case 0x26:
        blockWidth = 2; break;
    default: blockWidth = 0; break;
    }
    GCBPRegister* sp = &stride;
    switch (blockWidth) {
    case 2: sp->copyStride.stride = info->stride >> 1; break;
    case 4: sp->copyStride.stride = info->stride >> 2; break;
    case 8: sp->copyStride.stride = info->stride >> 3; break;
    }
    address.tlutSource.source = (destination & 0x3FFFFFFF) >> 5;
    control.copyControl.clamp = info->clamp;
    control.copyControl.conversion = 1;
    format = gcCopyTexFormat(info);
    control.copyControl.depth = (format >> 3) & 1;
    control.copyControl.format = format;
    control.copyControl.mipmap = info->mipmap;
    control.copyControl.clear = info->clear;
    switch (format) {
    case 0: case 1: case 2: case 3:
        control.copyControl.intensity = 1; break;
    default:
        control.copyControl.intensity = 0; break;
    }
    GCFlushBP(source.value);
    GCFlushBP(size.value);
    GCFlushBP(stride.value);
    GCFlushBP(address.value);
    GCFlushBP(control.value);
    if (info->format & 0x10) {
        gsgfxState->bp30[4].pixel.pixelFormat = savedFormat;
        gsgfxState->dirty |= 0x10;
    }
    if (info->clear == 1) {
        if (savedCompare != 0xfe) {
            gsgfxState->bp30[4].copyPixel.compare = savedCompare;
            gsgfxState->dirty |= 0x10;
        }
        if (savedBlend != (s32)0xfefefefe) {
            gsgfxState->bp30[2].copyBlend.blend = 1;
            gsgfxState->dirty |= 4;
        }
        if (gsgfxState->dirty & 0x10) GCFlushBP(gsgfxState->bp30[4].value);
        if (gsgfxState->dirty & 4) GCFlushBP(gsgfxState->bp30[2].value);
        gsgfxState->dirty &= ~0x14;
    }
}

void GSgfx_GCWriteCopyDisp(GCCopyDisplayInfo* info, void* destination, u32 colorUpdate, u32 alphaUpdate, u32 depthUpdate) {
    GCBPRegister clearColor, clearDepth, blend, depth, pixel, scale, source, size, stride, address, control;
    if (info->clear == 1) {
        blend.value = 0;
        blend.fields.address = 0x41;
        depth.value = 0;
        depth.fields.address = 0x40;
        pixel.value = 0;
        pixel.fields.address = 0x43;
        pixel.copyPixel.pixelFormat = _gcGlobalRegState.pixelFormat;
        pixel.copyPixel.depthFormat = _gcGlobalRegState.depthFormat;
        blend.copyBlend.blend = 0;
        pixel.copyPixel.compare = 0;
        blend.copyBlend.color = (u8)colorUpdate;
        blend.copyBlend.alpha = (u8)alphaUpdate;
        if ((u8)depthUpdate == 1) {
            depth.copyDepth.test = 1;
            depth.copyDepth.function = 7;
            depth.copyDepth.update = 1;
        } else {
            depth.copyDepth.test = 0;
            depth.copyDepth.update = 0;
        }
        GCFlushRegister(&blend);
        GCFlushRegister(&depth);
        GCFlushRegister(&pixel);
    }
    clearColor.value = 0;
    clearColor.fields.address = 0x4f;
    clearColor.bytes.payload[1] = info->color.rgba.a;
    clearColor.bytes.payload[2] = info->color.rgba.r;
    GCFlushRegister(&clearColor);
    clearColor.fields.address = 0x50;
    clearDepth.fields.address = 0x51;
    clearColor.bytes.payload[1] = info->color.rgba.g;
    clearColor.bytes.payload[2] = info->color.rgba.b;
    GCFlushRegister(&clearColor);
    scale.value = 0;
    source.value = 0;
    clearDepth.fields.payload = info->depth;
    GCFlushRegister(&clearDepth);
    size.value = 0;
    stride.value = 0;
    address.value = 0;
    control.value = 0;
    scale.fields.address = 0x4e;
    source.fields.address = 0x49;
    size.fields.address = 0x4a;
    stride.fields.address = 0x4d;
    address.fields.address = 0x4b;
    control.fields.address = 0x52;
    scale.copyScale.scale = (u32)(256.0f / info->scale);
    source.copyRectangle.x = info->x;
    source.copyRectangle.y = info->y;
    size.copyRectangle.x = (u16)(info->width - 1);
    size.copyRectangle.y = info->height - 1;
    stride.copyStride.stride = (s32)info->stride >> 4;
    address.tlutSource.source = reinterpret_cast<u32>(destination) >> 5;
    control.copyControl.display = 1;
    control.copyControl.clamp = info->clamp;
    control.copyControl.gamma = (u16)info->gamma;
    control.copyControl.frameToField = (u8)info->frameToField;
    control.copyControl.clear = info->clear;
    GCFlushRegister(&scale);
    GCFlushRegister(&source);
    GCFlushRegister(&size);
    GCFlushRegister(&stride);
    GCFlushRegister(&address);
    GCFlushRegister(&control);
}

u8* GSgfx_GCWriteCopyFilterDirect(u8* destination, u8 antialias, u8 samples[12][2], u8 verticalFilter, u8 filter[7]) {
    GCAASampleRegister sample;
    GCCopyFilterRegister coefficients;
    GCDisplayListBP command;
    s32 offset, i;
    GCDisplayListBP* next;

    u8* positions = reinterpret_cast<u8*>(samples);
    if (!antialias) positions = reinterpret_cast<u8*>(_gcDefaultAASample);
    if (!verticalFilter) filter = _gcDefaultVFilt;

    for (i = 0; i < 4; ++i) {
        offset = i * 3;
        offset *= 2;
        sample.fields.address = i + 1;
        sample.fields.sample0 = positions[offset];
        sample.fields.sample1 = positions[offset + 1];
        // The last two pairs use the same nibble for both coordinates.
        sample.fields.sample2 = positions[offset + 2];
        sample.fields.sample3 = positions[offset + 2];
        sample.fields.sample4 = positions[offset + 4];
        sample.fields.sample5 = positions[offset + 4];
        command.opcode = GX_LOAD_BP_REG;
        command.value = sample.value;
        GCDisplayListBP* record = reinterpret_cast<GCDisplayListBP*>(destination);
        *record = command;
        next = record + 1;
        destination = reinterpret_cast<u8*>(next);
    }

    // Reserve both vertical filter commands before packing their coefficients.
    destination = reinterpret_cast<u8*>(reinterpret_cast<GCDisplayListBP*>(destination) + 2);
    coefficients.fields.address = 0x53;
    coefficients.fields.coefficient0 = filter[0];
    coefficients.fields.coefficient1 = filter[1];
    coefficients.fields.coefficient2 = filter[2];
    coefficients.fields.coefficient3 = filter[3];
    command.value = coefficients.value;
    next[0] = command;

    coefficients.fields.address = 0x54;
    coefficients.fields.coefficient0 = filter[4];
    coefficients.fields.coefficient1 = filter[5];
    coefficients.fields.coefficient2 = filter[6];
    coefficients.fields.coefficient3 = 0;
    command.value = coefficients.value;
    next[1] = command;
    return destination;
}

#pragma push
#pragma opt_propagation off
u8* GSgfx_GCWriteCopyDispDirect(u8* output, GCCopyDisplayInfo* info, void* destination, u32 colorUpdate, u32 alphaUpdate, u32 depthUpdate) {
    GCBPRegister clearColor, clearDepth, blend, depth, pixel, scale, source, size, stride, address, control;
    if (info->clear == 1) {
        blend.value = 0;
        blend.fields.address = 0x41;
        depth.value = 0;
        depth.fields.address = 0x40;
        pixel.value = 0;
        pixel.fields.address = 0x43;
        pixel.copyPixel.pixelFormat = _gcGlobalRegState.pixelFormat;
        pixel.copyPixel.depthFormat = _gcGlobalRegState.depthFormat;
        blend.copyBlend.blend = 0;
        pixel.copyPixel.compare = 0;
        blend.copyBlend.color = (u8)colorUpdate;
        blend.copyBlend.alpha = (u8)alphaUpdate;
        if ((u8)depthUpdate == 1) {
            depth.copyDepth.test = 1;
            depth.copyDepth.function = 7;
            depth.copyDepth.update = 1;
        } else {
            depth.copyDepth.test = 0;
            depth.copyDepth.update = 0;
        }
        output = GCAppendBP(output, &blend);
        output = GCAppendBP(output, &depth);
        output = GCAppendBP(output, &pixel);
    }
    clearColor.value = 0;
    clearColor.fields.address = 0x4f;
    clearColor.bytes.payload[1] = info->color.rgba.a;
    clearColor.bytes.payload[2] = info->color.rgba.r;
    GCAppendBP(output, &clearColor);
    clearColor.fields.address = 0x50;
    clearDepth.fields.address = 0x51;
    clearColor.bytes.payload[1] = info->color.rgba.g;
    clearColor.bytes.payload[2] = info->color.rgba.b;
    GCAppendBP(output + 5, &clearColor);
    scale.value = 0;
    source.value = 0;
    clearDepth.fields.payload = info->depth;
    GCAppendBP(output + 10, &clearDepth);
    size.value = 0;
    stride.value = 0;
    address.value = 0;
    control.value = 0;
    scale.fields.address = 0x4e;
    source.fields.address = 0x49;
    size.fields.address = 0x4a;
    stride.fields.address = 0x4d;
    address.fields.address = 0x4b;
    control.fields.address = 0x52;
    scale.copyScale.scale = (u32)(256.0f / info->scale);
    source.copyRectangle.x = info->x;
    source.copyRectangle.y = info->y;
    size.copyRectangle.x = (u16)(info->width - 1);
    size.copyRectangle.y = info->height - 1;
    stride.copyStride.stride = (s32)info->stride >> 4;
    address.tlutSource.source = reinterpret_cast<u32>(destination) >> 5;
    control.copyControl.display = 1;
    control.copyControl.clamp = info->clamp;
    control.copyControl.gamma = (u16)info->gamma;
    control.copyControl.frameToField = (u8)info->frameToField;
    control.copyControl.clear = info->clear;
    if (scale.copyScale.scale == 256) control.copyControl.scale = 0;
    else control.copyControl.scale = 1;
    output = GCAppendBP(output + 15, &scale);
    output = GCAppendBP(output, &source);
    output = GCAppendBP(output, &size);
    output = GCAppendBP(output, &stride);
    output = GCAppendBP(output, &address);
    output = GCAppendBP(output, &control);
    return output;
}
#pragma pop

}
