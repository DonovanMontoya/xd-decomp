#include <game/pxdvs/GSAPI/GSgfxM/video.hpp>
#include <game/pxdvs/app/flashmenu/flashmenuPrivate.hpp>

#include <libc/string.h>

extern "C" {
void GSmemFree(void *);
void GSprimSetBlendMode(s32);
void GSgfxLayerSetActive(s32);
void *GSgfxLayerFindByID(s32);
s32 winSpriteGetLayerID(tagWINDOW_WORK *, tagSPRITE_WORK *);
u32 timeGetLastFrameTime();
}
void GSprimSetup2DRender(GSgfxLayer *);
void operator delete(void *);
void operator delete[](void *);
extern "C" void* GSmemAlloc(u32);

#define FLASH_FREE(p) \
    if (p != 0) { \
        if (p != 0) { \
            GSmemFree(p); \
        } \
        p = 0; \
    }

struct _DEFINETEXT {
    u8 reserved0[0x2C];
    u32 records;
};
struct TextGlyphs {
    u8 count;
    u8 pad[3];
    u32 data;
};
struct TextRecord {
    u8 type;
    u8 pad[3];
    u32 data;
    u32 next;
};

struct _DEFINEFONT2 {
    u16 id;
    u8 reserved2[2];
    u16 glyphCount;
    u8 reserved6[0xA];
    u32 field10;
    u32 field14;
    u8 reserved18[4];
    u32 shapes;
};

struct _PLACEOBJECT2 {
    u8 flags;u8 reserved1[3];s32 character,depth;
    FLASHMATRIX matrix;FLASHCXFORM cxform;u32 ratio,name;
};
static inline u16 flashLast(FlashMenu*m, s32 layer){return m->items[m->field10].layerFrames[(u16)layer];}
inline void flashPlaceReference(FlashMenu* menu,s32 depth, _PLACEOBJECT2* object) {
    if((s32)menu->field14 != 0) {
        if(menu->activeFrame <= flashLast(menu, menu->activeLayer)) {
            FlashItem* item=&((FlashLayer*)menu->layers)[menu->activeLayer].items[depth];
            item->field30=0;item->placement=object;
        }
    } else {menu->items[depth].field30=0;menu->items[depth].placement=object;}
}
inline void flashPlaceCharacter(FlashMenu* menu,s32 depth,u16 character) {
    if((s32)menu->field14 != 0) {
        if(menu->activeFrame <= flashLast(menu, menu->activeLayer)) {
            FlashItem* item=&((FlashLayer*)menu->layers)[menu->activeLayer].items[depth];
            item->frame=character;
        }
    } else {menu->items[depth].frame=character;}
}
inline void flashPlaceMatrix(FlashMenu* menu,FLASHMATRIX* matrix,s32 depth) {
    if((s32)menu->field14 != 0) {
        if(menu->activeFrame <= flashLast(menu, menu->activeLayer)) {
            FlashItem* item=&((FlashLayer*)menu->layers)[menu->activeLayer].items[depth];
            memcpy(&item->matrix,matrix,0x18);
        }
    } else {memcpy(&menu->items[depth].matrix,matrix,0x18);}
}
inline void flashPlaceColor(FlashMenu* menu,FLASHCXFORM* color,s32 depth) {
    if((s32)menu->field14 != 0) {
        if(menu->activeFrame <= flashLast(menu, menu->activeLayer)) {
            FlashItem* item=&((FlashLayer*)menu->layers)[menu->activeLayer].items[depth];
            memcpy(&item->cxform, color, sizeof(*color));
        }
    } else {memcpy(&menu->items[depth].cxform, color, sizeof(*color));}
}
inline void flashPlaceRatio(FlashMenu* menu,s32 depth,u32 ratio) {
    if((s32)menu->field14 != 0) {
        if(menu->activeFrame <= flashLast(menu, menu->activeLayer)) {
            FlashItem* item=&((FlashLayer*)menu->layers)[menu->activeLayer].items[depth];
            item->depth=(f32)ratio/65536.0f;
        }
    } else {menu->items[depth].depth=(f32)ratio/65536.0f;}
}

struct _DEFINESHAPE {
    u32 id;
    _FILLSTYLEARRAY fills;
    _LINESTYLEARRAY lines;
    u32 reserved14;
    _SHAPERECORD* records;
};

struct FlashMorphGradientEntry {u8 ratioA,ratioB;u8 reserved2[2];u32 colorA,colorB;};
struct FlashMorphFillStyle {u8 flags;u8 reserved1[3];u32 colorA,colorB;s32 matrixA[6],matrixB[6];u8 count;u8 reserved3D[3];FlashMorphGradientEntry gradients[8];u8 reservedA0[0x34];};
struct _DEFINEMORPHSHAPE {u32 id;u32 reserved4;u32 fillCount;FlashMorphFillStyle* fills;u32 lineCount;void* lines;u32 reserved18;void* start;u32 reserved20;void* end;_DEFINESHAPE* shapes[3];};

struct FlashTagName {s32 id;const char* name;};
static FlashTagName _fltagnametable[] = {
    {0, "stagEnd"},
    {1, "stagShowFrame"},
    {2, "stagDefineShape"},
    {3, "stagFreeCharacter"},
    {4, "stagPlaceObject"},
    {5, "stagRemoveObject"},
    {6, "stagDefineBits"},
    {7, "stagDefineButton"},
    {8, "stagJPEGTables"},
    {9, "stagSetBackgroundColor"},
    {10, "stagDefineFont"},
    {11, "stagDefineText"},
    {12, "stagDoAction"},
    {13, "stagDefineFontInfo"},
    {14, "stagDefineSound"},
    {14, "stagDefineSound"},
    {17, "stagDefineButtonSound"},
    {18, "stagSoundStreamHead"},
    {19, "stagSoundStreamBlock"},
    {20, "stagDefineBitsLossless"},
    {21, "stagDefineBitsJPEG2"},
    {22, "stagDefineShape2"},
    {23, "stagDefineButtonCxform"},
    {24, "stagProtect"},
    {26, "stagPlaceObject2"},
    {28, "stagRemoveObject2"},
    {32, "stagDefineShape3"},
    {33, "stagDefineText2"},
    {34, "stagDefineButton2"},
    {35, "stagDefineBitsJPEG3"},
    {36, "stagDefineBitsLossless2"},
    {37, "stagDefineEditText"},
    {39, "stagDefineSprite"},
    {40, "stagNameCharacter"},
    {43, "stagFrameLabel"},
    {45, "stagSoundStreamHead2"},
    {46, "stagDefineMorphShape"},
    {48, "stagDefineFont2"},
    {56, "stagExportAssets"},
    {57, "stagImportAssets"},
    {-1, 0},
};
struct FlashTag {u32 type,size;};

