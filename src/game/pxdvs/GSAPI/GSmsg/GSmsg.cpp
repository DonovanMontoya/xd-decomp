#pragma dollar_identifiers on
extern "C" {
#include <libc/string.h>
#include <libc/stdarg.h>
#include <game/pxdvs/GSAPI/GSgfxM/vf.hpp>
}
#include <dolphin/gx/GXEnum.h>
#include <game/pxdvs/GSAPI/GSmsg/GSchar.hpp>
#include <game/pxdvs/GSAPI/GSmsg/message_layout.hpp>
#include <game/pxdvs/GSAPI/GStexture/GStexture.hpp>
#include <game/pxdvs/GSAPI/GSmemman/poolAlloc.hpp>

static MsgSystem _MsgSysWork;
static MsgSystem* _pMw = &_MsgSysWork;
extern "C" u8 pauseIsPause();
extern "C" s32 pokecoloGetLanguage();
extern "C" void GSlogWrite(const char*, ...);
extern "C" s32 pokecoloGetCountryCode();

#include "sjis_tables.inc"
#include "gba_tables.inc"

extern "C" {
void GSmsgSetFontInfo(MsgTask*);
u32 GSmsgGetRect(u32);
}

// Keep control dispatch inline so each caller retains only its own lookup.
#pragma inline_max_size(2000)

// Deferred inlining emits these functions in reverse definition order.
s32 SJIStoGSchar(u16* destination, char* source) {
    u8* input = (u8*)source;
    s32 bytes = 0;
    if (!input) return 0;
    if (!destination) {
        while (*input) {
            if ((*input >= 0x81 && *input <= 0x9f) || (*input >= 0xe0 && *input <= 0xfc)) { input += 2; bytes += 2; }
            else { ++input; ++bytes; }
        }
    } else {
        u16 code;
        while ((code = *input) != 0) {
            s32 width;
            if ((code >= 0x81 && code <= 0x9f) || (code >= 0xe0 && code <= 0xfc)) {
                if (code >= 0x81 && code <= 0x9f) code = ((u16 (*)[184])sjis_81xx)[code - 0x81][input[1] - 0x40];
                else code = ((u16 (*)[184])sjis_e0xx)[code - 0xe0][input[1] - 0x40];
                width = 2;
            } else {
                if (code >= 0xa1 && code <= 0xdf) code = (u16)(code + 0xfec0);
                width = 1;
            }
            *destination = code;
            ++destination;
            input += width;
            bytes += width;
        }
        *destination = 0;
    }
    return bytes;
}

extern "C" s32 fn_8010B208(const MsgBundle* bundle) {
    if (!bundle) return 1;
    if (bundle->country[0] == 'J' && bundle->country[1] == 'P') return 2;
    if (bundle->country[0] == 'U' && bundle->country[1] == 'S') return 2;
    if (bundle->country[0] == 'U' && bundle->country[1] == 'K') return 2;
    if (bundle->country[0] == 'G' && bundle->country[1] == 'E') return 3;
    if (bundle->country[0] == 'F' && bundle->country[1] == 'R') return 4;
    if (bundle->country[0] == 'I' && bundle->country[1] == 'T') return 5;
    if (bundle->country[0] == 'S' && bundle->country[1] == 'P') return 6;
    return 1;
}

static inline bool _msgLanguageMatches(MsgBundle* bank) {
    s32 language = pokecoloGetLanguage();
    s32 country = fn_8010B208(bank);
    return country == language;
}

