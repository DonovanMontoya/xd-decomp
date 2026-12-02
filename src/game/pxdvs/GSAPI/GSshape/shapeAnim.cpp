#include <game/pxdvs/GSAPI/GSshape/GSshape.hpp>

static inline f32* keyFrameTwist(const tagGsFilePrimKeyFrame* key) { return key->twist; }
static inline f32* keyFrameDeformU(const tagGsFilePrimKeyFrame* key) { return key->deformU; }
static inline f32* keyFrameDeformV(const tagGsFilePrimKeyFrame* key) { return key->deformV; }

// Curves store cubic Bezier control points; successive segments share their endpoint.
static inline f32 shapeCurve(const GsShapeCurvePoint* points, u8 count, f32 time) {
    int segments=(count-1)/3+1;
    int segment=0;
    for(;segment<segments;segment++) {
        if(time<points[segment*3].time) break;
    }
    if(segment==0) return points[0].value;
    if(segment==segments) return points[(segments-1)*3].value;
    f32 startTime=points[(segment-1)*3].time;
    const GsShapeCurvePoint* first=points+(segment-1)*3;
    f32 square, remaining, remainingSquare, t;
    t=(time-startTime)/(points[segment*3].time-startTime);
    remaining=1.0f-t; square=t*t; remainingSquare=remaining*remaining;
    return first[3].value*(square*t)+(first[2].value*(3.0f*square*remaining)+(first[0].value*(remainingSquare*remaining)+first[1].value*(3.0f*t*remainingSquare)));
}

extern "C" GSmtx mtxIdent;

bool GsKeyObject::GetFrameInterval(u32 frame, tagGsFilePrimKeyFrame*& a, tagGsFilePrimKeyFrame*& b, f32& t) {
    for(u32 i=0;i<entry->frameCount;i++) {
        if(frame<=frames[i]->frame) {
            u32 previous=i;
            if(i!=0) previous=i-1;
            a=frames[previous]; b=frames[i];
            if(i!=previous) t=(f32)(frame-a->frame)/(f32)(b->frame-a->frame);
            else t=0.0f;
            return true;
        }
    }
    return false;
}

tagGScol4ub GsKeyObject::GetShapeColor(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t) const {
    f32 values[4];
    const u8* first=&a->color.r;
    const u8* second=&b->color.r;
    for(int i=0;i<4;i++) {
        if(a->colorCurveCount[i]) {
            values[i]=255.0f*shapeCurve(a->colorCurves[i],a->colorCurveCount[i],t);
            if(values[i]<0.0f) values[i]=0.0f;
            else if(values[i]>255.0f) values[i]=255.0f;
        } else values[i]=(1.0f-t)*first[i]+t*second[i];
    }
    tagGScol4ub color;
    color.r=values[0]; color.g=values[1]; color.b=values[2]; color.a=values[3];
    return color;
}

#pragma push
#pragma opt_common_subs off
f32 GsKeyObject::GetShapeColorAlpha(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t) const {
    f32 alpha;
    f32 inverse=1.0f-t;
    if(a->colorCurveCount[3]) {
        alpha=255.0f*shapeCurve(a->colorCurves[3],a->colorCurveCount[3],t);
        if(alpha<0.0f) alpha=0.0f;
        else if(alpha>255.0f) alpha=255.0f;
    } else alpha=inverse*a->color.a+t*b->color.a;
    return alpha/255.0f;
}
#pragma pop

bool GsKeyObject::GetShapeRadius(f32* u, f32* v, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t) const {
    f32* outputs[2]={0,0}; outputs[0]=u; outputs[1]=v;
    for(int i=0;i<2;i++) {
        if(a->radiusCurveCount[i]) {
            *outputs[i]=entry->radiusScale*shapeCurve(a->radiusCurves[i],a->radiusCurveCount[i],t);
            if(*outputs[i]<0.0f) *outputs[i]=0.0f;
        } else *outputs[i]=a->radius[i]*(1.0f-t)+b->radius[i]*t;
    }
    return true;
}