extern "C" u32 GStextureLoad(GStexture*);
struct FlashAction {u32 type;void* data;FlashAction* next;};
struct FlashBitmap {u16 format,id;u8 reserved4[0xC];GStexture* texture;};
struct FlashEditText {u32 reserved0,color;u16 id;u16 flags;u8 reservedC[2];u16 height;u8 reserved10[0xC];u16* text;};
struct _DEFINESPRITE {u16 id,frames;u8 data[1];};

static inline void flashResolveBitmap(FlashMenu* menu, FlashBitmap* bitmap, GStexture*& texture) {
    if (menu->header->relocated == 0 && menu->field1E != 0) {
        texture = (GStexture*)((u32)bitmap + (u32)bitmap->texture);
        bitmap->texture = texture;
    } else {
        texture = bitmap->texture;
    }
}

static inline void flashLoadBitmap(FlashMenu* menu, FlashBitmap* bitmap, GStexture* texture, bool load) {
    if (load && GStextureLoad(texture)) {
        u16 id = bitmap->id;
        for (s32 i = 0; i < 30; i++) {
            if (menu->textures[i].id == id) break;
            if (menu->textures[i].id == 0) {
                menu->textures[i].id = id;
                menu->textures[i].texture = texture;
                break;
            }
        }
    }
}

extern "C" {
void msgctrlSetValue(s32,u32);
void GSmsgPrint2(s32,s32,s32,s32,u32);
}
static inline void flashCopyMatrix(FLASHMATRIXF* out, FLASHMATRIXF* in) {
    f32 a=in->m[0],b=in->m[1],c=in->m[2],d=in->m[3],e=in->m[4],f=in->m[5];
    out->m[0]=(f32)a; out->m[1]=(f32)b; out->m[2]=(f32)c; out->m[3]=(f32)d; out->m[4]=(f32)e; out->m[5]=(f32)f;
}
static u8 _drawflag=1;

struct FlashTextStyle {
    u8 flags, reserved1;
    u16 font;
    s16 x, y;
    u16 height, reservedA;
    u32 color;
};
struct FlashGlyph { s32 index, scale; };

extern "C" void vectroGraphSetBlendMode(s32,s32);

GStexture *FlashMenu::GetGStexture(long id) {
    for (s32 i = 0; i < 30; i++) {
        if (textures[i].id == id) {
            return textures[i].texture;
        }
    }
    return 0;
}

FlashMenu::~FlashMenu() {
}

FlashMenu::FlashMenu() {
    field10 = 0;
    field1E = 0;
    field20 = 0;
}

inline void FlashMenu::ResetSpriteDisplay(u32 sprite, u32 depth)
{
    FlashLayer* spriteState = &layers[sprite];
    spriteState->items[depth].frame = 0;
    spriteState->items[depth].depth = 0.0f;
    spriteState->items[depth].field30 = 0;
    spriteState->items[depth].placement = 0;
    spriteState->items[depth].flag = 0;
    flcalcUnitMatrix2(&spriteState->items[depth].matrix);
    flcalcUnitCxform(&spriteState->items[depth].cxform);
}

inline void FlashMenu::ResetDisplays()
{
    s32 i;
    FlashItem* display = items;
    FlashHeader* movieInfo = header;
    s32 j;
    for (i = 0; i < movieInfo->itemCount; i++) {
        display->field30 = 0;
        display->placement = 0;
        display->frame = 0;
        display->depth = 0.0f;
        flcalcUnitCxform(&display->cxform);
        flcalcUnitMatrix2(&display->matrix);
        ++display;
    }

    for (i = 0; i < movieInfo->layerCount; i++) {
        for (j = 0; j < movieInfo->itemCount; j++)
            ResetSpriteDisplay(i, j);
    }
}

inline void FlashMenu::ResetPlacements()
{
    s32 i;
    FlashItem* display = items;
    FlashHeader* movieInfo = header;
    for (i = 0; i < movieInfo->itemCount; i++) {
        display->depth = 0.0f;
        display->field30 = 0;
        display->placement = 0;
        flcalcUnitCxform(&display->cxform);
        ++display;
    }
}

inline void FlashMenu::AdvanceFrame()
{
    u32 frame = playFrame;
    if (!paused) {
        u32 rate = GSgfxVideoGetVsyncRate();
        u32 elapsed = timeGetLastFrameTime();
        if (elapsed >= 10)
            elapsed = 1;
        if (elapsed == 0)
            fps = rate;
        else
            fps = rate / (f32)elapsed;
        frame += elapsed;
        if (frame > endFrame) {
            if (loop) {
                frame = loopFrame;
                ResetPlacements();
            } else {
                frame = endFrame;
            }
        }
        playFrame = frame;
    }
}

void FlashMenu::Draw(tagWINDOW_WORK* window, tagSPRITE_WORK* sprite)
{
    if (memory) {
        GSgfxLayerID layer = (GSgfxLayerID)winSpriteGetLayerID(window, sprite);
        GSgfxLayerSetActive(layer);
        GSgfxLayerFindByID(layer);
        DrawSub(layer, window, sprite);
        AdvanceFrame();
        GSgfxLayerSetActive(7);
    }
}

void FlashMenu::Update()
{
    FlashTag* tag;

    if (!memory)
        return;

    ResetDisplays();

    GSprimSetup2DRender(0);
    GSprimSetBlendMode(1);

    u32 frame = playFrame;
    if (header->frameCount > frame) {
        pos = start;
        frameStart = frame;
        tag = (FlashTag*)((u8*)header + pos);
        field14 = 0;
        while (true) {
            if (ParseTag(tag->type, tag->size, false, false, false))
                break;
            tag = (FlashTag*)((u8*)header + pos);
        }
    }
    field20 = 0;
}

static inline const char* GetTagName(u32 type)
{
    const FlashTagName* entry = _fltagnametable;
    for (;;) {
        if (entry->id == (s32)type) {
            break;
        }
        if (entry->id < 0) {
            break;
        }
        ++entry;
    }
    return entry->name;
}

inline void FlashMenu::ResetPlayback()
{
    FlashHeader* movieInfo = header;
    u16 sprite;
    u16 depth;

    playFrame = 0;
    fps = 0.0f;

    for (depth = 0; depth < movieInfo->itemCount; depth++)
        for (sprite = 0; sprite < movieInfo->layerCount; sprite++)
            items[depth].layerFrames[sprite] = 0;
}

