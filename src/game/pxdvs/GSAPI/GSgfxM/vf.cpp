#include <game/pxdvs/GSAPI/GSgfxM/vfPrivate.hpp>
#include <dolphin/gx/GXEnum.h>
#include <libc/string.h>
extern "C" {
static GSgfxVF _vfPredefFmt[9] = {
    {0x8001, 1, 0, 7, {
        {9, 1, 4, 0},
        {11, 1, 5, 0},
        {255, 0, 0, 0},
    }, {
        {9, 1},
        {11, 1},
        {255, 0},
    }, {
        {0x0, 0, 0, 255, 0, 0},
    }},
    {0x8001, 1, 0, 7, {
        {9, 1, 3, 0},
        {11, 1, 5, 0},
        {255, 0, 0, 0},
    }, {
        {9, 1},
        {11, 1},
        {255, 0},
    }, {
        {0x0, 0, 0, 255, 0, 0},
    }},
    {0x8001, 1, 0, 7, {
        {9, 0, 4, 0},
        {11, 1, 5, 0},
        {255, 0, 0, 0},
    }, {
        {9, 1},
        {11, 1},
        {255, 0},
    }, {
        {0x0, 0, 0, 255, 0, 0},
    }},
    {0x8001, 1, 0, 7, {
        {9, 0, 3, 0},
        {11, 1, 5, 0},
        {255, 0, 0, 0},
    }, {
        {9, 1},
        {11, 1},
        {255, 0},
    }, {
        {0x0, 0, 0, 255, 0, 0},
    }},
    {0x8001, 0, 1, 7, {
        {9, 1, 4, 0},
        {13, 1, 4, 0},
        {255, 0, 0, 0},
    }, {
        {9, 1},
        {13, 1},
        {255, 0},
    }, {
        {0x0, 0, 0, 255, 0, 0},
    }},
    {0x8001, 1, 1, 7, {
        {9, 1, 4, 0},
        {11, 1, 5, 0},
        {13, 1, 4, 0},
        {255, 0, 0, 0},
    }, {
        {9, 1},
        {11, 1},
        {13, 1},
        {255, 0},
    }, {
        {0x0, 0, 0, 255, 0, 0},
    }},
    {0x8001, 1, 1, 7, {
        {9, 0, 4, 0},
        {11, 1, 5, 0},
        {13, 1, 4, 0},
        {255, 0, 0, 0},
    }, {
        {9, 1},
        {11, 1},
        {13, 1},
        {255, 0},
    }, {
        {0x0, 0, 0, 255, 0, 0},
    }},
    {0x8001, 1, 1, 7, {
        {9, 0, 3, 0},
        {11, 1, 5, 0},
        {13, 1, 4, 0},
        {255, 0, 0, 0},
    }, {
        {9, 1},
        {11, 1},
        {13, 1},
        {255, 0},
    }, {
        {0x0, 0, 0, 255, 0, 0},
    }},
    {0x8001, 0, 1, 7, {
        {9, 0, 3, 0},
        {13, 1, 0, 0},
        {255, 0, 0, 0},
    }, {
        {9, 1},
        {13, 1},
        {255, 0},
    }, {
        {0x0, 0, 0, 255, 0, 0},
    }},
};
static GXAttr _vfElemTable[] = {
    GX_VA_PNMTXIDX,
    GX_VA_TEX0MTXIDX, GX_VA_TEX1MTXIDX, GX_VA_TEX2MTXIDX, GX_VA_TEX3MTXIDX,
    GX_VA_TEX4MTXIDX, GX_VA_TEX5MTXIDX, GX_VA_TEX6MTXIDX, GX_VA_TEX7MTXIDX,
    GX_VA_POS, GX_VA_NRM, GX_VA_NBT, GX_VA_CLR0, GX_VA_CLR1,
    GX_VA_TEX0, GX_VA_TEX1, GX_VA_TEX2, GX_VA_TEX3,
    GX_VA_TEX4, GX_VA_TEX5, GX_VA_TEX6, GX_VA_TEX7, GX_VA_NULL
};
static GSgfxVF _vfLocal;
static u32 _vfAllocIndex;
VFLayer *GSgfxLayerGetLayerList();
void ResetVertexFormat__10GSgfxLayerFP7GSgfxVF(VFLayer *, GSgfxVF *);

enum {
    VF_FORMAT_DIRTY = 2,
    VF_DESCRIPTOR_DIRTY = 4,
    VF_INVALIDATE_VERTEX_CACHE = 8,
    VF_ARRAY_FLUSH = 1
};

static inline VFAttribute *findFormat(GSgfxVF *vf, GXAttr attr)
{
    VFAttribute *fmt;
    for (fmt = vf->formats; fmt->attribute != GX_VA_NULL; fmt++) {
        if (fmt->attribute == attr) {
            return fmt;
        }
    }
    return 0;
}

static inline VFDescriptor *findDescriptor(GSgfxVF *vf, GXAttr attr)
{
    VFDescriptor *desc;
    for (desc = vf->descriptors; desc->attribute != GX_VA_NULL; desc++) {
        if (desc->attribute == attr) {
            return desc;
        }
    }
    return 0;
}

static inline VFArray *findArray(GSgfxVF *vf, GXAttr attr)
{
    VFArray *array;
    for (array = vf->arrays; array->attribute != GX_VA_NULL; array++) {
        if (array->attribute == attr) {
            return array;
        }
    }
    return 0;
}

static inline u32 elementIndex(GXAttr attr)
{
    u32 index;
    for (index = 0; _vfElemTable[index] != GX_VA_NULL; index++) {
        if (attr == _vfElemTable[index]) {
            return index;
        }
    }
    return 0;
}

static inline void recountElements(GSgfxVF *vf)
{
    u8 i;
    u8 j;

    vf->colors = 0;
    vf->textures = 0;
    vf->flags &= ~VF_INVALIDATE_VERTEX_CACHE;

    for (i = 0; i < 2; i++) {
        if (findFormat(vf, (GXAttr)(GX_VA_CLR0 + i)) == 0) {
            break;
        }
        vf->colors++;
    }
    for (i = 0; i < 8; i++) {
        if (findFormat(vf, (GXAttr)(GX_VA_TEX0 + i)) == 0) {
            break;
        }
        vf->textures++;
    }
    for (j = 0; j < GX_VA_MAX_ATTR + 1; j++) {
        if (vf->descriptors[j].attribute == GX_VA_NULL) {
            break;
        }
        if (vf->descriptors[j].type == GX_INDEX8 || vf->descriptors[j].type == GX_INDEX16) {
            vf->flags |= VF_INVALIDATE_VERTEX_CACHE;
            break;
        }
    }
    vf->flags |= VF_FORMAT_DIRTY | VF_DESCRIPTOR_DIRTY;
}

u8 GSgfxVFGetTextureCount(GSgfxVF *format) { return format->textures; }
u8 GSgfxVFGetColorCount(GSgfxVF *format) { return format->colors; }
static inline VFArray *findArrayInsertion(GSgfxVF *vf, GXAttr attr)
{
    u32 index = elementIndex(attr);
    VFArray *prev;
    while (index != 0) {
        index--;
        prev = findArray(vf, _vfElemTable[index]);
        if (prev != 0) {
            return prev + 1;
        }
    }
    return 0;
}

static inline VFArray *insertArray(GSgfxVF *vf, GXAttr attr)
{
    VFArray *insert = findArrayInsertion(vf, attr);
    VFArray *last;

    if (insert == 0) {
        insert = vf->arrays;
    }
    for (last = insert; last->attribute != GX_VA_NULL; last++) {
    }
    for (; last >= insert; last--) {
        last[1].attribute = last[0].attribute;
        last[1].data = last[0].data;
        last[1].stride = last[0].stride;
    }
    return insert;
}

void GSgfxVFSetArray(GSgfxVF *vf, s32 attribute, u32 type, void *base, u32 stride, s32 arrayBytes)
{
    GXAttr attr = (GXAttr)attribute;
    u32 size = (u32)arrayBytes;
    VFArray *array;

    if (base == 0 && size != (u32)-1) {
        if (base == 0) {
            return;
        }
        if (size == 0) {
            return;
        }
    }

    findDescriptor(vf, attr)->type = (GXAttrType)type;

    array = findArray(vf, attr);
    if (array == 0) {
        array = insertArray(vf, attr);
    }

    array->flags = 0;
    array->attribute = attr;
    array->data = base;
    array->stride = stride;
    array->size = size;
    if (((u32)array->data & 0xC0000000) == 0x80000000) {
        array->flags |= VF_ARRAY_FLUSH;
    }
    vf->flags |= VF_DESCRIPTOR_DIRTY | VF_INVALIDATE_VERTEX_CACHE;
}

static inline void removeDescriptor(VFDescriptor *desc)
{
    VFDescriptor *next = desc + 1;
    while (desc->attribute != GX_VA_NULL) {
        *desc++ = *next++;
    }
}

static inline void removeFormat(VFAttribute *fmt)
{
    VFAttribute *next = fmt + 1;
    while (fmt->attribute != GX_VA_NULL) {
        fmt->attribute = next->attribute;
        fmt->count = next->count;
        fmt->component = next->component;
        fmt->fraction = next->fraction;
        next++;
        fmt++;
    }
}

static inline void removeArray(VFArray *array)
{
    VFArray *next = array + 1;
    while (array->attribute != GX_VA_NULL) {
        array->attribute = next->attribute;
        array->data = next->data;
        array->stride = next->stride;
        next++;
        array++;
    }
}

void GSgfxVFRemoveElement(GSgfxVF *vf, GXAttr attr)
{
    u8 removed = FALSE;
    VFDescriptor *desc;
    VFAttribute *fmt;
    VFArray *array;

    desc = findDescriptor(vf, attr);
    if (desc != 0) {
        removeDescriptor(desc);
        removed = TRUE;
    }

    if (attr >= GX_VA_POS || attr < GX_VA_PNMTXIDX) {
        fmt = findFormat(vf, attr);
        if (fmt != 0) {
            removeFormat(fmt);
            removed = TRUE;
        }

        array = findArray(vf, attr);
        if (array != 0) {
            removeArray(array);
            removed = TRUE;
        }
    }

    if (removed == TRUE) {
        recountElements(vf);
    }
}

static inline VFDescriptor *findDescriptorInsertion(GSgfxVF *vf, GXAttr attr)
{
    u32 index = elementIndex(attr);
    VFDescriptor *prev;
    while (index != 0) {
        index--;
        prev = findDescriptor(vf, _vfElemTable[index]);
        if (prev != 0) {
            return prev + 1;
        }
    }
    return 0;
}

static inline VFAttribute *findFormatInsertion(GSgfxVF *vf, GXAttr attr)
{
    u32 index = elementIndex(attr);
    VFAttribute *prev;
    while (index != 0) {
        index--;
        prev = findFormat(vf, _vfElemTable[index]);
        if (prev != 0) {
            return prev + 1;
        }
    }
    return 0;
}

static inline VFDescriptor *insertDescriptor(GSgfxVF *vf, GXAttr attr)
{
    VFDescriptor *insert = findDescriptorInsertion(vf, attr);
    VFDescriptor *last;

    if (insert == 0) {
        insert = vf->descriptors;
    }
    for (last = insert; last->attribute != GX_VA_NULL; last++) {
    }
    for (; last >= insert; last--) {
        last[1] = last[0];
    }
    return insert;
}

static inline VFAttribute *insertFormat(GSgfxVF *vf, GXAttr attr)
{
    VFAttribute *insert = findFormatInsertion(vf, attr);
    VFAttribute *last;

    if (insert == 0) {
        insert = vf->formats;
    }
    for (last = insert; last->attribute != GX_VA_NULL; last++) {
    }
    for (; last >= insert; last--) {
        last[1].attribute = last[0].attribute;
        last[1].count = last[0].count;
        last[1].component = last[0].component;
        last[1].fraction = last[0].fraction;
    }
    return insert;
}

void GSgfxVFSetElement(GSgfxVF *vf, s32 attribute, s32 cnt, s32 compType, u8 shift)
{
    GXAttr attr = (GXAttr)attribute;
    VFDescriptor *desc;
    VFAttribute *fmt;

    GSgfxVFRemoveElement(vf, attr);

    desc = insertDescriptor(vf, attr);
    desc->attribute = attr;
    desc->type = GX_DIRECT;

    if (attr >= GX_VA_POS || attr < GX_VA_PNMTXIDX) {
        fmt = insertFormat(vf, attr);
        fmt->attribute = attr;
        fmt->count = (GXCompCnt)cnt;
        fmt->component = compType;
        fmt->fraction = shift;
    }

    recountElements(vf);
}

u8 GSgfxVFHasElement(GSgfxVF *format, s32 attribute) {
    if (findDescriptor(format, (GXAttr)attribute)) return 1;
    return 0;
}
void GSgfxVFFree(GSgfxVF *format) {
    if (format != &_vfLocal && (format->flags & 1)) {
        format->flags &= ~1;
        for (VFLayer *layer = GSgfxLayerGetLayerList(); layer; layer = layer->next)
            ResetVertexFormat__10GSgfxLayerFP7GSgfxVF(layer, format);
    }
}
u32 GSgfxVFIsUsed(GSgfxVF *format) { return format->flags & 1; }
GSgfxVF *GSgfxVFGetPredef(s32 index) { return &_vfPredefFmt[index]; }
void GSgfxVFCreate(GSgfxVF *format) {
    u32 i;
    u32 index = _vfAllocIndex;
    u32 next;
    if ((next = index + 1) >= 8) next = 0;
    _vfAllocIndex = next;
    format->index = index;
    format->flags |= 1;
    for (i = 0; (s32)i < 27; ++i) format->formats[i].attribute = 255;
    for (i = 0; (s32)i < 27; ++i) format->descriptors[i].attribute = 255;
    for (i = 0; (s32)i < 27; ++i) format->arrays[i].attribute = 255;
    format->flags |= 6;
}
void GSgfxVFInit(GSgfxVF *format) { memset(format, 0, sizeof(*format)); }
GSgfxVF *GSgfxVFBuildTemp(s32 positionCount, s32 positionComponent, u8 normal, s32 normalCount, u8 colors, s32 colorComponent, u8 textures, s32 textureCount, s32 textureComponent) {
    if (normalCount == 2) return 0;
    if (colors > 2) return 0;
    if (textures > 8) return 0;
    if (colorComponent < 0) return 0;
    if (textureComponent > 4) return 0;
    GSgfxVF* format = &_vfLocal;
    format->formats[0].attribute = 9;
    _vfLocal.formats[0].count = positionCount;
    _vfLocal.formats[0].component = positionComponent;
    _vfLocal.formats[0].fraction = 0;
    _vfLocal.descriptors[0].attribute = 9;
    _vfLocal.descriptors[0].type = 1;
    VFAttribute *entry = _vfLocal.formats + 1;
    VFDescriptor *descriptor = _vfLocal.descriptors + 1;
    if (normal == 1) {
        switch (normalCount) {
        case 0: entry->count = 0; entry->attribute = 10; descriptor->attribute = 10; break;
        case 1: entry->count = 1; entry->attribute = 25; descriptor->attribute = 25; break;
        }
        entry->component = 4;
        entry->fraction = 0;
        ++entry;
        descriptor->type = 1;
        ++descriptor;
    }
    s32 i;
    for (i = 0; i < colors; ++i) {
        switch (colorComponent) {
        case 0: case 1: entry->count = 0; break;
        case 2: case 3: case 4: case 5: entry->count = 1; break;
        }
        entry->attribute = i + 11;
        entry->component = colorComponent;
        entry->fraction = 0;
        ++entry;
        descriptor->attribute = i + 11;
        descriptor->type = 1;
        ++descriptor;
    }
    for (i = 0; i < textures; ++i) {
        entry->attribute = i + 13;
        entry->count = textureCount;
        entry->component = textureComponent;
        entry->fraction = 0;
        ++entry;
        descriptor->attribute = i + 13;
        descriptor->type = 1;
        ++descriptor;
    }
    entry->attribute = 255;
    descriptor->attribute = 255;
    format->arrays[0].attribute = 255;
    _vfLocal.colors = colors;
    _vfLocal.textures = textures;
    _vfLocal.flags |= 6;
    return &_vfLocal;
}
#pragma opt_dead_assignments off
void GSgfxVFInit__Fv(void) {
    _vfAllocIndex = 0;
    GSgfxVFCreate(&_vfLocal);
}
#pragma opt_dead_assignments reset
}
