#include <game/pxdvs/GSAPI/GSlensFlare/GSlensFlarePrivate.hpp>
#include <libc/string.h>
#include <dolphin/os/OSFastCast.h>
#include <dolphin/gx/GXVert.h>

static LensFlareWork* _lfLensFlarePtrs[4];
static u8 gModuleInited;
static inline void lensCopy(GSvec* out,const GSvec* in) {
    out->param1=in->param1; out->param2=in->param2; out->param3=in->param3;
}

struct LensVector : GSvec {
    LensVector() {}
    LensVector(const LensVector& value) { lensCopy(this, &value); }
};
static inline void lensIdentity(GSgfxLayer* layer) {
    GSgfxMatrixStack* stack=layer->matrixStack;
    memcpy(stack->current->matrix,mtxIdent,0x30);
    stack->current->flags |= 1;
}
static inline void lensPrepare(GSgfxLayer* layer,s32 layerID,Mtx44 projection) {
    GScameraLoadActiveCameraMatrix(layerID);
    GSmtx44Ortho(projection,0.0f,480.0f,0.0f,640.0f,0.0f,-30000.0f);
    layer->projectionType=1;
    layer->p0=projection[0][0]; layer->p1=projection[0][3];
    layer->p2=projection[1][1]; layer->p3=projection[1][3];
    layer->p4=projection[2][2]; layer->p5=projection[2][3];
    lensIdentity(layer);
    layer->field1684=0.0f; layer->field1688=30000.0f;
    if (layer->field16A7) {
        if (layer->field16A6) { layer->field170C|=0x100; layer->field17C4|=0x100; }
        layer->field170C|=0x40; layer->field16A8|=0x40;
        layer->field17C4|=0x40; layer->field1760|=0x40;
    }
    layer->field16AC|=0x20; layer->field16A8|=1;
    layer->field1764|=0x20; layer->field1760|=1;
    layer->field1656=1; layer->field1657=1; layer->field1658=0;
    layer->field170C|=4; layer->field16A8|=0x40;
    layer->field17C4|=4; layer->field1760|=0x40;
    layer->field165C=0; layer->field1660=3;
    layer->field170C|=8; layer->field16A8|=0x40;
    layer->field17C4|=8; layer->field1760|=0x40;
    layer->fieldD8C=2;
    layer->field16B8|=2; layer->field16A8|=2;
    layer->field1770|=2; layer->field1760|=2;
    layer->field1998=0x98;
    if (layer->field1994 != 1) {
        layer->field1994=1;
        layer->field1990=(u8*)layer + 0x1818 + layer->field1994*0xBC;
    }
    layer->field1644=1; layer->field1648=4; layer->field164C=1; layer->field1650=5;
    layer->field170C|=1; layer->field16A8|=0x40;
    layer->field17C4|=1; layer->field1760|=0x40;
}

extern "C" {
void GSlensFlareSetVisible(u32 id,bool visible) {
    if (gModuleInited && id) {
        s32 index=id-1;
        LensFlareWork* flare=_lfLensFlarePtrs[index];
        if (flare && visible != flare->visible) {
            flare->visible=visible;
            if (_lfLensFlarePtrs[index]->header->flags & 8) {
                GSgfxLayer* layer=GSgfxLayerFindByID(5);
                if (layer) layer->SetLayerVisibility(visible);
            }
        }
    }
}
void GSlensFlareSetSunPosition(u32 id,GSvec* position) {
    if (gModuleInited && id) {
        s32 index=id-1;
        LensFlareWork* flare=_lfLensFlarePtrs[index];
        if (flare) lensCopy(&flare->sun,position);
    }
}
void GSlensFlareFree(u32 id) {
    if (gModuleInited && id) {
        s32 index=id-1;
        if (_lfLensFlarePtrs[index]) {
            delete _lfLensFlarePtrs[index];
            _lfLensFlarePtrs[index]=0;
        }
    }
}
u32 GSlensFlareLoad(LensHeader* data) {
    s32 textureIndex;
    GStexture* texture;
    s32 index;
    LensTextureRecord* record;
    LensFlareWork* flare;
    if (!gModuleInited) return 0;
    for (index=0;index<4;index++) {
        if (_lfLensFlarePtrs[index]==0) {
            flare=new LensFlareWork;
            if (flare==0) { flare=0; goto loaded; }
            flare->header=data;
            if (flare->header->magic != 0x7B1EE3F2) { delete flare; flare=0; goto loaded; }
            flare->elements=(LensElement*)((u8*)flare->header+0x2C);
            record=(LensTextureRecord*)(flare->elements+flare->header->elementCount);
            for (textureIndex=0;textureIndex<flare->header->textureCount;record++,textureIndex++) {
                record->data += (u32)data;
                texture=GStextureLoad((void*)record->data);
                GStextureSetFilter(texture,2,2,0);
                if (texture==0) { delete flare; flare=0; goto loaded; }
                flare->textures[record->index]=texture;
            }
            flare->alpha=1.0f;
loaded:
            _lfLensFlarePtrs[index]=flare;
            return _lfLensFlarePtrs[index] ? index+1 : 0;
        }
    }
    return 0;
}

void GSlensFlareInit() {
    memset(_lfLensFlarePtrs,0,sizeof(_lfLensFlarePtrs));
    if (!gModuleInited) {
        LensRenderModule module={0,0,_lensFlareRender__FP10GSgfxLayer14GSgfxLayerPass,0,0,0,0xB29A48E1};
        GSgfxRenderModuleRegister__FUcP17GSgfxRenderModulePv(0x80,&module,0);
        gModuleInited=1;
    }
}
}