inline void FlashMenu::ParseMovie(FlashTag* tag)
{
    s32 i;
    field14 = 0;
    frameStart = 0;
    field1E = 1;

    for (i = 0; i < 30; i++) {
        textures[i].id = 0;
        textures[i].texture = 0;
    }

    InitDataPointer();
    ResetPlayback();

    while (true) {
        u32 tagID = tag->type;
        u32 tagLength = tag->size;

        GetTagName(tagID);
        if (ParseTag(tagID, tagLength, true, false, true))
            break;
        tag = (FlashTag*)((u8*)header + pos);
    }
}

u32 FlashMenu::Init(void* resource, u32 parameter)
{
    s32 spriteCount;
    FlashHeader* movieInfo = (FlashHeader*)resource;
    FlashHeader* data;
    s32 depthCount;
    GSgfxLayer* layer;
    u16 layerCount;
    s32 i;
    s32 j;
    u16 itemCount;
    s32 frame;

    layer = (GSgfxLayer*)GSgfxLayerFindByID(7);
    field34 = parameter;
    GSprimSetup2DRender(layer);
    GSprimSetBlendMode(1);

    memory = (FlashDataPointer*)GSmemAlloc(sizeof(FlashDataPointer) * 200);

    if (movieInfo->layerCount == 0) {
        movieInfo->layerCount = 40;
        layerCount = 40;
    } else {
        layerCount = movieInfo->layerCount;
    }

    if (movieInfo->itemCount == 0) {
        movieInfo->itemCount = 40;
        itemCount = 40;
    } else {
        itemCount = movieInfo->itemCount;
    }

    spriteCount = layerCount;
    layers = (FlashLayer*)GSmemAlloc((spriteCount * sizeof(FlashLayer) + 31) & ~31);
    for (i = 0; i < layerCount; i++) {
        layers[i].items = 0;
        layers[i].items = new FlashItem[itemCount];
        for (j = 0; j < itemCount; j++) {
            layers[i].items[j].layerFrames = 0;
            layers[i].items[j].layerFrames = new u16[layerCount];
        }
    }

    depthCount = itemCount;
    items = (FlashItem*)GSmemAlloc((depthCount * sizeof(FlashItem) + 31) & ~31);
    for (j = 0; j < itemCount; j++) {
        items[j].layerFrames = 0;
        items[j].layerFrames = new u16[layerCount];
    }

    labels = 0;
    pos = sizeof(FlashHeader);
    frameStart = 0;
    field1E = 0;

    for (i = 0; i < spriteCount; i++)
        SetSpriteFrameCount(i, 0);

    start = pos;
    header = movieInfo;
    data = header;
    ParseMovie((FlashTag*)((u8*)data + pos));

    if (field1E && data->relocated == 0)
        data->relocated = (u32)header;

    frame = frameStart;
    loopFrame = 0;
    endFrame = frame - 1;
    loop = 0;
    paused = 0;
    totalFrames = frame;
    return frame;
}

void FlashMenu::Release() {
    struct {FlashHeader* value;} headerRef;headerRef.value=header;
    FLASH_FREE(memory)
    u16 i;
    u16 j;
    for (i = 0; i < headerRef.value->layerCount; i++) {
        if (layers[i].items != 0) {
            for (j = 0; j < headerRef.value->itemCount; j++) {
                if (layers[i].items[j].layerFrames != 0) {
                    delete[] layers[i].items[j].layerFrames;
                    layers[i].items[j].layerFrames = 0;
                }
            }
            delete[] (u8 *)layers[i].items;
            layers[i].items = 0;
        }
    }
    FLASH_FREE(layers)
    for (i = 0; i < headerRef.value->itemCount; i++) {
        if (items[i].layerFrames != 0) {
            delete[] items[i].layerFrames;
            items[i].layerFrames = 0;
        }
    }
    FLASH_FREE(items)
    FlashMenuLabel *label = labels;
    do {
        FlashMenuLabel *cur = label;
        if (label != 0) {
            label = label->next;
            delete cur;
        }
    } while (label != 0);
}

void FlashMenu::InitDataPointer()
{
    FlashDataPointer* definition = memory;
    FlashItem* display = items;
    FlashHeader* movieInfo = header;
    s32 i;

    for (i = 0; i < 200; i++) {
        definition->type = 0;
        definition->data = 0;
        ++definition;
    }

    for (i = 0; i < movieInfo->itemCount; i++) {
        display->field30 = 0;
        display->placement = 0;
        display->frame = 0;
        display->depth = 0.0f;
        display->flag = 0;
        flcalcUnitCxform(&display->cxform);
        flcalcUnitMatrix2(&display->matrix);
        ++display;
    }

    for (s32 sprite = 0; sprite < movieInfo->layerCount; sprite++) {
        for (s32 depth = 0; depth < movieInfo->itemCount; depth++)
            ResetSpriteDisplay(sprite, depth);
    }
}

void FlashMenu::DrawText(_DEFINETEXT* text, FLASHMATRIXF* parent, FLASHMATRIXF* matrix, FLASHCXFORM* color, u8 flags) {
    u16 fontId;
    s16 x, y;
    FLASHMATRIXF local;
    FLASHMATRIXF combined;
    FLASHCXFORM glyphColor;
    GSvec2 scale, translation;
    _DEFINEFONT2* font;
    FlashGlyph* glyph;
    s32 advance;
    u16 height;
    TextRecord* record;
    TextGlyphs* glyphs;
    u32 currentColor;
    s32 offset;
    s32 glyphScale;
    s32 i;

    record = (TextRecord*)text->records;
    fontId = 0;
    x = 0;
    y = 0;
    height = 0;
    currentColor = 0;
    offset = 0;
    flcalcMatrixCopy(&local, matrix);
    for (;;) {
        switch (record->type) {
        case 0:
            break;
        case 1: {
            FlashTextStyle* style = (FlashTextStyle*)record->data;
            u8 styleFlags = style->flags;
            s32 changeFont = styleFlags & 8;
            if (changeFont) fontId = style->font;
            if (styleFlags & 4) currentColor = style->color;
            if (styleFlags & 1) {
                x = style->x;
                x /= 20;
            }
            if (styleFlags & 2) {
                y = style->y;
                y /= 20;
            }
            if (changeFont) {
                height = style->height;
                height /= 20;
            }
            break;
        }
        case 2: {
            glyphs = (TextGlyphs*)record->data;
            font = (_DEFINEFONT2*)memory[fontId].data;
            FlashGlyph* entries = (FlashGlyph*)glyphs->data;
            if (!font) break;
            glyph = entries;
            advance = height;
            for (i = 0; i < glyphs->count; ++glyph, ++i) {
                flcalcCreateCxform(&glyphColor, currentColor);
                flcalcMulCxform(&glyphColor, &glyphColor, color);
                glyphScale = glyph->scale;
                flcalcMatrixCopy(&local, matrix);
                if (parent) flcalcMatrixCopy(&combined, parent);
                else flcalcUnitMatrix(&combined);
                scale.x = scale.y = (f32)glyphScale / 1024.0f;
                flcalcMatrixScale(&local, &local, &scale);
                translation.x = x;
                translation.y = y;
                flcalcMatrixTranslate(&local, &local, &translation);
                local.m[4] += offset;
                offset += advance;
                _DEFINESHAPE* shape = ((_DEFINESHAPE**)font->shapes)[glyph->index];
                if (shape->records->next) {
                    vectorGraph(field34, &shape->fills, &shape->lines, shape->records, &combined, &local, &glyphColor, flags);
                }
            }
            break;
        }
        default:
            break;
        }
        TextRecord* next = (TextRecord*)record->next;
        if (!next) return;
        record = next;
    }
}