bool GsKeyObject::GetShapeShowAngle(f32* u, f32* v, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t) const {
    f32* outputs[2]={0,0}; outputs[0]=u; outputs[1]=v;
    f32 inverse=1.0f-t;
    for(int i=0;i<2;i++) {
        if(a->showAngleCurveCount[i]) *outputs[i]=entry->angleScale*shapeCurve(a->showAngleCurves[i],a->showAngleCurveCount[i],t);
        else *outputs[i]=a->showAngle[i]*inverse+b->showAngle[i]*t;
    }
    return true;
}

GsShapePair GsKeyObject::GetTextureScale(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t, u32 texture) const {
    GsShapePair value; f32* out=&value.u;
    const f32 *first=&a->textureScale[texture].u, *second=&b->textureScale[texture].u;
    f32 inverse=1.0f-t;
    for(int i=0;i<2;i++) {
        if(a->textureScaleCurveCounts[texture][i]) out[i]=entry->textureScaleScale*shapeCurve(a->textureScaleCurveList[texture][i],a->textureScaleCurveCounts[texture][i],t);
        else out[i]=inverse*first[i]+t*second[i];
    }
    return value;
}

GsShapePair GsKeyObject::GetTextureOffset(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t, u32 texture) const {
    GsShapePair value; f32* out=&value.u;
    const f32 *first=&a->textureOffset[texture].u, *second=&b->textureOffset[texture].u;
    f32 inverse=1.0f-t;
    for(int i=0;i<2;i++) {
        if(a->textureOffsetCurveCounts[texture][i]) out[i]=entry->textureOffsetScale*shapeCurve(a->textureOffsetCurveList[texture][i],a->textureOffsetCurveCounts[texture][i],t);
        else out[i]=inverse*first[i]+t*second[i];
    }
    return value;
}

tagGScol4ub GsKeyObject::GetTextureColor(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t, u32 texture) const {
    tagGScol4ub color;
    if(!entry->textureColorAnimated[texture]) {
        color.r=frames[0]->textureColor[texture].r; color.g=frames[0]->textureColor[texture].g; color.b=frames[0]->textureColor[texture].b; color.a=frames[0]->textureColor[texture].a;
        return color;
    }
    f32 values[4];
    const u8* first=&a->textureColor[texture].r;
    const u8* second=&b->textureColor[texture].r;
    for(int i=0;i<4;i++) {
        if(a->textureColorCurveCounts[texture][i]) {
            values[i]=255.0f*shapeCurve(a->textureColorCurveList[texture][i],a->textureColorCurveCounts[texture][i],t);
            if(values[i]<0.0f) values[i]=0.0f;
            else if(values[i]>255.0f) values[i]=255.0f;
        } else values[i]=(1.0f-t)*first[i]+t*second[i];
    }
    color.r=values[0]; color.g=values[1]; color.b=values[2]; color.a=values[3];
    return color;
}

tagGScol4ub GsKeyObject::GetTextureColorLow(const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t, u32 texture) const {
    tagGScol4ub color;
    if(!entry->textureColorAnimated[texture]) {
        color.r=frames[0]->textureColorLow[texture].r; color.g=frames[0]->textureColorLow[texture].g; color.b=frames[0]->textureColorLow[texture].b; color.a=frames[0]->textureColorLow[texture].a;
        return color;
    }
    f32 values[4];
    const u8* first=&a->textureColorLow[texture].r;
    const u8* second=&b->textureColorLow[texture].r;
    for(int i=0;i<4;i++) {
        if(a->textureColorLowCurveCounts[texture][i]) {
            values[i]=255.0f*shapeCurve(a->textureColorLowCurveList[texture][i],a->textureColorLowCurveCounts[texture][i],t);
            if(values[i]<0.0f) values[i]=0.0f;
            else if(values[i]>255.0f) values[i]=255.0f;
        } else values[i]=(1.0f-t)*first[i]+t*second[i];
    }
    color.r=values[0]; color.g=values[1]; color.b=values[2]; color.a=values[3];
    return color;
}

bool GsKeyObject::GetLinearParameterU(f32* out, const tagGsFilePrimKeyFrame* a) {
    u32 i=0;
    u32 count=a->deformCountU;
    f32 denominator=(u32)(count-1);
    for(;i<count;i++) out[i]=(f32)i/denominator;
    return true;
}

bool GsKeyObject::GetLinearParameterV(f32* out, const tagGsFilePrimKeyFrame* a) {
    u32 i=0;
    u32 count=a->deformCountV;
    f32 denominator=(u32)(count-1);
    for(;i<count;i++) out[i]=(f32)i/denominator;
    return true;
}