static inline u16* _msgFindText(u32 key, MsgBundle** outBank, bool groupFirst = false, bool narrowGroup = false)
{
    if (!key) return 0;
    MsgBundle* bank;
    MsgDirectoryEntry* entries;
    u32 lo;
    u32 hi;
    u32 mid;
    u32 k;
    // Drawing and string expansion need the group declared before the entry ID.
    u32 earlyGroup;
    u32 sub;
    u16* result;
    u32 lateGroup;
    bank = _pMw->bundles;
    // String expansion narrows the nested group so MWCC keeps it in a temporary.
    (groupFirst ? earlyGroup : lateGroup) = narrowGroup ? (u16)(key >> 20) : key >> 20;
    sub = key & 0xFFFFF;
    for (; bank != 0; bank = bank->next) {
        if (key < 60000 && !_msgLanguageMatches(bank)) continue;
        if (bank->group == (groupFirst ? earlyGroup : lateGroup)) {
            entries = bank->entries;
            lo = 0;
            hi = bank->count;
            while (lo < hi) {
                mid = (lo + hi) >> 1;
                k = entries[mid].identifier;
                if (k == sub) {
                    if (outBank) {
                        *outBank = bank;
                    }
                    u32 offset = entries[mid].textOffset;
                    // MWCC needs a direct return for text-only lookups and a shared exit for bank lookups.
                    if (!outBank) return (u16*)((u8*)bank + offset);
                    result = (u16*)((u8*)bank + offset);
                    goto done;
                }
                if (k < sub) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
        }
    }
    result = 0;
done:
    return result;
}

// Measurement only needs the nested text, not the bundle containing it.
static inline u16* _msgSearchBundles(u32 key, u32 group, u32 sub, MsgBundle* bank) {
    MsgDirectoryEntry* entries;
    u32 lo;
    u32 hi;
    u32 mid;
    u32 k;
    for (; bank != 0; bank = bank->next) {
        if (key < 60000 && !_msgLanguageMatches(bank)) continue;
        if (bank->group == group) {
            entries = bank->entries;
            lo = 0;
            hi = bank->count;
            while (lo < hi) {
                mid = (lo + hi) >> 1;
                k = entries[mid].identifier;
                if (k == sub) {
                    return (u16*)((u8*)bank + entries[mid].textOffset);
                }
                if (k < sub) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
        }
    }
    return 0;
}

// MWCC keeps the group in the control handler for byte counts and in the lookup for rectangles.
static inline u16* _msgFindSizeText(u32 key, u32& group)
{
    if (!key) return 0;
    MsgBundle* bank = _pMw->bundles;
    group = key >> 20;
    u32 sub = key & 0xFFFFF;
    return _msgSearchBundles(key, group, sub, bank);
}

static inline u16* _msgFindRectText(u32 key)
{
    if (!key) return 0;
    MsgBundle* bank = _pMw->bundles;
    u32 group = key >> 20;
    u32 sub = key & 0xFFFFF;
    return _msgSearchBundles(key, group, sub, bank);
}

static inline u16 _msgGetNextCode(MsgTask* task) {
    u32 code;
    for (;;) {
        const u16* cursor = task->textCursor;
        code = *cursor;
        if (code == 0) {
            if ((s8)task->textDepth == 0) return code;
            task->textCursor = task->returnText[(s8)(--task->textDepth)];
        } else {
            task->textCursor = cursor + 1;
            break;
        }
    }
    return code;
}
static inline u32 _msgNextByte(MsgTask* task) {
    const u8* cursor = (const u8*)task->textCursor;
    task->textCursor = (const u16*)(cursor + 1);
    return *cursor;
}

enum MsgLookupMode { MsgLookupNormal, MsgLookupRect, MsgLookupSize, MsgLookupDraw, MsgLookupString };

static inline u8 _msgCallCtrlFunc(MsgTask* task, u32 code, MsgLookupMode lookup = MsgLookupNormal)
{
    MsgControl* controls = _pMw->controls;
    if (!controls) return 0;

    u32 enabled;
    if (task->measuring == 0) enabled = (controls[code].flags >> 4) & 1;
    else enabled = (controls[code].flags >> 3) & 1;
    if (!enabled) return 0;

    if (controls[code].callback) {
        u32 result = controls[code].callback(task);
        u32 group;
        u32 kind = (controls[code].flags >> 6) & 3;
        if (kind && result) {
            const u16* text;
            switch (kind) {
            case 1:
                text = (const u16*)result;
                break;
            case 2:
                if (lookup == MsgLookupSize)
                    text = _msgFindSizeText(result, group);
                else if (lookup == MsgLookupRect)
                    text = _msgFindRectText(result);
                else
                    text = _msgFindText(result, 0, lookup == MsgLookupDraw, lookup == MsgLookupString);
                break;
            }
            if ((s8)task->textDepth >= 3) {
                GSlogWrite("[%s] Error!! メッセージのネストが深すぎます\n", __FUNCTION__);
            } else {
                task->returnText[(s8)task->textDepth++] = task->textCursor;
                task->textCursor = text;
            }
        }
    }
    return (controls[code].flags >> 5) & 1;
}
static inline void _msgInitTask(MsgTask* task, const u16* text) {
    memset(task, 0, sizeof(MsgTask));
    task->state = 1;
    task->scaleX = 1.0f;
    task->scaleY = 1.0f;
    task->color = 0xf0f0f0ff;
    task->textStart = text;
    task->textBase = text;
    task->textCursor = text;
}

u32 _msgGetSize(const u16* text) {
    if (!text) { GSlogWrite("_msgGetSize() failed.\n"); return 0; }
    static MsgTask Task;
    MsgTask* task = &Task;
    _msgInitTask(task, text);
    task->measuring = 1;
    GSmsgSetFontInfo(task);
    u16 code;
    for (;;) {
        code = _msgGetNextCode(task);
        if (!code) break;
        if (code == 0xffff) {
            u32 command = _msgNextByte(task);
            _msgCallCtrlFunc(task, command, MsgLookupSize);
        }
    }
    return (const u8*)task->textCursor - (const u8*)text + 2;
}

u32 _msgGetLength(const u16* text) { return (_msgGetSize(text) + 1) / 2 - 1; }

tagFONT_INFO* _msgGetCodeInfo(MSG_TASK_WORK* t, u16 code, tagFONT_INFO** out)
{
    MsgSystem* mw;
    s32 n;
    MsgFontSlot* slot;
    s32 i;
    MsgFontGroup* info;
    tagFONT_INFO* entries;
    tagFONT_INFO* e;
    u32 lo;
    u32 hi;
    u32 mid;

    mw = _pMw;
    n = mw->fontCount;
    for (i = 0; i < n; i++) {
        slot = &mw->fonts[i];
        if (slot->identifier == t->fontID) break;
    }
    if (i == n) return 0;

    info = (MsgFontGroup*)slot->data;
    while (info != 0) {
        hi = info->count;
        entries = info->entries;
        lo = 0;
        while (lo < hi) {
            mid = (lo + hi) / 2;
            e = &entries[mid];
            if (e->code == (u32)code) {
                if (out != 0) *out = (tagFONT_INFO*)info;
                return e;
            }
            if (e->code < code) lo = mid + 1;
            else hi = mid;
        }
        if (lo < hi) break;
        info = info->next;
    }
    return 0;
}

union MsgColor { u32 word; u8 channel[4]; };

struct MsgTevOrder {
    GXTexMapID texture;
    GXTexCoordID coordinate;
    GXChannelID color;
};

struct MsgTevOperation {
    GXTevOp operation;
    GXTevBias bias;
    GXTevScale scale;
    u8 clamp;
    GXTevRegID output;
};

struct MsgLayerChanges {
    u32 dirty;
    u8 reserved04[0x24 - 0x04];
    u32 stageCountDirty, mappingDirty, colorArgDirty, alphaArgDirty, colorOpDirty, alphaOpDirty;
    u8 reserved3c[0x50 - 0x3c];
    u32 materialDirty, konstColorDirty;
    u8 reserved58[0x94 - 0x58];
    u32 textureDirty;
    GStexture* textures[8];
};

struct GSgfxLayer {
    u8 reserved0000[0x28];
    s32 id;
    u8 reserved002c[0xeac - 0x2c];
    u8 stageCount;
    MsgTevOrder mapping[16];
    GXTevColorArg colorArgs[16][4];
    GXTevAlphaArg alphaArgs[16][4];
    MsgTevOperation colorOps[16];
    MsgTevOperation alphaOps[16];
    u8 reserved13f0[0x14f4 - 0x13f0];
    u32 materialColor;
    u8 reserved14f8[0x1504 - 0x14f8];
    GXTevKColorSel konstColors[16];
    u8 reserved1544[0x16a8 - 0x1544];
    MsgLayerChanges current, saved;
    u8 reserved1818[0x1998 - 0x1818];
    u32 primitive;

    void setRenderStateAndSelect(GSgfxVF* format);
    void beginSurface(u16 vertices);
    void endSurface();

    inline void setMessageTexture(GStexture* texture) {
        if (current.textures[0] != texture ||
            saved.textures[0] != texture || texture->dirty) {
            current.textures[0] = texture;
            current.textureDirty |= 1;
            saved.textures[0] = texture;
            saved.textureDirty |= 1;
        }
    }

    inline void markChanged(u32& active, u32& backup, u32 group, u32 mask = 1) {
        active |= mask;
        current.dirty |= group;
        backup |= mask;
        saved.dirty |= group;
    }

    inline void setStageCount(u8 count) {
        stageCount = count;
        markChanged(current.stageCountDirty, saved.stageCountDirty, 8);
    }

    inline void setStageOrder(u8 stage, GXTexMapID texture, GXTexCoordID coordinate, GXChannelID color) {
        mapping[stage].texture = texture;
        mapping[stage].coordinate = coordinate;
        mapping[stage].color = color;
        markChanged(current.mappingDirty, saved.mappingDirty, 8, 1U << stage);
    }

    inline void setKonstColor(u8 stage, GXTevKColorSel selector) {
        konstColors[stage] = selector;
        markChanged(current.konstColorDirty, saved.konstColorDirty, 0x10, 1U << stage);
    }

    inline void setColorInputs(u8 stage, GXTevColorArg a, GXTevColorArg b, GXTevColorArg c, GXTevColorArg d) {
        colorArgs[stage][0] = a;
        colorArgs[stage][1] = b;
        colorArgs[stage][2] = c;
        colorArgs[stage][3] = d;
        markChanged(current.colorArgDirty, saved.colorArgDirty, 8, 1U << stage);
    }

    inline void setColorOperation(u8 stage, GXTevOp op, GXTevBias bias, GXTevScale scale,
                                  u8 clamp, GXTevRegID output) {
        colorOps[stage].operation = op;
        colorOps[stage].bias = bias;
        colorOps[stage].scale = scale;
        colorOps[stage].clamp = clamp;
        colorOps[stage].output = output;
        markChanged(current.colorOpDirty, saved.colorOpDirty, 8, 1U << stage);
    }

    inline void setAlphaInputs(u8 stage, GXTevAlphaArg a, GXTevAlphaArg b, GXTevAlphaArg c, GXTevAlphaArg d) {
        alphaArgs[stage][0] = a;
        alphaArgs[stage][1] = b;
        alphaArgs[stage][2] = c;
        alphaArgs[stage][3] = d;
        markChanged(current.alphaArgDirty, saved.alphaArgDirty, 8, 1U << stage);
    }

    inline void setAlphaOperation(u8 stage, GXTevOp op, GXTevBias bias, GXTevScale scale,
                                  u8 clamp, GXTevRegID output) {
        alphaOps[stage].operation = op;
        alphaOps[stage].bias = bias;
        alphaOps[stage].scale = scale;
        alphaOps[stage].clamp = clamp;
        alphaOps[stage].output = output;
        markChanged(current.alphaOpDirty, saved.alphaOpDirty, 8, 1U << stage);
    }

    inline void setMaterialColor(MsgColor value) {
        materialColor = value.word;
        markChanged(current.materialDirty, saved.materialDirty, 0x10);
    }
};

typedef char MsgLayerChangesSize[sizeof(MsgLayerChanges) == 0xb8 ? 1 : -1];
typedef char MsgLayerMaterialOffset[offsetof(GSgfxLayer, materialColor) == 0x14f4 ? 1 : -1];
typedef char MsgLayerDirtyOffset[offsetof(GSgfxLayer, current) == 0x16a8 ? 1 : -1];
typedef char MsgLayerPrimitiveOffset[offsetof(GSgfxLayer, primitive) == 0x1998 ? 1 : -1];

extern "C" {
GSgfxLayer* _TargetLayer;
GSgfxLayer* GSgfxLayerFindByID(u32);
void spriteSetEnv(s32);s32 timeGetLastFrameTime();u16 *windowGetKeyInfo();
s32 GSsndPlayNow(u32);s32 menuSubGetKaiwaCsrID();s32 menuSubGetKaiwaCloseWindowID();
void windowDrawSprite(s32,s32,void*,s32,s32,s32);
double cos(double);
}

static inline u8* msgGlyphTexelPair(u8* image, s32 x, s32 tileRow, s32 rowInTile) {
    s32 tileOffset = ((x >> 3) + tileRow) << 5;
    s32 byteInTile = ((x & 7) + rowInTile) >> 1;
    return (u8*)(tileOffset + byteInTile + image);
}

static inline void msgShadowVertex(s16 x, s16 y, u8 alpha, f32 u, f32 v) {
    *(s16*)0xCC008000 = x;
    *(s16*)0xCC008000 = y;
    *(u8*)0xCC008000 = 0;
    *(u8*)0xCC008000 = 0;
    *(u8*)0xCC008000 = 0;
    *(u8*)0xCC008000 = alpha;
    *(f32*)0xCC008000 = u;
    *(f32*)0xCC008000 = v;
}

static inline void msgShadowQuad(s16 x0, s16 y0, s16 x1, s16 y1, u8 alpha, f32 u0, f32 v0, f32 u1, f32 v1) {
    msgShadowVertex(x0, y0, alpha, u0, v0);
    msgShadowVertex(x1, y0, alpha, u1, v0);
    msgShadowVertex(x0, y1, alpha, u0, v1);
    msgShadowVertex(x1, y1, alpha, u1, v1);
}

static inline void msgColorVertex(s16 x, s16 y, MSG_TASK_WORK* task, f32 u, f32 v) {
    *(s16*)0xCC008000 = x;
    *(s16*)0xCC008000 = y;
    *(u32*)0xCC008000 = task->color;
    *(f32*)0xCC008000 = u;
    *(f32*)0xCC008000 = v;
}

void _msgMakeTexture(MSG_TASK_WORK* task, u8* pixels, s16 width, s16 height, s16 bearing) {
    s32 x;
    s32 rowBytes;
    u8 shadowAlpha;
    s16 x0, x1, y0, y1;
    s32 y;
    u8* image;
    s32 row;
    s32 sourceOffset;
    s32 column;
    s32 tileRow, rowInTile;
    u8* source;
    f32 u0, u1, v0, v1;

    if (_pMw->textureX + width + 2 >= 512) {
        _pMw->textureY += _pMw->rowHeight + 2;
        _pMw->textureX = 2;
        _pMw->rowHeight = task->glyphHeight + 2;
        if (_pMw->textureY + _pMw->rowHeight >= 512) {
            _pMw->textureY = 1;
        }
    }
    if (_pMw->rowHeight < height) {
        _pMw->rowHeight = task->glyphHeight;
    }

    image = _pMw->image;
    rowBytes = ((width + 1) & ~1) / 2;
    // I4 tiles hold 8 by 8 texels, with two texels in each byte.
    for (y = -1; y < height + 1; ++y) {
        row = _pMw->textureY + y;
        tileRow = (row >> 3) * 64;
        rowInTile = (row & 7) << 3;
        for (x = -2; x < width + 2; x += 2) {
            sourceOffset = _pMw->textureX + x;
            *msgGlyphTexelPair(image, sourceOffset, tileRow, rowInTile) = 0;
        }
    }
    for (y = 0, sourceOffset = 0; y < height; ++y) {
        row = _pMw->textureY + y;
        tileRow = (row >> 3) * 64;
        rowInTile = (row & 7) << 3;
        source = pixels + sourceOffset;
        for (x = 0; x < width; x += 2) {
            column = _pMw->textureX + x;
            *msgGlyphTexelPair(image, column, tileRow, rowInTile) = *source++;
        }
        sourceOffset = sourceOffset + rowBytes;
    }

    x0 = task->cursorX;
    y0 = task->reserved43 + (bearing * task->scaleY + task->cursorY);
    x1 = width * task->scaleX + x0;
    y1 = height * task->scaleY + y0;
    u0 = _pMw->textureX / 512.0f;
    v0 = _pMw->textureY / 512.0f;
    u1 = (_pMw->textureX + width) / 512.0f;
    v1 = (_pMw->textureY + height) / 512.0f;
    shadowAlpha = (u32)(u8)task->color * 0xC0 / 255;

    y0 -= 2;
    y1 -= 2;
    _TargetLayer->primitive = GX_TRIANGLESTRIP;
    switch (task->immediate) {
    case 0:
    default:
        _TargetLayer->beginSurface(4);
        break;
    case 1:
        _TargetLayer->beginSurface(8);
        msgShadowQuad(x0 + 1, y0 + 1, x1 + 1, y1 + 1, shadowAlpha, u0, v0, u1, v1);
        break;
    case 2:
        _TargetLayer->beginSurface(20);
        msgShadowQuad(x0 - 1, y0, x1 - 1, y1, shadowAlpha, u0, v0, u1, v1);
        msgShadowQuad(x0 + 1, y0, x1 + 1, y1, shadowAlpha, u0, v0, u1, v1);
        msgShadowQuad(x0, y0 - 1, x1, y1 - 1, shadowAlpha, u0, v0, u1, v1);
        msgShadowQuad(x0, y0 + 1, x1, y1 + 1, shadowAlpha, u0, v0, u1, v1);
        break;
    }
    msgColorVertex(x0, y0, task, u0, v0);
    msgColorVertex(x1, y0, task, u1, v0);
    msgColorVertex(x0, y1, task, u0, v1);
    msgColorVertex(x1, y1, task, u1, v1);
    _TargetLayer->endSurface();
    _pMw->textureX += rowBytes * 2 + 2;
}

static inline void msgMissingVertex(s16 x,s16 y) {
 *(s16*)0xcc008000=x;*(s16*)0xcc008000=y;*(u8*)0xcc008000=0xff;*(u8*)0xcc008000=0xff;*(u8*)0xcc008000=0xff;*(u8*)0xcc008000=0xff;
}

void _msgSetChar(MSG_TASK_WORK* task, u16 code) {
    tagFONT_INFO* group;
    if (code == 0x20) {
        task->charWidth = (task->glyphWidth / 2) * task->scaleX;
        return;
    }
    tagFONT_INFO* info = _msgGetCodeInfo(task, code, &group);
    if (!info) {
        s16 x0 = task->cursorX;
        s16 y0 = (s32)task->cursorY + 2;
        s16 x1 = task->glyphWidth * task->scaleX + x0;
        s16 y1 = task->glyphHeight * task->scaleY + y0;
        _TargetLayer->setRenderStateAndSelect(GSgfxVFBuildTemp(0, 3, 0, 0, 1, 5, 0, 0, 0));
        _TargetLayer->primitive = GX_TRIANGLESTRIP;
        _TargetLayer->beginSurface(4);
        msgMissingVertex(x0, y0);
        msgMissingVertex(x1, y0);
        msgMissingVertex(x0, y1);
        msgMissingVertex(x1, y1);
        _TargetLayer->endSurface();
        _TargetLayer->setRenderStateAndSelect(GSgfxVFBuildTemp(0, 3, 0, 0, 1, 5, 1, 1, 4));
        task->charWidth = task->glyphWidth * task->scaleX + 2.0f;
        return;
    }
    u32 data = *(u32*)((u8*)info + 4);
    s16 width = info->data[0];
    u8 height = info->data[1];
    u8* pixels = (u8*)group + *(u32*)((u8*)group + 4) + (data & 0xffffff);
    _msgMakeTexture(task, pixels, width, height, (s8)(data >> 24));
    task->charWidth = (s16)width * task->scaleX;
}

struct MsgRubyAdjustment { u16 code; f32 scaleX, scaleY, x, y; };
static MsgRubyAdjustment _adjustTable[2] = {
    {0x3057, 1.0f, 0.9f, 0.0f, 1.0f},
    {0x304d, 1.0f, 1.0f, 0.0f, -1.0f}
};

void _msgDispRuby(MSG_TASK_WORK* t)
{
    f32 half = 0.5f;
    f32 sx;
    f32 sy;
    f32 saveX;
    f32 saveY;
    u8 done;
    u8 left;
    const u8* p;
    t->rubyIndex++;
    done = t->rubyCount * t->rubyIndex / t->rubyBaseCount;
    left = done - t->rubyPosition;
    saveX = t->cursorX;
    saveY = t->cursorY;
    t->cursorX = t->rubyX;
    t->cursorY = t->rubyY;
    p = (const u8*)t->rubyText;
    while (left != 0) {
        u32 code;
        sx = t->scaleX;
        sy = t->scaleY;
        t->scaleX = t->scaleX * half;
        t->scaleY = t->scaleY * half;
        code = *(const u16*)p;
        p += 2;
        if (code == 0xFFFF) {
            p += 1;
        } else {
            s32 i;
            for (i = 0; i < 2; i++) {
                if (code == _adjustTable[i].code) {
                    t->scaleX = t->scaleX * _adjustTable[i].scaleX;
                    t->scaleY = t->scaleY * _adjustTable[i].scaleY;
                    t->cursorX = t->cursorX + _adjustTable[i].x;
                    t->cursorY = t->cursorY + _adjustTable[i].y;
                }
            }
            _msgSetChar(t, code);
            t->cursorX = t->cursorX + t->charWidth;
            t->cursorY = t->rubyY;
            left--;
        }
        t->scaleX = sx;
        t->scaleY = sy;
    }
    t->rubyText = (const u16*)p;
    t->rubyPosition = done;
    t->rubyX = t->cursorX;
    t->rubyY = t->cursorY;
    t->cursorX = saveX;
    t->cursorY = saveY;
}

extern "C" {
struct MsgSound { u16 category, soundID; };
extern MsgSound* message_se;
extern u32* message_se_number;
void GSsndStopNow(u32);
}

static inline u32 msgGetSound(MsgTask* task) {
    u32 result = 0;
    MsgSound* sounds = message_se;
    if (!sounds) return result;
    for (u32 i = 0; i < *message_se_number; ++i) {
        if (task->soundClass == sounds[i].category) {
            result = sounds[i].soundID;
            break;
        }
    }
    return result;
}

extern "C" u8 lbl_804E834C=3;
extern "C" {
static s32 cnt$2342;
static s8 init$2343;
static s32 cnt$2348;
static s8 init$2349;
}

static inline void _msgDrawPrompt(MsgTask* task, s32& frame, bool close) {
    s32 x = 2.0f + task->cursorX;
    s32 y = close ? task->cursorY : 8.0f + task->cursorY;
    f32 offset = (f32)cos((3.1415927f * (f32)frame) / 25.0f);
    y += (s32)(4.0f * offset);
    frame += timeGetLastFrameTime();
    frame %= 50;
    s32 layer = _TargetLayer->id;
    windowDrawSprite(x, y, 0, (u16)(close ? menuSubGetKaiwaCloseWindowID() : menuSubGetKaiwaCsrID()), 0,
                     layer);
}

static s32 _msgMainSub(MsgTask* task, u8 mode, u32 buttons, bool paused) {
    const u16* end;
    s8 depth;
    u8 quote = 0, speaking = 0;
    MsgColor white = {0xffffffff};
    if (!task)
        return -1;
    if (!task->state)
        return -1;
    spriteSetEnv(_TargetLayer->id);
    _TargetLayer->setRenderStateAndSelect(GSgfxVFBuildTemp(0, 3, 0, 0, 1, 5, 1, 1, 4));
    GStexture* texture = _pMw->textures[_pMw->textureIndex];
    _TargetLayer->setMessageTexture(texture);
    _TargetLayer->setStageCount(1);
    _TargetLayer->setStageOrder(0, GX_TEXMAP0, GX_TEXCOORD0, GX_COLOR0A0);
    _TargetLayer->setMaterialColor(white);
    _TargetLayer->setKonstColor(0, GX_TEV_KCSEL_K0);
    _TargetLayer->setColorInputs(0, GX_CC_ZERO, GX_CC_KONST, GX_CC_RASC, GX_CC_ZERO);
    _TargetLayer->setColorOperation(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    _TargetLayer->setAlphaInputs(0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    _TargetLayer->setAlphaOperation(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    _pMw->image = (u8*)GStextureLockImage(texture, 0);
    if (buttons & 0x30)
        task->rubyEnabled = 1;
    else
        task->rubyEnabled = 0;
    u32 multiplier = (*windowGetKeyInfo() & 0x30) ? lbl_804E834C : 1;
    u8 stop = 0;
    task->measuring = 0;
    task->rubyState = 0;
    task->waitPrompt = 0;
    task->closePrompt = 0;
    s32 frames = timeGetLastFrameTime();
    if (frames == 0)
        frames = 1;
    if (!paused) {
        // The unused result is deleted during register colouring, so MWCC schedules this block a second time.
        __cntlzw((u32)frames);
        for (s32 i = 0; i < frames * (s8)multiplier; ++i) {
            for (;;) {
                u16 code = _msgGetNextCode(task);
                if (!code) {
                    task->state = 2;
                    break;
                }
                if (code == 0xffff)
                    stop = _msgCallCtrlFunc(task, _msgNextByte(task));
                else if (task->rubyState != 2) {
                    stop = 1;
                    if (mode)
                        stop = 0;
                    speaking = 1;
                }
                if (stop)
                    break;
            }
        }
    }
    end = task->textCursor;
    depth = task->textDepth;
    const u16* returns[3];
    const u16** savedReturns = returns;
    savedReturns[0] = task->returnText[0];
    savedReturns[1] = task->returnText[1];
    savedReturns[2] = task->returnText[2];
    task->measuring = 1;
    task->cursorX = task->originX;
    task->cursorY = task->originY;
    task->textCursor = task->textBase;
    task->textDepth = 0;
    task->rubyState = 0;
    for (;;) {
        if (task->textCursor == end) {
            s32 i = 0;
            s8 count = task->textDepth;
            for (; i < count; ++i)
                if (task->returnText[i] != savedReturns[i])
                    break;
            if (i == count)
                break;
        }
        u16 code = _msgGetNextCode(task);
        if (!code)
            break;
        if (code == 0xffff) {
            _msgCallCtrlFunc(task, _msgNextByte(task), MsgLookupDraw);
            if (quote && task->cursorX == task->originX)
                task->cursorX += (s32)task->glyphWidth;
        } else if (task->rubyState != 2) {
            _msgSetChar(task, code);
            task->cursorX += task->charWidth;
            if (!task->quoteMode) {
                if (code == 0x300c)
                    quote = 1;
                if (code == 0x300d)
                    quote = 0;
            }
            if (task->rubyState == 1)
                _msgDispRuby(task);
        }
    }
    if (mode)
        speaking = 0;
    if (speaking != task->soundActive) {
        u32 sound = msgGetSound(task);
        if (sound) {
            if (speaking)
                GSsndPlayNow(sound);
            else
                GSsndStopNow(sound);
        }
        task->soundActive = speaking;
    }
    if (task->waitPrompt) {
        if (init$2343 == 0) {
            cnt$2342 = 0;
            init$2343 = 1;
        }
        _msgDrawPrompt(task, cnt$2342, false);
    }
    if (task->closePrompt) {
        if (init$2349 == 0) {
            cnt$2348 = 0;
            init$2349 = 1;
        }
        _msgDrawPrompt(task, cnt$2348, true);
    }
    task->textCursor = end;
    task->textDepth = depth;
    task->returnText[0] = savedReturns[0];
    task->returnText[1] = savedReturns[1];
    task->returnText[2] = savedReturns[2];
    GStextureUnlockImage(_pMw->textures[_pMw->textureIndex]);
    return 0;
}

extern "C" s32 GSmsgInit(u16 taskCount, u16 fontCount) {
    memset(&_MsgSysWork, 0, sizeof(MsgSystem));
    _pMw->tasks = (MsgTask*)GSmemAlloc(taskCount * sizeof(MsgTask));
    if (!_pMw->tasks) { GSlogWrite("GSmsgの初期化に失敗しました\n"); return -1; }
    _pMw->fonts = (MsgFontSlot*)GSmemAlloc(fontCount * sizeof(MsgFontSlot));
    if (!_pMw->fonts) { GSlogWrite("GSmsgの初期化に失敗しました\n"); return -1; }
    MsgTask* task;
    s32 i;
    for (i = 0; i < taskCount; ++i) {
        task = &_pMw->tasks[i];
        memset(task, 0, sizeof(MsgTask));
        task->scaleX = 1.0f;
        task->scaleY = 1.0f;
    }
    _pMw->taskCount = taskCount;
    for (i = 0; i < fontCount; ++i) {
        MsgFontSlot* font = &_pMw->fonts[i];
        font->identifier = 0xffff;
        font->data = 0;
    }
    _pMw->fontCount = fontCount;
    _pMw->textures[0] = GStextureCreate(512, 512, 64, 0, 0);
    _pMw->textures[1] = GStextureCreate(512, 512, 64, 0, 0);
    return 0;
}

extern "C" s32 GSmsgSetCtrlFunc(void* controls) { _pMw->controls = (MsgControl*)controls; return 0; }

extern "C" void* GSmsgFontOpen(void* font) {
    MsgFontBlob* blob = (MsgFontBlob*)font;
    MsgFontSlot* slot;
    s32 i;
    u16 count;
    u16 identifier;
    s32 offset;
    for (;;) {
        identifier = blob->identifier;
        if (identifier == 0xffff) return 0;
        count = _pMw->fontCount;
        for (i = 0; i < count; ++i) {
            slot = &_pMw->fonts[i];
            if (slot->data != 0 && slot->identifier == blob->identifier) break;
        }
        if (i == count) {
            i = 0;
            offset = 0;
            for (; i < _pMw->fontCount; ++i) {
                slot = (MsgFontSlot*)((u8*)_pMw->fonts + offset);
                if (slot->data == 0) {
                    MsgFontGroup* group = &blob->group;
                    slot->identifier = identifier;
                    slot->width = blob->width;
                    slot->height = blob->height;
                    slot->data = (void*)blob->nextOffset;
                    slot->data = group;
                    group->next = 0;
                    group->previous = 0;
                    break;
                }
                offset += sizeof(MsgFontSlot);
            }
            if (i == _pMw->fontCount) GSlogWrite("[GSmsgFontOpen]  FONT[%d]の登録数をオーバーしました\n", blob->identifier);
        } else {
            MsgFontGroup* group = &blob->group;
            MsgFontGroup* node = (MsgFontGroup*)slot->data;
            for (;;) {
                if (node == group) return 0;
                if (!node->next) {
                    node->next = group;
                    group->next = 0;
                    group->previous = node;
                    break;
                }
                node = node->next;
            }
        }
        if (!blob->nextOffset) break;
        blob = (MsgFontBlob*)((u8*)blob + blob->nextOffset);
    }
    return font;
}

extern "C" s32 GSmsgFontClose(void* font)
{
    MsgFontBlob* blk = (MsgFontBlob*)font;
    MsgSystem* mw;
    s32 n;
    MsgFontSlot* slot;
    MsgFontGroup* p;
    MsgFontGroup* prev;
    s32 i;

    while (1) {
        mw = _pMw;
        n = mw->fontCount;
        for (i = 0; i < n; i++) {
            slot = &mw->fonts[i];
            if (slot->data != 0) {
                if (slot->identifier == blk->identifier) break;
            }
        }
        if (i != n) {
            p = (MsgFontGroup*)slot->data;
            while (p != 0) {
                if (p == &blk->group) {
                    prev = p->previous;
                    if (prev == 0 && p->next == 0) {
                        slot->identifier = 0xFFFF;
                        slot->data = 0;
                    } else {
                        if (prev != 0) {
                            prev->next = p->next;
                        } else {
                            slot->data = p->next;
                        }
                        if (p->next != 0) {
                            p->next->previous = p->previous;
                        }
                    }
                    break;
                }
                p = p->next;
            }
        }
        if (blk->nextOffset == 0) break;
        blk = (MsgFontBlob*)((u8*)blk + blk->nextOffset);
    }
    return 0;
}

extern "C" MsgBundle* GSmsgOpen(MsgBundle* added) {
    MsgBundle* first = _pMw->bundles;
    if (!first) {
        _pMw->bundles = added;
        added->next = 0;
        added->previous = 0;
        return added;
    }
    MsgBundle* bundle = first;
    for (;;) {
        if (bundle == added) return 0;
        MsgBundle* next = bundle->next;
        if (!next) {
            bundle->next = added;
            added->next = 0;
            added->previous = bundle;
            return added;
        }
        bundle = next;
    }
}

extern "C" s32 GSmsgClose(MsgBundle* target) {
    if (!_pMw->bundles) return -1;
    MsgBundle* bundle = _pMw->bundles;
    while (bundle) {
        if (bundle == target) {
            if (bundle->previous) bundle->previous->next = bundle->next;
            else _pMw->bundles = bundle->next;
            if (bundle->next) bundle->next->previous = bundle->previous;
            break;
        }
        bundle = bundle->next;
    }
    return 0;
}

inline MsgTask* _msgFindTask(u32 identifier) {
    u8 index = 0;
    while (index < _pMw->taskCount) {
        MsgTask* task = _pMw->tasks + index;
        ++index;
        if (task->state && task->messageID == identifier) return task;
    }
    return 0;
}

extern "C" s32 GSmsgExec(u32 identifier, u8 fontSelection, u8 soundClass) {
    MsgSystem* mw = _pMw;
    MsgTask* task;
    MsgBundle* found;
    s32 count = mw->taskCount;
    s32 i = 0;
    for (; i < count; ++i) {
        task = mw->tasks + i;
        if (task->state == 0) break;
    }
    if (i == count) {
        GSlogWrite("GSmsgExec(%08x) 失敗（ワーク不足）\n", identifier);
        return -1;
    }
    u16* text = _msgFindText(identifier, &found);
    if (!text) {
        GSlogWrite("GSmsgExec(%08x) 失敗（データが無い）\n", identifier);
        return -1;
    }
    memset(task, 0, sizeof(MsgTask));
    task->state = 1;
    task->scaleX = 1.0f;
    task->scaleY = 1.0f;
    task->color = 0xf0f0f0ff;
    task->textStart = text;
    task->textBase = text;
    task->textCursor = text;
    task->fontID = found->font;
    task->messageID = identifier;
    task->fontSelection = fontSelection;
    task->soundClass = soundClass;
    GSmsgSetFontInfo(task);
    return 0;
}

extern "C" void GSmsgDaemon() {
    GStextureUnlockImage(_pMw->textures[_pMw->textureIndex]);
    _pMw->textureX = 2;
    _pMw->textureY = 1;
    _pMw->textureIndex ^= 1;
}

extern "C" s32 GSmsgMain(u32 layerID, s32 identifier, u32 steps, bool paused) {
    if (pauseIsPause() && (identifier >= 106 || identifier < 101)) paused = true;
    _TargetLayer = GSgfxLayerFindByID(layerID);
    if (!_TargetLayer) return -1;
    MsgTask* task = _msgFindTask(identifier);
    if (!task) return -1;
    return _msgMainSub(task, task->fontSelection, steps, paused);
}

extern "C" void GSmsgKill(u32 identifier) {
    MsgTask* task = _msgFindTask(identifier);
    if (task) {
        u32 sound = msgGetSound(task);
        if (sound) GSsndStopNow(sound);
        task->state = 0;
    }
}

extern "C" s32 GSmsgPrintRect(u32 layerID, s32 x, s32 y, s16 width, s16 height, u32 color, u32 identifier) {
    _TargetLayer = GSgfxLayerFindByID(layerID);
    if (!_TargetLayer) return -1;
    static MsgTask Task;
    MsgTask* task = &Task;
    MsgBundle* bundle;
    u16* text = _msgFindText(identifier, &bundle);
    if (!text) return -1;
    _msgInitTask(task, text);
    task->fontID = bundle->font;
    task->messageID = identifier;
    task->originX = x;
    task->originY = y;
    task->boxWidth = width;
    task->boxHeight = height;
    task->fontSelection = 3;
    task->color = color;
    task->immediate = 1;
    GSmsgSetFontInfo(task);
    return _msgMainSub(task, task->fontSelection, 0, false);
}

extern "C" s32 GSmsgPrintRight(u32 mode, s32 x, s32 y, s16 width, s16 height, u32 flags, u32 message) {
    s16 textWidth = GSmsgGetRect(message) >> 16;
    x += width - textWidth;
    return GSmsgPrintRect(mode, x, y, width, height, flags, message);
}

extern "C" s32 GSmsgPrint2(u32 mode, s32 x, s32 y, u32 flags, u32 message) {
    return GSmsgPrintRect(mode, x, y, 0, 0, flags, message);
}

extern "C" s32 logVsnprintf_float(char*,u32,const char*,va_list);
extern "C" s32 GSprint(u32 layer,s32 x,s32 y,u32 color,const char *format,...) {
 static MsgTask Task;static char buff[256];static u16 gcstr[512];
 _TargetLayer=GSgfxLayerFindByID(layer);if(!_TargetLayer)return -1;
 va_list args;va_start(args,format);logVsnprintf_float(buff,255,format,args);va_end(args);buff[255]=0;SJIStoGSchar(gcstr,buff);
 MsgTask *task=&Task;_msgInitTask(task,gcstr);task->originX=x;task->originY=y;task->color=color;task->immediate=1;task->fontID=2;GSmsgSetFontInfo(task);
 spriteSetEnv(_TargetLayer->id);
 _TargetLayer->setRenderStateAndSelect(GSgfxVFBuildTemp(0, 3, 0, 0, 1, 5, 1, 1, 4));
 GStexture *texture=_pMw->textures[_pMw->textureIndex];
 _TargetLayer->setMessageTexture(texture);
 _pMw->image=(u8*)GStextureLockImage(_pMw->textures[_pMw->textureIndex],0);task->cursorX=task->originX;task->cursorY=task->originY;
 for(;;){u16 code=_msgGetNextCode(task);if(code==0)break;if(code==10||code==13)continue;_msgSetChar(task,code);task->cursorX+=task->charWidth;}
 GStextureUnlockImage(_pMw->textures[_pMw->textureIndex]);return 0;
}

extern "C" void GSmsgInitRuby(MsgTask* task) {
    const u16* returns[3];
    const u16** saved = returns;
    u8 baseCount;
    u8 rubyCount;
    u8 phase;
    s16 baseWidth;
    s16 rubyWidth;
    s8 rubyEnabled;
    u8 measuring;
    const u16* cursor;
    s8 depth;
    saved[0] = task->returnText[0];
    saved[1] = task->returnText[1];
    saved[2] = task->returnText[2];
    baseCount = 0;
    rubyCount = 0;
    cursor = task->textCursor;
    baseWidth = 0;
    depth = task->textDepth;
    rubyEnabled = task->rubyEnabled;
    measuring = task->measuring;
    rubyWidth = 0;
    phase = 0;
    task->rubyText = 0;
    task->rubyIndex = 0;
    task->rubyPosition = 0;
    task->measuring = 0;
    task->rubyEnabled = 1;
    task->rubyState = 1;
    while (phase < 2) {
        for (;;) {
            u16 code = _msgGetNextCode(task);
            if (!code) break;
            if (code == 0xffff) {
                u32 command = _msgNextByte(task);
                _msgCallCtrlFunc(task, command);
                if (phase == 0) {
                    if (task->rubyState == 2) { task->rubyText = task->textCursor; break; }
                } else if (task->rubyState == 0) break;
            } else {
                tagFONT_INFO* info = _msgGetCodeInfo(task, code, 0);
                s16 width;
                if (info) width = info->data[0];
                else width = task->glyphWidth;
                if (phase == 0) {
                    ++baseCount;
                    baseWidth = baseWidth + ((s16)width * task->scaleX + 2.0f);
                } else {
                    ++rubyCount;
                    rubyWidth = rubyWidth + (0.5f * ((s16)width * task->scaleX) + 2.0f);
                }
            }
        }
        ++phase;
    }
    f32 rubyCharWidth = 0.5f * (task->glyphWidth * task->scaleX);
    task->rubyBaseCount = baseCount;
    task->rubyCount = rubyCount;
    task->rubyX = task->cursorX + (baseWidth - rubyWidth) / 2;
    task->rubyWidth = rubyCharWidth;
    task->rubyY = -((0.4f * task->glyphHeight) - task->cursorY);
    task->textCursor = cursor;
    task->textDepth = depth;
    task->returnText[0] = saved[0];
    task->returnText[1] = saved[1];
    task->returnText[2] = saved[2];
    task->rubyEnabled = rubyEnabled != 0;
    task->measuring = measuring;
}

extern "C" u32 GSmsgGetRect(u32 identifier) {
    MsgTask* task;
    s16 width = 0;
    s16 height = 0;
    u8 quote = 0;
    if (!identifier) return 0;
    MsgBundle* bundle;
    u16* text = _msgFindText(identifier, &bundle);
    if (!text) return 0;
    static MsgTask Task;
    task = &Task;
    _msgInitTask(task, text);
    task->fontID = bundle->font;
    task->messageID = identifier;
    task->measuring = 1;
    GSmsgSetFontInfo(task);
    u16 code;
    for (;;) {
        code = _msgGetNextCode(task);
        if (!code) break;
        if (code == 0xffff) {
            u32 command = _msgNextByte(task);
            if (command == 3 || command == 0x6e || command == 0x6d) {
                task->cursorX += task->glyphWidth;
                if (width < task->cursorX) width = task->cursorX;
            }
            _msgCallCtrlFunc(task, command, MsgLookupRect);
            if (quote && task->cursorX == task->originX) task->cursorX += (s32)task->glyphWidth;
        } else {
            if (task->rubyState == 2) continue;
            if (code == 0x20) task->charWidth = (task->glyphWidth / 2) * task->scaleX;
            else {
                tagFONT_INFO* info = _msgGetCodeInfo(task, code, 0);
                if (!info) task->charWidth = task->glyphWidth * task->scaleX;
                else task->charWidth = info->data[0] * task->scaleX;
            }
            if (!task->quoteMode) {
                if (code == 0x300c) quote = 1;
                if (code == 0x300d) quote = 0;
            }
            task->cursorX += task->charWidth;
        }
        if (width < task->cursorX) width = task->cursorX;
        if (height < task->cursorY) height = task->cursorY;
    }
    height += task->glyphHeight * task->scaleY + 1.0f;
    return ((width - 1) << 16) | height;
}

extern "C" s32 GSmsgIsCheck(u32 identifier) {
    MsgTask* task = _msgFindTask(identifier);
    if (task && task->state == 1) return 1;
    return 0;
}

extern "C" u32 GSmsgGetLength(u32 identifier) {
    if (!identifier) return 0;
    return _msgGetLength(_msgFindText(identifier, 0));
}

extern "C" u32 GSmsgGetCharLength(const u16* text) { return _msgGetLength(text); }

extern "C" u16* GSmsgGetGSchar(u32 identifier) { return _msgFindText(identifier, 0); }

#pragma auto_inline on
extern "C" void GSmsgSetFontInfo(MsgTask* task) {
    MsgSystem* system = _pMw;
    MsgFontSlot* font;
    for (s32 i = 0; i < system->fontCount; ++i) {
        font = &system->fonts[i];
        if (font->identifier == task->fontID) {
            task->glyphWidth = font->width;
            task->glyphHeight = font->height;
            u16 identifier = task->fontID;
            if (identifier == 0) {
                switch (pokecoloGetLanguage()) {
                case 1: task->glyphAdvance = 15; break;
                default: task->glyphAdvance = 11; break;
                }
                return;
            }
            if (identifier == 1 || identifier == 3) { task->glyphAdvance = 6; return; }
            task->glyphAdvance = (s8)(s32)(0.5 * task->glyphHeight + 1.0);
            return;
        }
    }
}
#pragma auto_inline off

extern "C" void GSmsgSetColor(MsgTask* task) {
    MsgColor color = {0xffffffff};
    if (!_TargetLayer) _TargetLayer = GSgfxLayerFindByID(7);
    if (_TargetLayer) {
        color.channel[0] = task->color >> 24;
        color.channel[1] = (task->color >> 16) & 0xff;
        color.channel[2] = (task->color >> 8) & 0xff;
        color.channel[3] = task->color & 0xff;
        _TargetLayer->setMaterialColor(color);
    }
}

extern "C" void GSmsgAdjustAlign(MsgTask* task) {
    if (task->boxWidth != 0) {
        s16 width = GSmsgGetRect(task->messageID) >> 16;
        u8 alignment = task->alignment;
        switch (alignment) {
        case 0: task->cursorX = task->originX; return;
        case 1: task->cursorX = task->originX + (task->boxWidth - width) / 2; return;
        case 2: task->cursorX = task->originX + task->boxWidth - width; break;
        }
    }
}

extern "C" s32 GScharCmp(const u16* left, const u16* right) {
    u32 leftLength = _msgGetLength(left);
    u32 rightLength = _msgGetLength(right);
    if (leftLength == rightLength) {
        for (u32 i = 0; i < rightLength; ++i) {
            if (left[i] != right[i]) { if (left[i] > right[i]) return 1; else return -1; }
        }
        return 0;
    } else if (leftLength > rightLength) {
        for (u32 i = 0; i < rightLength; ++i) {
            if (left[i] != right[i]) { if (left[i] > right[i]) return 1; else return -1; }
        }
        return 1;
    } else {
        for (u32 i = 0; i < leftLength; ++i) {
            if (left[i] != right[i]) { if (left[i] > right[i]) return 1; else return -1; }
        }
        return -1;
    }
}

extern "C" u16* GScharCpy(u16* destination, const u16* source) {
    if (!destination) return 0;
    if (!source) destination[0] = 0;
    else memcpy(destination, source, _msgGetSize(source));
    return destination;
}

extern "C" u16* GScharLenCpy(u16* destination, const u16* source, s32 limit) {
    if (limit <= 0) return destination;
    s32 length = (_msgGetSize(source) + 1) / 2;
    if (length >= limit) length = limit - 1;
    memcpy(destination, source, length * 2);
    s32 i = length;
    while (i < limit) destination[i++] = 0;
    return destination;
}

extern "C" u16* GScharCat(u16* destination, const u16* source) {
    u32 length = _msgGetLength(destination);
    memcpy(destination + length, source, _msgGetSize(source));
    return destination;
}

extern "C" s32 GScharMakeFromSJIS(u16* destination, char* source) { return SJIStoGSchar(destination, source); }

static inline s32 convertGbaCharacters(u16* destination, u8* source, s32 remaining, const u16* table) {
    s32 count = 0;
    if (!source) return 0;
    while (remaining != 0 && *source != 0xff) {
        if (destination) *destination++ = table[*source++];
        ++count;
        --remaining;
    }
    if (destination) *destination = 0;
    return count;
}
static inline s32 convertGbaQuotes(u16* destination, u8* source, s32 remaining, u16 opening, u16 closing) {
    s32 count = 0;
    if (!source) return 0;
    while (remaining != 0 && *source != 0xff) {
        if (destination) {
            switch (*source) {
            case 0xb1: *destination++ = opening; break;
            case 0xb2: *destination++ = closing; break;
            default: *destination++ = gba_international_code[*source]; break;
            }
            ++source;
        }
        ++count;
        --remaining;
    }
    if (destination) *destination = 0;
    return count;
}

extern "C" s32 GScharMakeFromGBA(u16* destination, u8* source, s32 count, s32 language) {
    u16* output = destination;
    s32 locale = language;
    s32 remaining = count;
    u8* input = source;
    switch (pokecoloGetCountryCode()) {
    case 0:
    default: return convertGbaCharacters(output, input, remaining, gba_code);
    case 1:
        switch (locale) {
        case 1: return convertGbaCharacters(output, input, remaining, gba_code);
        case 2: case 3: case 4: case 5: case 6: case 8: break;
        default: break;
        }
        return convertGbaCharacters(output, input, remaining, gba_international_code);
    case 2:
        switch (locale) {
        case 1: return convertGbaCharacters(output, input, remaining, gba_code);
        case 3: return convertGbaQuotes(output, input, remaining, 0x201e, 0x201c);
        case 4: return convertGbaQuotes(output, input, remaining, 0xab, 0xbb);
        case 2: case 5: case 6: case 8:
        default: return convertGbaCharacters(output, input, remaining, gba_international_code);
        }
    }
}

static inline s32 encodeGbaCharacters(u8* destination, const u16* source, const u16* table) {
    u32 code;
    const u16* entry;
    const u16* input = source;
    u8* output = destination;
    s32 count = 0;
    if (!input) return 0;
    while ((code = *input) != 0) {
        entry = table;
        s32 index = 0;
        while (code != *entry) {
            ++index;
            ++entry;
            if (index >= 256) { index = 0xb7; break; }
        }
        if (output) *output++ = (u8)index;
        ++count;
        ++input;
    }
    return count;
}
static inline s32 encodeGbaQuotes(u8* destination, const u16* source) {
    u32 code;
    const u16* input = source;
    u8* output = destination;
    s32 count = 0;
    if (!input) return 0;
    while ((code = *input) != 0) {
        s32 index = 0;
        switch (code) {
        case 0xab: case 0x201e: index = 0xb1; break;
        case 0xbb: case 0x201c: index = 0xb2; break;
        default:
            while (code != gba_international_code[index]) {
                ++index;
                if (index >= 256) { index = 0xb7; break; }
            }
            break;
        }
        if (output) *output++ = (u8)index;
        ++count;
        ++input;
    }
    return count;
}

extern "C" s32 GBAMakeFromGSchar(u8* destination, const u16* source, s32 language) {
    switch (pokecoloGetCountryCode()) {
    case 0: default: return encodeGbaCharacters(destination, source, gba_code);
    case 1:
        switch (language) {
        case 1: return encodeGbaCharacters(destination, source, gba_code);
        case 2: case 3: case 4: case 5: case 6: case 8: break;
        default: break;
        }
        return encodeGbaCharacters(destination, source, gba_international_code);
    case 2:
        switch (language) {
        case 1: return encodeGbaCharacters(destination, source, gba_code);
        case 3: case 4: return encodeGbaQuotes(destination, source);
        case 2: case 5: case 6: case 8:
        default: return encodeGbaCharacters(destination, source, gba_international_code);
        }
    }
}

extern "C" u16* GSmsgMakeGScharStr(u16* destination, s32 capacity, u32 identifier) {
    MsgTask* task;
    MsgBundle* bundle;
    u16* text;
    u8* output;
    u8* savedOutput;
    const u8* argument;
    s8 depth;
    u32 limit;
    u32 bytes = 0;
    if (!identifier) return 0;
    if (!destination) return 0;
    if (capacity <= 0) return 0;
    output = (u8*)destination;
    limit = (capacity - 1) * 2;

    text = _msgFindText(identifier, &bundle);
    if (!text) return 0;
    static MsgTask Task;
    task = &Task;
    _msgInitTask(task, text);
    task->fontID = bundle->font;
    task->messageID = identifier;
    task->measuring = 1;
    for (;;) {
        savedOutput = output;
        u32 savedBytes = bytes;
        u16 code = _msgGetNextCode(task);
        if (!code) break;
        bytes += 2;
        if (limit < bytes) break;
        *(u16*)output = code;
        output += 2;
        if (code != 0xffff) continue;
        u32 command = _msgNextByte(task);
        ++bytes;
        if (limit >= bytes) *output++ = command;
        else { output = savedOutput; break; }
        argument = (const u8*)task->textCursor;
        depth = task->textDepth;
        _msgCallCtrlFunc(task, command, MsgLookupString);
        if (depth == task->textDepth) {
            bytes += (const u8*)task->textCursor - argument;
            if (limit >= bytes) {
                while ((const u8*)task->textCursor > argument) *output++ = *argument++;
            } else { output = savedOutput; break; }
        } else { output = savedOutput; bytes = savedBytes; }
    }
    *(u16*)output = 0;
    return destination;
}