void FlashMenu::DrawSprite(_DEFINESPRITE* sprite,FLASHMATRIXF* parent,FLASHCXFORM* parentColor,u16 outerItem,u8 flags) {
    u16 parentItem=outerItem;
    FLASHCXFORM combinedColor;
    FLASHMATRIXF combined,local;
    _DEFINESHAPE drawShape;
    FLASHMATRIXF textMatrix;
    s32 offset;
    FlashItem* item;
    u32 i;
    u16 height;
    s32 color;
    struct {
        s32 fill;
        FlashMorphFillStyle* source;
        _DEFINEMORPHSHAPE* morph;
        s32 stop;
        u8* gradient;
        FlashDataPointer* entry;
        u8* input;
        u8* output;
        s32 inputOffset;
        s32 outputOffset;
    } cursor;

    cursor.fill = 0;
    cursor.source = 0;
    cursor.morph = 0;
    cursor.stop = 0;
    cursor.gradient = 0;
    cursor.entry = 0;
    cursor.input = 0;
    cursor.output = 0;
    cursor.inputOffset = 0;
    cursor.outputOffset = 0;

    FlashHeader* hdr=header;
    s32 inherited=flags;
    i = 0;
    offset = 0;
    for (; i < hdr->itemCount; offset += sizeof(FlashItem), ++i) {
        item = (FlashItem*)((u8*)layers[sprite->id].items+offset);
        if(item->placement != 0) {
            cursor.entry = &memory[item->frame];
            flcalcConvFlashMatrix(&local,&item->matrix);
            field10=i;
            f32 ratio=((FlashItem*)((u8*)layers[sprite->id].items+offset))->depth;
            flcalcMulMatrixf(&combined,&local,parent);
            flcalcMulCxform(&combinedColor,&item->cxform,parentColor);
            item->flag = inherited | (item->flag | item->placement->flags);
            if(cursor.entry->type&1) {
                u8 drawFlags = item->flag;
                cursor.morph = (_DEFINEMORPHSHAPE*)cursor.entry->data;
                memset(&drawShape, 0, sizeof(drawShape));
                drawShape.fills.count = cursor.morph->reserved18;
                drawShape.fills.styles = (VecFillStyle*)cursor.morph->start;
                drawShape.lines.count = cursor.morph->reserved20;
                drawShape.lines.styles = cursor.morph->end;
                cursor.fill = 0;
                cursor.inputOffset = 0;
                cursor.outputOffset = 0;
                for (; cursor.fill < (s32)cursor.morph->fillCount;
                     cursor.inputOffset += sizeof(FlashMorphFillStyle), cursor.outputOffset += sizeof(VecFillStyle), ++cursor.fill) {
                    cursor.source = (FlashMorphFillStyle*)((u8*)cursor.morph->fills + cursor.inputOffset);
                    if (cursor.source->flags == 0) {
                        ((VecFillStyle*)((u8*)drawShape.fills.styles + cursor.outputOffset))->color =
                            flcalcBlendColor(cursor.source->colorA, cursor.source->colorB, ratio);
                    } else if (cursor.source->flags & 16) {
                        cursor.gradient = &cursor.source->count;
                        cursor.input = (u8*)cursor.source + 0x3C;
                        cursor.output = (u8*)&((VecFillStyle*)((u8*)drawShape.fills.styles + cursor.outputOffset))->gradient;
                        for (cursor.stop = 0; cursor.stop < *cursor.gradient;
                             cursor.input += sizeof(FlashMorphGradientEntry), cursor.output += sizeof(VecGradientStop), ++cursor.stop) {
                            FlashMorphGradientEntry* from = (FlashMorphGradientEntry*)(cursor.input + 4);
                            VecGradientStop* to = (VecGradientStop*)(cursor.output + 4);
                            to->ratio = flcalcBlend(from->ratioA, from->ratioB, ratio);
                            to->color = flcalcBlendColor(from->colorA, from->colorB, ratio);
                        }
                        s32* matrix = ((VecFillStyle*)((u8*)drawShape.fills.styles + cursor.outputOffset))->matrix.m;
                        matrix[0]=flcalcBlend(cursor.source->matrixA[0],cursor.source->matrixB[0],ratio);
                        matrix[1]=flcalcBlend(cursor.source->matrixA[1],cursor.source->matrixB[1],ratio);
                        matrix[2]=flcalcBlend(cursor.source->matrixA[2],cursor.source->matrixB[2],ratio);
                        matrix[3]=flcalcBlend(cursor.source->matrixA[3],cursor.source->matrixB[3],ratio);
                        matrix[4]=flcalcBlend(cursor.source->matrixA[4],cursor.source->matrixB[4],ratio);
                        matrix[5]=flcalcBlend(cursor.source->matrixA[5],cursor.source->matrixB[5],ratio);
                    }
                }
                BlendShapeRecord(cursor.morph->shapes[2]->records,cursor.morph->shapes[0]->records,cursor.morph->shapes[1]->records,ratio);
                vectorGraph(field34,&drawShape.fills,&drawShape.lines,cursor.morph->shapes[2]->records,parent,&local,&combinedColor,drawFlags);
            }
            if(cursor.entry->type&4) {
                if (cursor.entry->data != sprite) {
                    _DEFINESPRITE* child = (_DEFINESPRITE*)cursor.entry->data;
                    u32 frame=playFrame;
                    if(header->frameCount>frame) {
                        pos=start;frameStart=frame;
                        FlashTag* tag=(FlashTag*)((u8*)header+pos);
                        field14=0;
                        for(;;) {
                            if(ParseTag(tag->type,tag->size,false,false,false)) break;
                            tag=(FlashTag*)((u8*)header+pos);
                        }
                    }
                    FlashItem* current=(FlashItem*)((u8*)layers[sprite->id].items+offset);
                    flcalcConvFlashMatrix(&local,&current->matrix);
                    flcalcMulMatrixf(&combined,&local,parent);
                    flcalcMulCxform(&combinedColor,&current->cxform,parentColor);
                    DrawSprite(child,&combined,&combinedColor,i,item->flag);
                }
            }
            if(cursor.entry->type&2) {
                u8 shapeFlags=item->flag;
                _DEFINESHAPE* shape=(_DEFINESHAPE*)cursor.entry->data;
                if(_drawflag) vectorGraph(field34,&shape->fills,&shape->lines,shape->records,parent,&local,&combinedColor,shapeFlags);
                field20++;
            }
            if(cursor.entry->type&0x10) {
                FlashEditText* text=(FlashEditText*)cursor.entry->data;
                if(text->text) {
                    color = text->color;
                    height = text->height / 20;
                    if(parent) flcalcMulMatrixf(&textMatrix,&local,parent);
                    else flashCopyMatrix(&textMatrix,&local);
                    msgctrlSetValue(0x37,(u32)text->text);
                    switch(height) {
                    case 13:GSmsgPrint2(7,(s32)textMatrix.m[4],(s32)textMatrix.m[5],color,0x4278);break;
                    case 22:GSmsgPrint2(7,(s32)textMatrix.m[4],(s32)textMatrix.m[5],color,0x4275);break;
                    default:case 18:GSmsgPrint2(7,(s32)textMatrix.m[4],(s32)textMatrix.m[5],color,0x4276);break;
                    }
                }
            }
            if(cursor.entry->type&0x20) DrawText((_DEFINETEXT*)cursor.entry->data,parent,&local,parentColor,item->flag);
        }
    }

    struct {
        u16 frame;
        u32 i;
        FlashHeader* hdr;
        s32 offset;
    } reset;
    u16 id = sprite->id;
    u16 elapsed;
    u16 frameCount = layers[id].reserved0;
    if (paused == 0 && frameCount != 0) {
        reset.frame = items[parentItem].layerFrames[id];
        elapsed = timeGetLastFrameTime();
        GSgfxVideoGetVsyncRate();
        reset.frame += elapsed;
        if (reset.frame >= frameCount) {
            reset.frame = 0;
            reset.i = 0;
            reset.hdr = header;
            FlashLayer* layer = &layers[id];
            reset.offset = 0;
            for (; reset.i < reset.hdr->itemCount; reset.offset += sizeof(FlashItem), ++reset.i) {
                ((FlashItem*)((u8*)layer->items + reset.offset))->depth = 0.0f;
                ((FlashItem*)((u8*)layer->items + reset.offset))->field30 = 0;
                ((FlashItem*)((u8*)layer->items + reset.offset))->placement = 0;
                flcalcUnitCxform(&((FlashItem*)((u8*)layer->items + reset.offset))->cxform);
            }
        }
        items[parentItem].layerFrames[id] = reset.frame;
    }
}