bool GsKeyObject::GetDeformParameterU(f32* out, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t) const {
    f32 *first=keyFrameDeformU(a);
    f32 *second=keyFrameDeformU(b);
    u32 i=0;
    u32 count=a->deformCountU;
    for(;i<count;i++) out[i]=(1.0f-t)*first[i]+t*second[i];
    return true;
}

bool GsKeyObject::GetDeformParameterV(f32* out, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t) const {
    f32 *first=keyFrameDeformV(a);
    f32 *second=keyFrameDeformV(b);
    u32 i=0;
    u32 count=a->deformCountV;
    for(;i<count;i++) out[i]=(1.0f-t)*first[i]+t*second[i];
    return true;
}

bool GsKeyObject::GetTwistParameter(f32* out, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t) const {
    f32 *first=keyFrameTwist(a);
    f32 *second=keyFrameTwist(b);
    u32 i=0;
    u32 count=a->twistCount;
    for(;i<count;i++) out[i]=(1.0f-t)*first[i]+t*second[i];
    return true;
}

bool GsKeyObject::GetGradationParameter(u8* type, tagGScol4ub* out, const tagGsFilePrimKeyFrame* a, const tagGsFilePrimKeyFrame* b, f32 t) const {
    *type=a->gradationType;
    tagGScol4ub *first, *second;
    u32 count;
    if(((volatile tagGsFilePrimKeyFrame*)a)->gradationType==0) { first=a->gradationU; second=b->gradationU; count=a->gradationCountU; }
    else { first=a->gradationV; second=b->gradationV; count=a->gradationCountV; }
    for(u32 i=0;i<count;i++) {
        out[i].r=(1.0f-t)*first[i].r+t*second[i].r;
        out[i].g=(1.0f-t)*first[i].g+t*second[i].g;
        out[i].b=(1.0f-t)*first[i].b+t*second[i].b;
        out[i].a=(1.0f-t)*first[i].a+t*second[i].a;
    }
    return true;
}


enum ShapeTransformChannel { GS_KEY_SCALE, GS_KEY_OFFSET, GS_KEY_PIVOT, GS_KEY_ROTATION };
enum ShapeTransformOperation {
    GS_KEY_ANIM_TRANSLATE, GS_KEY_ANIM_ROTATE_X, GS_KEY_ANIM_ROTATE_Y,
    GS_KEY_ANIM_ROTATE_Z, GS_KEY_ANIM_SCALE
};

static inline void getKeyVector(const GsKeyObject* key, Vec* out, ShapeTransformChannel channel,
                                const tagGsFilePrimKeyFrame* cur, const tagGsFilePrimKeyFrame* next,
                                f32 time, f32 invTime) {
    for (s32 i = 0; i < 3; ++i) {
        if (cur->transformCurveCount[channel][i]) {
            ((f32*)out)[i] = key->entry->transformScales[channel] *
                shapeCurve(cur->transformCurveList[channel][i], cur->transformCurveCount[channel][i], time);
        } else {
            ((f32*)out)[i] = invTime * ((const f32*)&cur->transform[channel])[i] + time * ((const f32*)&next->transform[channel])[i];
        }
    }
}