enum GSlensFlareFlags {
    LF_SCALE_RELATIVE_TO_SUN = 0x1,
    LF_ROTATE_ELEMENTS = 0x2,
    LF_REVERSE_ROTATION = 0x4,
    // Set when the flare layer follows the flare's visibility.
    LF_SYNC_LAYER = 0x8,
    LF_TEST_OCCLUSION = 0x10,
    LF_SAMPLE_OCCLUSION = 0x20
};

enum GSlensFlareElementFlags {
    LF_ELEMENT_SUN = 0x1,
    LF_ELEMENT_BLUE_CHANNEL = 0x2
};

static const f32 LF_SCREEN_WIDTH = 640.0f;
static const f32 LF_SCREEN_HEIGHT = 480.0f;
static const f32 LF_SCALE_REFERENCE_RADIUS = 800.0f;

// Sample the sun and four rays along the camera up and right axes.
static const u16 LF_SAMPLES_PER_DIRECTION = 5;
static const u16 LF_CENTER_SAMPLE = 4 * LF_SAMPLES_PER_DIRECTION;
static const u16 LF_SAMPLE_COUNT = LF_CENTER_SAMPLE + 1;
static const f32 LF_CENTER_WEIGHT = 2.0f;

static inline LensVector LensScale(const GSvec &value, f32 scale)
{
    LensVector result;
    PSVECScale((const Vec *)&value, (Vec *)&result, scale);
    return result;
}
static inline void LensAdd(GSvec& out, const GSvec &a, const GSvec &b)
{
    GSvec result;
    PSVECAdd((const Vec *)&a, (const Vec *)&b, (Vec *)&result);
    lensCopy(&out, &result);
}
static inline void LensSubtract(GSvec& out, const GSvec &a, const GSvec &b)
{
    GSvec result;
    PSVECSubtract((const Vec *)&a, (const Vec *)&b, (Vec *)&result);
    lensCopy(&out, &result);
}
static inline f32 LensMagnitude(const GSvec &value)
{
    return PSVECMag((const Vec *)&value);
}
static inline f32 LensColorComponent(u8 component)
{
    return __OSu8tof32(&component);
}
static inline u8 LensColorByte(f32 component)
{
    return __OSf32tou8(component);
}
static inline f32 LensSampleIndex(u16 index)
{
    return __OSu16tof32(&index);
}
static inline void LensTranslate(GSgfxMatrixStack *stack, f32 x, f32 y, f32 z)
{
    PSMTXTransApply(stack->current->matrix, stack->current->matrix, x, y, z);
    stack->current->flags |= 1;
}
static inline void LensRotate(GSgfxMatrixStack *stack, f32 x, f32 y, f32 z)
{
    Mtx rotation;
    PSMTXRotRad(rotation, 'X', x);
    PSMTXConcat(stack->current->matrix, rotation, stack->current->matrix);
    PSMTXRotRad(rotation, 'Y', y);
    PSMTXConcat(stack->current->matrix, rotation, stack->current->matrix);
    PSMTXRotRad(rotation, 'Z', z);
    PSMTXConcat(stack->current->matrix, rotation, stack->current->matrix);
    stack->current->flags |= 1;
}