void FlashMenu::DrawSub(GSgfxLayerID, tagWINDOW_WORK*, tagSPRITE_WORK* sprite) {
    FLASHMATRIXF local;
    _DEFINESHAPE drawShape;
    FLASHMATRIXF textMatrix;
    s32 offset;
    u32 i;
    u16 height;
    s32 color;
    struct {
        s32 fill;
        FlashMorphFillStyle* source;
        _DEFINEMORPHSHAPE* morph;
        u8 drawFlags;
        s32 stop;
        u8* gradient;
        FlashItem* item;
        FlashDataPointer* entry;
        FLASHCXFORM* colorTransform;
        u8* input;
        u8* output;
        s32 inputOffset;
        s32 outputOffset;
    } cursor;

    cursor.fill = 0;
    cursor.source = 0;
    cursor.morph = 0;
    cursor.drawFlags = 0;
    cursor.stop = 0;
    cursor.gradient = 0;
    cursor.item = 0;
    cursor.entry = 0;
    cursor.colorTransform = 0;
    cursor.input = 0;
    cursor.output = 0;
    cursor.inputOffset = 0;
    cursor.outputOffset = 0;

    FlashHeader* hdr = header;
    vectroGraphSetBlendMode(4,5);
    i = 0;
    offset = 0;
    for (; i < hdr->itemCount; offset += sizeof(FlashItem), ++i) {
        cursor.item = (FlashItem*)((u8*)items + offset);
        if (cursor.item->placement != 0) {
            field10 = i;
            FlashItem* active = (FlashItem*)((u8*)items + offset);
            cursor.colorTransform = &active->cxform;
            cursor.entry = &memory[(u16)active->frame];
            flcalcConvFlashMatrix(&local, &active->matrix);
            cursor.item->flag = (u8)(cursor.item->flag | cursor.item->placement->flags);
            local.m[4] += *(s16*)((u8*)sprite + 0x50);
            local.m[5] += *(s16*)((u8*)sprite + 0x52);
            if (cursor.item->flag & 0x40) vectroGraphSetBlendMode(2,5);
            if (cursor.entry->type & 1) {
                cursor.drawFlags = cursor.item->flag;
                f32 ratio = ((FlashItem*)((u8*)items + offset))->depth;
                cursor.morph = (_DEFINEMORPHSHAPE*)cursor.entry->data;
                memset(&drawShape, 0, sizeof(drawShape));
                drawShape.fills.count = cursor.morph->reserved18;
                drawShape.fills.styles = (VecFillStyle*)cursor.morph->start;
                drawShape.lines.count = cursor.morph->reserved20;
                drawShape.lines.styles = cursor.morph->end;
                cursor.fill = 0;
                cursor.inputOffset = 0;
                cursor.outputOffset = 0;
                for (; cursor.fill < (s32)cursor.morph->fillCount;
                     cursor.inputOffset += sizeof(FlashMorphFillStyle), cursor.outputOffset += sizeof(VecFillStyle), ++cursor.fill) {
                    cursor.source = (FlashMorphFillStyle*)((u8*)cursor.morph->fills + cursor.inputOffset);
                    if (cursor.source->flags == 0) {
                        ((VecFillStyle*)((u8*)drawShape.fills.styles + cursor.outputOffset))->color =
                            flcalcBlendColor(cursor.source->colorA, cursor.source->colorB, ratio);
                    } else if (cursor.source->flags & 16) {
                        cursor.gradient = &cursor.source->count;
                        cursor.input = (u8*)cursor.source + 0x3C;
                        cursor.output = (u8*)&((VecFillStyle*)((u8*)drawShape.fills.styles + cursor.outputOffset))->gradient;
                        for (cursor.stop = 0; cursor.stop < *cursor.gradient;
                             cursor.input += sizeof(FlashMorphGradientEntry), cursor.output += sizeof(VecGradientStop), ++cursor.stop) {
                            FlashMorphGradientEntry* from = (FlashMorphGradientEntry*)(cursor.input + 4);
                            VecGradientStop* to = (VecGradientStop*)(cursor.output + 4);
                            to->ratio = flcalcBlend(from->ratioA, from->ratioB, ratio);
                            to->color = flcalcBlendColor(from->colorA, from->colorB, ratio);
                        }
                        s32* matrix = ((VecFillStyle*)((u8*)drawShape.fills.styles + cursor.outputOffset))->matrix.m;
                        matrix[0]=flcalcBlend(cursor.source->matrixA[0],cursor.source->matrixB[0],ratio);
                        matrix[1]=flcalcBlend(cursor.source->matrixA[1],cursor.source->matrixB[1],ratio);
                        matrix[2]=flcalcBlend(cursor.source->matrixA[2],cursor.source->matrixB[2],ratio);
                        matrix[3]=flcalcBlend(cursor.source->matrixA[3],cursor.source->matrixB[3],ratio);
                        matrix[4]=flcalcBlend(cursor.source->matrixA[4],cursor.source->matrixB[4],ratio);
                        matrix[5]=flcalcBlend(cursor.source->matrixA[5],cursor.source->matrixB[5],ratio);
                    }
                }
                BlendShapeRecord(cursor.morph->shapes[2]->records,cursor.morph->shapes[0]->records,cursor.morph->shapes[1]->records,ratio);
                vectorGraph(field34,&drawShape.fills,&drawShape.lines,cursor.morph->shapes[2]->records,0,&local,cursor.colorTransform,cursor.drawFlags);
            }

            if (cursor.entry->type & 4) {
                _DEFINESPRITE* child = (_DEFINESPRITE*)cursor.entry->data;
                u32 frame = playFrame;
                if (header->frameCount > frame) {
                    pos = start; frameStart = frame;
                    FlashTag* tag = (FlashTag*)((u8*)header + pos);
                    field14 = 0;
                    for (;;) {
                        if (ParseTag(tag->type, tag->size, false, false, false)) break;
                        tag = (FlashTag*)((u8*)header + pos);
                    }
                }
                DrawSprite(child, &local, cursor.colorTransform, i, cursor.item->flag);
            }
            if (cursor.entry->type & 2) {
                u8 shapeFlags = cursor.item->flag;
                _DEFINESHAPE* shape = (_DEFINESHAPE*)cursor.entry->data;
                if (_drawflag) vectorGraph(field34, &shape->fills, &shape->lines, shape->records, 0, &local, cursor.colorTransform, shapeFlags);
                field20++;
            }
            if (cursor.entry->type & 0x10) {
                FlashEditText* text = (FlashEditText*)cursor.entry->data;
                if (text->text) {
                    for (s32 component = 0; component < 6; ++component) textMatrix.m[component] = local.m[component];
                    color = text->color;
                    height = text->height / 20;
                    msgctrlSetValue(0x37, (u32)text->text);
                    switch (height) {
                    case 13: GSmsgPrint2(7, (s32)textMatrix.m[4], (s32)textMatrix.m[5], color, 0x4278); break;
                    case 22: GSmsgPrint2(7, (s32)textMatrix.m[4], (s32)textMatrix.m[5], color, 0x4275); break;
                    default: case 18: GSmsgPrint2(7, (s32)textMatrix.m[4], (s32)textMatrix.m[5], color, 0x4276); break;
                    }
                }
            }
            if (cursor.entry->type & 0x20) DrawText((_DEFINETEXT*)cursor.entry->data, 0, &local, cursor.colorTransform, cursor.item->flag);
        }
    }
}