bool GsKeyObject::GetShapeMatrix(GSmtx* mtx, GSmtx* work,
                                const tagGsFilePrimObjectEntry* entry, u8 animCount,
                                const u8* animTypes, const tagGsFilePrimKeyFrame* cur,
                                const tagGsFilePrimKeyFrame* next, f32 time) const {
    Vec axis1;
    Vec axis2;
    Vec scale;
    Vec offset;
    Vec pivot;
    Vec angles;
    GSmtx mtxX;
    GSmtx mtxY;
    GSmtx mtxZ;
    GSmtx mtx1;
    GSmtx mtx2;
    f32 rx;
    f32 sy;
    f32 sz;
    f32 ox;
    f32 oy;
    f32 oz;
    f32 px;
    f32 py;
    f32 pz;
    f32 ry;
    f32 rz;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 rxRad;
    f32 ryRad;
    f32 rzRad;
    f32 sx;
    f32 invTime = 1.0f - time;

    getKeyVector(this, &scale, GS_KEY_SCALE, cur, next, time, invTime);
    sx = scale.x;
    sy = scale.y;
    sz = scale.z;
    getKeyVector(this, &offset, GS_KEY_OFFSET, cur, next, time, invTime);
    ox = offset.x;
    oy = offset.y;
    oz = offset.z;
    getKeyVector(this, &pivot, GS_KEY_PIVOT, cur, next, time, invTime);
    px = pivot.x;
    py = pivot.y;
    pz = pivot.z;
    getKeyVector(this, &angles, GS_KEY_ROTATION, cur, next, time, invTime);
    rx = angles.x;
    ry = angles.y;
    rz = angles.z;
    nx = -px;
    ny = -py;
    nz = -pz;
    u8 scalePending = 1;

    memcpy(work, &mtxIdent, sizeof(GSmtx));
    rxRad = MTXDegToRad(rx);
    ryRad = MTXDegToRad(ry);
    rzRad = MTXDegToRad(rz);
    for (s32 i = 0; i < animCount; i++) {
        switch (animTypes[i]) {
        case GS_KEY_ANIM_SCALE:
            if (i != 0 && ((f32)__fabs(sx - 1.0f) > 1e-5f ||
                           (f32)__fabs(sy - 1.0f) > 1e-5f ||
                           (f32)__fabs(sz - 1.0f) > 1e-5f)) {
                PSMTXTransApply(work->matrix, work->matrix, nx, ny, nz);
                PSMTXScaleApply(work->matrix, work->matrix, sx, sy, sz);
                PSMTXTransApply(work->matrix, work->matrix, px, py, pz);
                scalePending = 0;
            }
            break;
        case GS_KEY_ANIM_TRANSLATE:
            PSMTXTransApply(work->matrix, work->matrix, ox, oy, oz);
            break;
        case GS_KEY_ANIM_ROTATE_X:
            if ((f32)__fabs(rx) > 1e-5f) {
                PSMTXTransApply(work->matrix, work->matrix, nx, ny, nz);
                PSMTXRotRad(mtxX.matrix, 'X', rxRad);
                PSMTXConcat(mtxX.matrix, work->matrix, work->matrix);
                PSMTXTransApply(work->matrix, work->matrix, px, py, pz);
            }
            break;
        case GS_KEY_ANIM_ROTATE_Y:
            if ((f32)__fabs(ry) > 1e-5f) {
                PSMTXTransApply(work->matrix, work->matrix, nx, ny, nz);
                PSMTXRotRad(mtxY.matrix, 'Y', ryRad);
                PSMTXConcat(mtxY.matrix, work->matrix, work->matrix);
                PSMTXTransApply(work->matrix, work->matrix, px, py, pz);
            }
            break;
        case GS_KEY_ANIM_ROTATE_Z:
            if ((f32)__fabs(rz) > 1e-5f) {
                PSMTXTransApply(work->matrix, work->matrix, nx, ny, nz);
                PSMTXRotRad(mtxZ.matrix, 'Z', rzRad);
                PSMTXConcat(mtxZ.matrix, work->matrix, work->matrix);
                PSMTXTransApply(work->matrix, work->matrix, px, py, pz);
            }
            break;
        }
    }
    if (scalePending == 1) {
        PSMTXScale(mtx->matrix, sx, sz, sy);
    } else {
        memcpy(mtx, &mtxIdent, sizeof(GSmtx));
    }
    if (entry->transformEnabled != 0) {
        if (entry->rotation2Enabled != 0) {
            axis1 = entry->rotationAxis2;
            PSMTXRotAxisRad(mtx1.matrix, (const Vec*)&axis1, entry->rotationAngle2);
            PSMTXConcat(mtx1.matrix, mtx->matrix, mtx->matrix);
        }
        if (entry->rotation1Enabled != 0) {
            axis2 = entry->rotationAxis1;
            PSMTXRotAxisRad(mtx2.matrix, (const Vec*)&axis2, entry->rotationAngle1);
            PSMTXConcat(mtx2.matrix, mtx->matrix, mtx->matrix);
        }
        PSMTXTransApply(mtx->matrix, mtx->matrix, entry->position.x,
                        entry->position.y, entry->position.z);
    }
    return 1;
}