// Emits one corner of the screen-space glare quad together with its colour.
static inline void DrawGlareVertex(f32 x, f32 y, s32 color, const f32 &intensity, f32 visibility, f32 zero, f32 gain, f32 rounding)
{
    GXPosition3f32(x, y, zero);
    f32 alpha = gain * intensity;
    alpha = alpha * visibility + rounding;
    GXColor4u8(color, color, color, LensColorByte(alpha));
}

extern "C" {
static void _lensFlareRender__FP10GSgfxLayer14GSgfxLayerPass(GSgfxLayer *layer, s32 pass)
{
    s32 layerID = layer->id;
    bool cameraReady = false;
    bool renderStateReady = false;
    GSvec projectedPosition, screenOffset, elementOffset, cameraUp, cameraRight, cameraPosition;
    f32 screenCenterX, screenCenterY;
    if (pass != 1 || (layerID != 6 && layerID != 5))
        return;
    for (u16 flareIndex = 0; flareIndex < 4; ++flareIndex) {
        LensFlareWork *flare = _lfLensFlarePtrs[flareIndex];
        if (!flare || !flare->visible)
            continue;
        LensHeader *data = flare->header;
        f32 left, top, right, size, strength, distance, sampleStep, visibility, sunSize, scaleRadius, sizeParameter;
        if (layer->mode == 1 && !(data->flags & LF_SYNC_LAYER))
            continue;
        if (!cameraReady) {
            void *camera = GScameraGetActiveCamera();
            if (!camera)
                return;
            GScameraLoadActiveCameraMatrix(-1);
            f32 (*cameraMatrix)[4] = GScameraGetMatrixPtr(camera);
            GScameraGetPosition(camera, &cameraPosition);
            f32 upY = cameraMatrix[1][1], upZ = cameraMatrix[2][1];
            cameraUp.param1 = cameraMatrix[0][1];
            cameraUp.param2 = upY;
            cameraUp.param3 = upZ;
            screenCenterX = LF_SCREEN_WIDTH * 0.5f;
            screenCenterY = LF_SCREEN_HEIGHT * 0.5f;
            f32 rightY = cameraMatrix[1][0], rightZ = cameraMatrix[2][0];
            cameraRight.param1 = cameraMatrix[0][0];
            cameraRight.param2 = rightY;
            cameraRight.param3 = rightZ;
            GSgfxProjectSetupParameters();
            cameraReady = true;
        }
        s32 projection = GSgfxProjectFast(&flare->sun, &projectedPosition);
        if (projection == 0)
            continue;
        screenOffset.param1 = projectedPosition.param1 - screenCenterX;
        screenOffset.param2 = projectedPosition.param2 - screenCenterY;
        screenOffset.param3 = 0.0f;
        f32 radius = LensMagnitude(screenOffset);
        if (radius > (f32)data->outerRadius)
            continue;
        visibility = 1.0f;
        if (data->flags & LF_TEST_OCCLUSION) {
            if (data->flags & LF_SAMPLE_OCCLUSION) {
                GSvec samples[LF_SAMPLE_COUNT];
                u8 blocked[LF_SAMPLE_COUNT];
                sampleStep = (1.0f / LF_SAMPLES_PER_DIRECTION) * data->sampleRadius;
                for (u16 sample = 0; sample < LF_SAMPLES_PER_DIRECTION; ++sample) {
                    distance = sampleStep * LensSampleIndex(sample);
                    LensSubtract(samples[sample], flare->sun, LensScale(cameraUp, distance));
                    LensAdd(samples[sample + LF_SAMPLES_PER_DIRECTION], flare->sun, LensScale(cameraUp, distance));
                    LensSubtract(samples[sample + 2 * LF_SAMPLES_PER_DIRECTION], flare->sun, LensScale(cameraRight, distance));
                    LensAdd(samples[sample + 3 * LF_SAMPLES_PER_DIRECTION], flare->sun, LensScale(cameraRight, distance));
                }
                lensCopy(&samples[LF_CENTER_SAMPLE], &flare->sun);
                if (GScolsys2SunArray(blocked, &cameraPosition, samples, LF_SAMPLE_COUNT) == true) {
                    visibility = blocked[LF_CENTER_SAMPLE] ? 0.0f : LF_CENTER_WEIGHT;
                    for (u16 sample = 0; sample < LF_CENTER_SAMPLE; ++sample)
                        visibility += blocked[sample] ? 0.0f : 1.0f;
                    visibility /= LF_CENTER_SAMPLE + LF_CENTER_WEIGHT;
                }
            } else if (GScolsys2Sun(&flare->sun, &cameraPosition) == true) {
                continue;
            }
        }
        if (!renderStateReady) {
            Mtx44 projectionMatrix;
            lensPrepare(layer, layerID, projectionMatrix);
            renderStateReady = true;
        }
        if (projection == 2) {
            sunSize = 1.0f;
            LensElement *sunElement = flare->elements;
            s32 sunElementCount = data->elementCount;
            while (sunElementCount != 0) {
                --sunElementCount;
                if (sunElement->flags & LF_ELEMENT_SUN) {
                    sunSize = sunElement->scale;
                    break;
                }
                ++sunElement;
            }
            scaleRadius = radius;
            if (scaleRadius < data->minDistance)
                scaleRadius = data->minDistance;
            if (radius < (f32)data->fadeStart) {
                strength = 1.0f;
            } else {
                u32 fadeRange = data->outerRadius - data->fadeStart;
                strength = ((f32)fadeRange - (radius - (f32)data->fadeStart)) / (f32)fadeRange;
                if (strength < 0.0f) strength = 0.0f;
                else if (strength > 1.0f) strength = 1.0f;
            }
            u32 relativeScale = data->flags & LF_SCALE_RELATIVE_TO_SUN;
            sizeParameter = data->scaleFactor;
            layer->setRenderStateAndSelect(GSgfxVFGetPredef(5));
            LensElement *element = flare->elements;
            s32 elementCount = data->elementCount;
            while (elementCount-- != 0) {
                if (layer->mode == 1 && !(element->flags & LF_ELEMENT_BLUE_CHANNEL)) {
                    ++element;
                    continue;
                }
                GStexture *texture = flare->textures[element->texture];
                lensIdentity(layer);
                size = element->scale;
                if (element->flags & LF_ELEMENT_SUN) {
                    LensTranslate(layer->matrixStack, projectedPosition.param1, projectedPosition.param2, 0.0f);
                } else {
                    PSVECScale((const Vec *)&screenOffset, (Vec *)&elementOffset, 1.0f / element->divisor);
                    if (relativeScale) {
                        f32 displacement;
                        if (element->divisor > 0.0f && element->divisor < 1.0f)
                            displacement = 1.0f / element->divisor - 1.0f;
                        else
                            displacement = 1.0f - 1.0f / element->divisor;
                        displacement *= LF_SCALE_REFERENCE_RADIUS / scaleRadius;
                        displacement *= sizeParameter / sunSize - 1.0f;
                        size *= 1.0f + displacement;
                    } else {
                        size *= 1.0f + ((sizeParameter - 1.0f) * LensMagnitude(elementOffset)) / LF_SCALE_REFERENCE_RADIUS;
                    }
                    LensTranslate(layer->matrixStack, elementOffset.param1 + screenCenterX, elementOffset.param2 + screenCenterY, 0.0f);
                }
                left = -(size * (GStextureGetXsize(texture) >> 1));
                top = -(size * (GStextureGetYsize(texture) >> 1));
                right = size * (GStextureGetXsize(texture) >> 1);
                f32 bottom = size * (GStextureGetYsize(texture) >> 1);
                if (data->flags & LF_ROTATE_ELEMENTS) {
                    if (data->flags & LF_REVERSE_ROTATION) {
                        f32 angle = (f32)atan2(screenOffset.param2, screenOffset.param1);
                        LensRotate(layer->matrixStack, 0.0f, 0.0f, -angle);
                    } else {
                        f32 angle = (f32)atan2(screenOffset.param2, screenOffset.param1);
                        LensRotate(layer->matrixStack, 0.0f, 0.0f, angle);
                    }
                }
                f32 redValue = strength * LensColorComponent(element->color[0]);
                u8 red = LensColorByte(redValue);
                f32 greenValue = strength * LensColorComponent(element->color[1]);
                u8 green = LensColorByte(greenValue);
                f32 blueValue = strength * LensColorComponent(element->color[2]);
                u8 blue = LensColorByte(blueValue);
                f32 alphaValue = visibility * (flare->alpha * (strength * LensColorComponent(element->color[3]))) + 0.5f;
                u8 alpha = LensColorByte(alphaValue);
                if (layer->field1740!=texture || layer->field17F8!=texture || texture->dirty) {
                    layer->field1740=texture; layer->field173C|=1;
                    layer->field17F8=texture; layer->field17F4|=1;
                }
                layer->beginSurface(4);
                f32 zero = 0.0f, one = 1.0f;
                GXPosition3f32(left, top, zero);
                GXColor4u8(red, green, blue, alpha);
                GXTexCoord2f32(zero, zero);
                GXPosition3f32(right, top, zero);
                GXColor4u8(red, green, blue, alpha);
                GXTexCoord2f32(one, zero);
                GXPosition3f32(left, bottom, zero);
                GXColor4u8(red, green, blue, alpha);
                GXTexCoord2f32(zero, one);
                GXPosition3f32(right, bottom, zero);
                GXColor4u8(red, green, blue, alpha);
                GXTexCoord2f32(one, one);
                layer->endSurface();
                ++element;
            }

            if (layer->mode != 0)
                continue;
            if (!(radius < (f32)data->fadeStart))
                continue;

            f32 glareStrength;
            if (radius < (f32)data->fadePeak) {
                glareStrength = data->frontTint;
            } else {
                u32 glareRange = data->fadeStart - data->fadePeak;
                glareStrength = data->frontTint * (((f32)glareRange - (radius - (f32)data->fadePeak)) / (f32)glareRange);
                if (glareStrength < 0.0f) glareStrength = 0.0f;
                else if (glareStrength > 1.0f) glareStrength = 1.0f;
            }
            s32 glareColor = (s32)(255.0f * glareStrength);
            layer->setRenderStateAndSelect(GSgfxVFGetPredef(0));
            lensIdentity(layer);
            layer->beginSurface(4);
            f32 zero = 0.0f, gain = 255.0f, rounding = 0.5f, width = LF_SCREEN_WIDTH, height = LF_SCREEN_HEIGHT;
            DrawGlareVertex(zero, zero, glareColor, flare->alpha, visibility, zero, gain, rounding);
            DrawGlareVertex(width, zero, glareColor, flare->alpha, visibility, zero, gain, rounding);
            DrawGlareVertex(zero, height, glareColor, flare->alpha, visibility, zero, gain, rounding);
            DrawGlareVertex(width, height, glareColor, flare->alpha, visibility, zero, gain, rounding);
            s32 surfaces = 1;
            while (surfaces-- > 0)
                layer->endSurface();

        } else {
            if (layer->mode != 0)
                continue;
            PSVECSubtract((const Vec *)&cameraPosition, (const Vec *)&flare->sun, (Vec *)&screenOffset);
            PSVECAdd((const Vec *)&cameraPosition, (const Vec *)&screenOffset, (Vec *)&screenOffset);
            if (GSgfxProjectFast(&screenOffset, &projectedPosition) != 2)
                continue;
            screenOffset.param1 = projectedPosition.param1 - screenCenterX;
            screenOffset.param2 = projectedPosition.param2 - screenCenterY;
            screenOffset.param3 = 0.0f;
            f32 reflectedRadius = LensMagnitude(screenOffset);
            if (!(reflectedRadius > 0.00001f))
                continue;
            if (!(reflectedRadius < (f32)data->outerRadius))
                continue;
            if (!(reflectedRadius < (f32)data->fadeStart))
                continue;

            f32 glareStrength;
            if (reflectedRadius < (f32)data->fadePeak) {
                glareStrength = data->backTint;
            } else {
                u32 glareRange = data->fadeStart - data->fadePeak;
                glareStrength = data->backTint * (((f32)glareRange - (reflectedRadius - (f32)data->fadePeak)) / (f32)glareRange);
                if (glareStrength < 0.0f) glareStrength = 0.0f;
                else if (glareStrength > 1.0f) glareStrength = 1.0f;
            }
            s32 glareColor = (s32)(255.0f * glareStrength);
            layer->setRenderStateAndSelect(GSgfxVFGetPredef(0));
            lensIdentity(layer);
            layer->beginSurface(4);
            f32 zero = 0.0f, gain = 255.0f, rounding = 0.5f, width = LF_SCREEN_WIDTH, height = LF_SCREEN_HEIGHT;
            DrawGlareVertex(zero, zero, glareColor, flare->alpha, visibility, zero, gain, rounding);
            DrawGlareVertex(width, zero, glareColor, flare->alpha, visibility, zero, gain, rounding);
            DrawGlareVertex(zero, height, glareColor, flare->alpha, visibility, zero, gain, rounding);
            DrawGlareVertex(width, height, glareColor, flare->alpha, visibility, zero, gain, rounding);
            s32 surfaces = 1;
            while (surfaces-- > 0)
                layer->endSurface();
        }
    }
}
}