static inline void flashParseEditText(FlashMenu* menu, FlashEditText* text) {
    struct {
        u16 id, flags;
    } info;
    info.id = text->id;
    info.flags = text->flags;
    menu->memory[info.id].type = 0x10;
    menu->memory[info.id].data = text;
    if (info.flags & 0x80) {
        u16* string;
        if (menu->header->relocated == 0 && menu->field1E != 0) {
            string = (u16*)((u32)text + (u32)text->text);
            text->text = string;
        } else {
            string = text->text;
        }
        for (;;) {
            if (*string == 0) break;
            string++;
        }
    }
}

static inline void flashParseSprite(FlashMenu* menu, _DEFINESPRITE* sprite) {
    u32 index = sprite->id;
    menu->memory[index].type = 4;
    menu->memory[index].data = sprite;
    menu->field14++;
    menu->activeLayer = sprite->id;
    menu->layers[menu->activeLayer].reserved0 = sprite->frames;
}

#pragma push
#pragma opt_lifetimes off
u8 FlashMenu::ParseTag(unsigned long type,unsigned long size,bool advance,bool,bool load) {
    char** label;
    FlashBitmap* bitmap;
    u8 end=0;
    if(type!=0) pos+=8;
    switch(type) {
    case 0:
        activeFrame=0;
        if((s32)--field14<0) end=1;else pos+=8;
        break;
    case 1:{
        u32 frame=*(u32*)((u8*)header+pos);
        if(load && (s32)field14==0) frameStart++;
        u16 current=frame;
        if((s32)field14!=0) activeFrame=current;
        else if(!advance && current>(u16)playFrame) end=1;
        break;
    }
    case 2:{_DEFINESHAPE* shape=(_DEFINESHAPE*)((u8*)header+pos);if(load) ParseDefineShapeSub(shape);break;}
    case 11:{
        _DEFINETEXT* text=(_DEFINETEXT*)((u8*)header+pos);
        u32 index=*(u16*)text;
        memory[index].type=0x20;
        memory[index].data=text;
        ParaseTextRecord(text);break;
    }
    case 12:{
        FlashAction** root=(FlashAction**)((u8*)header+pos);
        FlashAction* action;
        if(header->relocated==0 && field1E!=0) {action=(FlashAction*)((u32)root+(u32)*root);*root=action;}
        else action=*root;
        for(;;) {
            if(!action) break;
            if(action->data && header->relocated==0 && field1E!=0) action->data=(void*)((u32)root+(u32)action->data);
            u32 next=(u32)action->next;
            if(next) {
                FlashAction* n;
                if(header->relocated==0 && field1E!=0) {n=(FlashAction*)((u32)root+next);action->next=n;}
                else n=(FlashAction*)((u32*)action)[2];
                action=n;
            } else action=(FlashAction*)next;
        }
        break;
    }
    case 20:{
        bitmap = (FlashBitmap*)((u8*)header + ((pos + 31) & ~31));
        if (load) {
            GStexture* texture;
            flashResolveBitmap(this, bitmap, texture);
            flashLoadBitmap(this, bitmap, texture, load);
        }
        break;
    }
    case 22:{_DEFINESHAPE* shape=(_DEFINESHAPE*)((u8*)header+pos);if(load) ParseDefineShapeSub(shape);break;}
    case 26:ParsePlaceObject2(load);break;
    case 28:flashPlaceReference(this,*(u16*)((u8*)header+pos),0);break;
    case 32:{_DEFINESHAPE* shape=(_DEFINESHAPE*)((u8*)header+pos);if(load) ParseDefineShapeSub(shape);break;}
    case 33:{
        _DEFINETEXT* text=(_DEFINETEXT*)((u8*)header+pos);
        u32 index=*(u16*)text;
        memory[index].type=0x20;
        memory[index].data=text;
        ParaseTextRecord(text);break;
    }
    case 36:{
        bitmap = (FlashBitmap*)((u8*)header + ((pos + 31) & ~31));
        if (load) {
            GStexture* texture;
            flashResolveBitmap(this, bitmap, texture);
            flashLoadBitmap(this, bitmap, texture, load);
        }
        break;
    }
    case 37:{
        flashParseEditText(this, (FlashEditText*)((u8*)header+pos));
        break;
    }
    case 39:{
        flashParseSprite(this, (_DEFINESPRITE*)((u8*)header+pos));
        break;
    }
    case 43:{
        label = (char**)((u8*)header + pos);
        if (header->relocated == 0 && field1E != 0) *label = (char*)((u32)label + (u32)*label);
        if(load) {
            FlashMenuLabel* current=labels;
            if(current) {
                for(;;) {
                    if(current->next==0) {
                        current->next=new FlashMenuLabel;
                        FlashMenuLabel* added = current->next;
                        added->frame = frameStart;
                        added->name = *label;
                        break;
                    }
                    current=current->next;
                }
            } else {
                labels=new FlashMenuLabel;
                labels->frame=frameStart;
                labels->name=*label;
            }
        }
        break;
    }
    case 48:ParseDefineFont2Sub((_DEFINEFONT2*)((u8*)header+pos));break;
    case 46:ParseDefineMorphShapeSub((_DEFINEMORPHSHAPE*)((u8*)header+pos));break;
    }
    pos+=size;
    return end;
}
#pragma pop

void FlashMenu::ParsePlaceObject2(bool) {
    ParsePlaceObject2Sub((_PLACEOBJECT2 *)((u32)header + pos));
}

u16 FlashMenu::GetFrameFromLabel(char *name) {
    if (labels != 0) {
        FlashMenuLabel *label = labels;
        for (;;) {
            if (label == 0) {
                break;
            }
            if (strcmp(name, label->name) == 0) {
                return label->frame;
            }
            label = label->next;
        }
    }
    return 0;
}

void FlashMenu::ParaseTextRecord(_DEFINETEXT *text) {
    TextRecord *rec;
    u32 v;
    if (header->relocated == 0 && field1E != 0) {
        v = (u32)text + text->records;
        text->records = v;
    } else {
        v = text->records;
    }
    rec = (TextRecord *)v;
    for (;;) {
        switch (rec->type) {
        case 0:
            break;
        case 1:
            if (header->relocated == 0 && field1E != 0) {
                rec->data = (u32)text + rec->data;
            }
            break;
        case 2: {
            TextGlyphs *glyphs;
            s32 i;
            if (header->relocated == 0 && field1E != 0) {
                glyphs = (TextGlyphs *)((u32)text + rec->data);
                rec->data = (u32)glyphs;
            } else {
                glyphs = (TextGlyphs *)rec->data;
            }
            if (header->relocated == 0 && field1E != 0) {
                glyphs->data = (u32)text + glyphs->data;
            }
            for (i = 0; i < glyphs->count; i++) {
            }
            break;
        }
        }
        u32 n = rec->next;
        if (n == 0) {
            return;
        }
        u32 w;
        if (header->relocated == 0 && field1E != 0) {
            w = (u32)text + n;
            rec->next = w;
        } else {
            // volatile forces the reload the original emitted instead of reusing 'n'.
            w = *(volatile u32 *)&rec->next;
        }
        rec = (TextRecord *)w;
    }
}

void FlashMenu::ParseDefineFont2Sub(_DEFINEFONT2 *font) {
    u16 id = font->id;
    u16 count = font->glyphCount;
    s32 i;
    u32 *shape;
    memory[id].type = 8;
    memory[id].data = font;
    if (count != 0) {
        if (font->field14 != 0) {
            for (i = 0; i < count; i++) {
            }
        }
        if (header->relocated == 0 && field1E != 0) {
            shape = (u32 *)((u32)font + font->shapes);
            font->shapes = (u32)shape;
        } else {
            shape = (u32 *)font->shapes;
        }
        for (s32 j = 0; j < count; shape++, j++) {
            u32 v;
            if (header->relocated == 0 && field1E != 0) {
                v = (u32)font + *shape;
                *shape = v;
            } else {
                v = *shape;
            }
            ParseDefineShapeSub((_DEFINESHAPE *)v);
        }
        u32 f10 = font->field10;
        if (f10 != 0) {
            if (header->relocated == 0 && field1E != 0) {
                font->field10 = (u32)font + f10;
            }
            for (i = 0; i < count; i++) {
            }
        }
    }
}

void FlashMenu::ParseDefineMorphShapeSub(_DEFINEMORPHSHAPE* morph) {
    struct {s32 index,count;} counters;
    u32 lines;
    s32 offset;
    s32 i;
    if(morph->fillCount) {
        i=0;
        offset=0;
        for(;i<(s32)morph->fillCount;i++) {
            FlashMorphFillStyle* fills;
            if(header->relocated==0 && field1E!=0) {fills=(FlashMorphFillStyle*)((u32)morph+(u32)morph->fills);morph->fills=fills;}
            else fills=morph->fills;
            FlashMorphFillStyle* fill=(FlashMorphFillStyle*)((u8*)fills+offset);
            if(fill->flags&0x10) {
                counters.count=fill->count;
                for(counters.index=0;counters.index<counters.count;counters.index++) {}
            }
            offset+=0xD4;
        }
    }
    if(header->relocated==0 && field1E!=0) morph->lines=(void*)((u32)morph+(u32)morph->lines);
    lines=morph->lineCount;
    if(lines) for(s32 i=0;i<(s32)lines;i++) {}
    if(header->relocated==0 && field1E!=0) morph->start=(void*)((u32)morph+(u32)morph->start);
    if(header->relocated==0 && field1E!=0) morph->end=(void*)((u32)morph+(u32)morph->end);
    _DEFINESHAPE* shape;
    if(header->relocated==0 && field1E!=0) {shape=(_DEFINESHAPE*)((u32)morph+(u32)morph->shapes[0]);morph->shapes[0]=shape;}else shape=morph->shapes[0];
    ParseDefineShapeSub(shape);
    if(header->relocated==0 && field1E!=0) {shape=(_DEFINESHAPE*)((u32)morph+(u32)morph->shapes[1]);morph->shapes[1]=shape;}else shape=morph->shapes[1];
    ParseDefineShapeSub(shape);
    if(header->relocated==0 && field1E!=0) {shape=(_DEFINESHAPE*)((u32)morph+(u32)morph->shapes[2]);morph->shapes[2]=shape;}else shape=morph->shapes[2];
    ParseDefineShapeSub(shape);
    u32 index=morph->id;
    memory[index].type=1;
    memory[index].data=morph;
}

void FlashMenu::ParsePlaceObject2Sub(_PLACEOBJECT2* object) {
    u8 flags=object->flags;
    flashPlaceReference(this,object->depth,object);
    if(flags&2) flashPlaceCharacter(this,object->depth,object->character);
    if(flags&4) flashPlaceMatrix(this,&object->matrix,object->depth);
    if(flags&8) flashPlaceColor(this,&object->cxform,object->depth);
    if(flags&16) flashPlaceRatio(this,object->depth,object->ratio);
    if((flags&32) && header->relocated==0 && field1E!=0) object->name=(u32)object+object->name;
}

void FlashMenu::ParseDefineShapeSub(_DEFINESHAPE* shape) {
    s32 gradient;
    s32 stopCount;
    VecFillStyle* fill;
    s32 fillCount;
    s32 fillIndex;
    VecFillStyle* fills;

    fillCount = shape->fills.count;
    if (header->relocated == 0 && field1E != 0) {
        fills = (VecFillStyle*)((u32)shape + (u32)shape->fills.styles);
        shape->fills.styles = fills;
    } else {
        fills = shape->fills.styles;
    }
    fill = fills;
    gradient = fills->type & 0x10;
    for (fillIndex = 0; fillIndex < fillCount; ++fill, ++fillIndex) {
        if (gradient) {
            stopCount = fill->gradient.count;
            for (s32 j = 0; j < stopCount; ++j) {}
        }
    }
    s32 lineCount=shape->lines.count;
    if(header->relocated==0 && field1E!=0) shape->lines.styles=(void*)((u32)shape+(u32)shape->lines.styles);
    for(s32 i=0;i<lineCount;i++) {}
    _SHAPERECORD* record;
    if(header->relocated==0 && field1E!=0) {record=(_SHAPERECORD*)((u32)shape+(u32)shape->records);shape->records=record;}
    else record=shape->records;
    u32 id=shape->id;
    memory[id].type=2;
    memory[id].data=shape;
    for(;;) {
        if(record->next==0) return;
        switch(record->type) {
        case 0:break;
        case 1:{
            VecStyleChange* change;
            if (header->relocated == 0 && field1E != 0) {
                change = (VecStyleChange*)((u32)shape + (u32)record->data);
                record->data = change;
            } else {
                change = (VecStyleChange*)record->data;
            }
            if (change->flags & 0x10) {
                s32 fillsRemaining = change->fills.count;
                if (header->relocated == 0 && field1E != 0)
                    change->fills.styles = (VecFillStyle*)((u32)shape + (u32)change->fills.styles);
                fill = change->fills.styles;
                for (s32 remaining = fillsRemaining; remaining > 0; --remaining) {
                    ++fill;
                }
                s32 count = change->lines.count;
                if (header->relocated == 0 && field1E != 0)
                    change->lines.styles = (void*)((u32)shape + (u32)change->lines.styles);
                for (s32 i = 0; i < count; i++) {}
            }
            break;
        }
        case 2:{
            SRecordLine* line;
            if(header->relocated==0 && field1E!=0) {line=(SRecordLine*)((u32)shape+(u32)record->data);record->data=line;}
            else line=(SRecordLine*)record->data;
            { s32 x=line->x; s32 y=line->y; if(x!=0 && y==0) record=(_SHAPERECORD*)(void*)record; }
            break;
        }
        case 3:
            if(header->relocated==0 && field1E!=0) record->data=(void*)((u32)shape+(u32)record->data);
            break;
        }
        _SHAPERECORD* next;
        if(header->relocated==0 && field1E!=0) {next=(_SHAPERECORD*)((u32)shape+(u32)record->next);record->next=next;}
        else next=record->next;
        record=next;
    }
}

void FlashMenu::BlendShapeRecord(_SHAPERECORD *dst, _SHAPERECORD *a, _SHAPERECORD *b, f32 t) {
    u8 more = 1;
    u8 hold = 0;
    do {
        switch (a->type) {
        case 0:
            more = 0;
            break;
        case 1: {
            VecStyleChange *sa = (VecStyleChange*)a->data;
            VecStyleChange *sb = (VecStyleChange*)b->data;
            VecStyleChange *sd = (VecStyleChange*)dst->data;
            if ((sa->flags & 1) != 0) {
                sd->x = flcalcBlend(sa->x, sb->x, t);
                sd->y = flcalcBlend(sa->y, sb->y, t);
                if (b->type != 1) {
                    hold = 1;
                }
            } else {
                hold = 1;
            }
            break;
        }
        case 2: {
            SRecordLine *sa = (SRecordLine*)a->data;
            SRecordLine *sb = (SRecordLine*)b->data;
            SRecordLine *sd = (SRecordLine*)dst->data;
            sd->x = flcalcBlend(sa->x, sb->x, t);
            sd->y = flcalcBlend(sa->y, sb->y, t);
            break;
        }
        case 3: {
            VecCurve *sa = (VecCurve*)a->data;
            VecCurve *sb = (VecCurve*)b->data;
            VecCurve *sd = (VecCurve*)dst->data;
            sd->controlX = flcalcBlend(sa->controlX, sb->controlX, t);
            sd->controlY = flcalcBlend(sa->controlY, sb->controlY, t);
            sd->endX = flcalcBlend(sa->endX, sb->endX, t);
            sd->endY = flcalcBlend(sa->endY, sb->endY, t);
            break;
        }
        }
        a = a->next;
        dst = dst->next;
        if (hold == 0) {
            b = b->next;
        }
        hold = 0;
        if (a->next == 0) {
            more = 0;
        }
    } while (more != 0);
}

u32 FlashMenu::GetPlayFrame() {
    return playFrame;
}

void FlashMenu::SetPlayFrame(unsigned long frame) {
    playFrame = frame;
}
