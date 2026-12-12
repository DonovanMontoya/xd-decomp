#include <game/pxdvs/GSAPI/GSgfxM/video.hpp>
#include <game/pxdvs/app/battleGrid/wazaSequenceCameraPrivate.hpp>
#include <game/maximum/GSAPI/baselib/math_support.h>

CameraFovKey gFOVlist[2];
f32 gCurrentFOV = 30.0f;
s32 gLastMotionType = 5;
f32 gCurrentFOVTime;

// Size multiplier applied to the shot distance.
static inline f32 cameraSizeScale(s8 size) {
    switch (size) {
    case -2:
    case -1:
        return 0.875f;
    case 1:
        return 1.4f;
    case 2:
        return 1.8f;
    case 3:
        return 3.0f;
    default:
        return 1.0f;
    }
}

void _wazaSequenceCameraCalculateParams(ModelSequence *sequence, int flags, wazaSequenceCameraParams *params) {
    _GSmodel *model = sequence->model;
    GSbound *bound = GSmodelGetBound(model);
    s32 size = sequence->modelSize;
    GSvec size3;
    GSvec boundMin;
    GSvec boundMax;
    GSvec rotation;
    GSvec extent;
    GSmodelGetRotation(model, &rotation);
    params->baseRotation = rotation.param2;
    f32 rangeScale;
    f32 sizeScale;
    switch (size) {
    case -2:
        rangeScale = 2.4f;
        sizeScale = 0.875f;
        break;
    case -1:
        rangeScale = 1.5f;
        sizeScale = 0.875f;
        break;
    case 1:
        rangeScale = 1.25f;
        sizeScale = 1.4f;
        break;
    case 2:
        rangeScale = 1.3f;
        sizeScale = 1.8f;
        break;
    case 3:
        rangeScale = 1.5f;
        sizeScale = 3.0f;
        break;
    default:
        rangeScale = 1.2f;
        sizeScale = 1.0f;
        break;
    }
    switch (flags & 7) {
    case 1:
        params->rotationA = 0.0f;
        params->rotationB = 0.34906584f;
        break;
    case 2:
        params->rotationA = 0.17453292f;
        params->rotationB = 0.34906584f;
        break;
    case 3:
        params->rotationA = 0.20943952f;
        params->rotationB = 0.7330383f;
        break;
    case 4:
        if (size > 0) {
            params->rotationA = 0.31415927f;
            params->rotationB = 0.83775806f;
        } else {
            params->rotationA = 0.5235988f;
            params->rotationB = 1.0471976f;
        }
        break;
    case 5:
        if (size > 0) {
            params->rotationA = 0.62831855f;
            params->rotationB = 1.1519173f;
        } else {
            params->rotationA = 1.0471976f;
            params->rotationB = 1.3613569f;
        }
        break;
    case 6:
        params->rotationA = 1.2217305f;
        params->rotationB = 1.3962634f;
        break;
    case 7:
        params->rotationA = 1.2217305f;
        params->rotationB = 1.5707964f;
        break;
    default:
        if (size > 0) {
            params->rotationA = 0.20943952f;
            params->rotationB = 1.0471976f;
        } else {
            params->rotationA = 0.20943952f;
            params->rotationB = 1.2566371f;
        }
        break;
    }
    f32 heightLow;
    f32 heightHigh;
    if (flags & 0x80) {
        params->distanceMin = 25.0f;
        heightLow = 6.0f;
        heightHigh = 8.0f;
        params->distanceMax = 35.0f;
    } else if (flags & 0x100) {
        params->distanceMin = 35.0f;
        params->distanceMax = 50.0f;
        heightLow = 6.0f;
        heightHigh = 11.0f;
    } else if (flags & 0x200) {
        params->distanceMin = 50.0f;
        params->distanceMax = 60.0f;
        heightLow = 6.0f;
        heightHigh = 20.0f;
    } else {
        heightHigh = 20.0f;
        params->distanceMin = heightHigh;
        params->distanceMax = 60.0f;
        heightLow = 6.0f;
    }
    params->distanceMin = params->distanceMin * sizeScale;
    params->distanceMax = params->distanceMax * sizeScale;
    GSboundGetMinMax(bound, &boundMin, &boundMax, 0, 0, 0, 0);
    PSVECSubtract(&boundMax, &boundMin, &extent);
    size3.param1 = extent.param1;
    size3.param2 = extent.param2;
    size3.param3 = extent.param3;
    if (size3.param1 < 0.0f) size3.param1 = -size3.param1;
    if (size3.param2 < 0.0f) size3.param2 = -size3.param2;
    if (size3.param3 < 0.0f) size3.param3 = -size3.param3;
    f32 mag = PSVECMag(&size3);
    f32 dep = size3.param2;
    params->width = 0.57735026f * mag;
    params->depth = dep;
    params->heightMin = boundMin.param2;
    params->heightMax = boundMax.param2;
    if (params->heightMin < heightLow) {
        params->heightMin = heightLow;
        if (params->heightMax < heightLow) params->heightMax = 1.5f * heightLow;
    }
    if (params->heightMax > heightHigh) {
        params->heightMax = heightHigh;
        if (params->heightMin > heightHigh) params->heightMin = 0.8f * heightHigh;
    }
    params->width = params->width * rangeScale;
    params->depth = params->depth * rangeScale;
    if (params->distanceMin < 20.0f) params->distanceMin = 20.0f;
    if (params->distanceMax < 40.0f) params->distanceMax = 40.0f;
    if (params->distanceMin > 48.0f) params->distanceMin = 48.0f;
    if (params->distanceMax > 60.0f) params->distanceMax = 60.0f;
}

void _wazaSequenceCameraSelectMotion(ModelSequence *sequence, WazaSequence *waza, wazaSequenceCameraParams *params) {
    u32 useFront, useBack, useLeft, useRight;
    u32 flags;
    u32 front, back, left, right;
    s32 count = 0;
    if (sequence->id == 0x13a) {
        params->motion = 4;
        return;
    }
    if (waza != 0) {
        flags = *(u32 *)((u8 *)waza + 8);
        if (flags & 1) {
            params->motion = 5;
            return;
        }
        front = (flags >> 3) & 1;
        if (front) count = 1;
        back = (flags >> 4) & 1;
        if (back) count++;
        left = (flags >> 5) & 1;
        if (left) count++;
        right = (flags >> 6) & 1;
        if (right) count++;
    }
    if (count == 0) {
        count = 4;
        front = 1;
        back = 1;
        left = 1;
        right = 1;
    } else if (count == 1) {
        if (front) params->motion = 3;
        if (back) params->motion = 0;
        if (left) params->motion = 1;
        if (right) params->motion = 2;
        gLastMotionType = params->motion;
        return;
    }
    f32 share = 1.0f / (f32)count;
    useFront = (u8)front;
    useBack = (u8)back;
    useLeft = (u8)left;
    useRight = (u8)right;
    for (;;) {
        f32 roll = HSD_Randf();
        f32 threshold = share;
        if (useFront) {
            if (threshold > roll) {
                params->motion = 3;
                if (gLastMotionType != params->motion) break;
            }
            threshold += share;
        }
        if (useBack) {
            if (threshold > roll) {
                params->motion = 0;
                if (gLastMotionType != params->motion) break;
            }
            threshold += share;
        }
        if (useLeft) {
            if (threshold > roll) {
                params->motion = 1;
                if (gLastMotionType != params->motion) break;
            }
            threshold += share;
        }
        if (useRight) {
            if (threshold > roll) {
                params->motion = 2;
                if (gLastMotionType != params->motion) break;
            }
        }
    }
    gLastMotionType = params->motion;
}

f32 _wazaSequenceCameraSelectDuration(u8 mode, f32 *chance, f32 length) {
    f32 result = length;
    f32 original = result;
    if (mode == 1) {
        if (original < 0.2f) return result;
        return 0.2f;
    } else if (mode == 2) {
        if (original < 0.333f) return result;
        return 0.333f;
    } else if (mode == 4) {
        if (original < 0.75f) return result;
        return 0.75f;
    } else if (mode == 8) {
        return result;
    } else if (mode == 3) {
        if (HSD_Randf() < chance[0]) {
            result = 0.2f;
            if (original < result) return original;
            return result;
        }
        result = 0.333f;
        if (original < result) return original;
        return result;
    } else if (mode == 5) {
        if (HSD_Randf() < chance[0]) {
            result = 0.2f;
            if (original < result) return original;
            return result;
        }
        result = 0.75f;
        if (original < result) return original;
        return result;
    } else if (mode == 9) {
        if (HSD_Randf() < chance[0]) {
            result = 0.2f;
            if (original < result) return original;
            return result;
        }
        return original;
    } else if (mode == 6) {
        if (HSD_Randf() < chance[1]) {
            result = 0.333f;
            if (original < result) return original;
            return result;
        }
        result = 0.75f;
        if (original < result) return original;
        return result;
    } else if (mode == 10) {
        if (HSD_Randf() < chance[1]) {
            result = 0.333f;
            if (original < result) return original;
            return result;
        }
        return original;
    } else if (mode == 12) {
        if (HSD_Randf() < chance[2]) {
            result = 0.75f;
            if (original < result) return original;
            return result;
        }
        return original;
    } else if (mode == 7) {
        f32 roll = HSD_Randf();
        if (roll < chance[0]) {
            result = 0.2f;
            if (original < result) return original;
            return result;
        }
        if (roll < chance[1]) {
            result = 0.333f;
            if (original < result) return original;
            return result;
        }
        result = 0.75f;
        if (original < result) return original;
        return result;
    } else if (mode == 11) {
        f32 roll = HSD_Randf();
        if (roll < chance[0]) {
            result = 0.2f;
            if (original < result) return original;
            return result;
        }
        if (roll < chance[1]) {
            result = 0.333f;
            if (original < result) return original;
            return result;
        }
        return original;
    } else if (mode == 13) {
        f32 roll = HSD_Randf();
        if (roll < chance[0]) {
            result = 0.2f;
            if (original < result) return original;
            return result;
        }
        if (roll < chance[2]) {
            result = 0.75f;
            if (original < result) return original;
            return result;
        }
        return original;
    } else if (mode == 14) {
        f32 roll = HSD_Randf();
        if (roll < chance[1]) {
            result = 0.2f;
            if (original < result) return original;
            return result;
        }
        if (roll < chance[2]) {
            result = 0.333f;
            if (original < result) return original;
            return result;
        }
        return original;
    } else if (mode == 15) {
        f32 roll = HSD_Randf();
        if (roll < chance[0]) {
            result = 0.2f;
            if (original < result) return original;
            return result;
        }
        if (roll < chance[1]) {
            result = 0.2f;
            if (original < result) return original;
            return result;
        }
        if (roll < chance[2]) {
            result = 0.333f;
            if (original < result) return original;
            return result;
        }
        return original;
    }
    return result;
}

enum {
    WAZA_CAMERA_CLOSE = 0x80,
    WAZA_CAMERA_MEDIUM = 0x100,
    WAZA_CAMERA_WIDE = 0x200
};
enum {
    WAZA_CAMERA_FOV_NONE = 0,
    WAZA_CAMERA_FOV_HOLD = 1,
    WAZA_CAMERA_FOV_HOLD_ANY = 2,
    WAZA_CAMERA_FOV_ZOOM_IN = 3,
    WAZA_CAMERA_FOV_ZOOM_OUT = 4
};
enum {
    WAZA_CAMERA_FOV_NARROW = 0x1,
    WAZA_CAMERA_FOV_MIDDLE = 0x2,
    WAZA_CAMERA_FOV_WIDE = 0x4
};
enum {
    WAZA_CAMERA_ZOOM_START = 1,
    WAZA_CAMERA_ZOOM_END = 2
};
enum WazaCameraPosition {
    WAZA_POSITION_DOLLY,
    WAZA_POSITION_SWEEP,
    WAZA_POSITION_ORBIT,
    WAZA_POSITION_HOLD,
    WAZA_POSITION_OVERVIEW,
    WAZA_POSITION_MODEL_SIDE
};
enum TemplateExpFlags {
    TEMPLATE_EXP_LOCK_TARGET_HEIGHT = 0x10,
    TEMPLATE_EXP_CAMERA_PART_OVERRIDE = 0x20
};
enum CameraModelMotionType {
    MODEL_MOTION_DEFENSE_FIRST = 8,
    MODEL_MOTION_DEFENSE_SECOND = 9
};

static inline void selectFOVRatio(u8 mask, f32* minimum, f32* maximum)
{
    bool narrow = false;
    bool middle = false;
    if ((mask & WAZA_CAMERA_FOV_NARROW) == WAZA_CAMERA_FOV_NARROW) {
        *minimum = 0.0f;
        *maximum = 0.2f;
        narrow = true;
    }
    if ((mask & WAZA_CAMERA_FOV_MIDDLE) == WAZA_CAMERA_FOV_MIDDLE) {
        if (!narrow)
            *minimum = 0.35f;
        *maximum = 0.6f;
        middle = true;
    }
    if ((mask & WAZA_CAMERA_FOV_WIDE) == WAZA_CAMERA_FOV_WIDE) {
        if (!middle)
            *minimum = 0.75f;
        *maximum = 1.0f;
    }
}

static inline void getFOVRange(wazaSequenceCameraParams* params, f32* minimum,
                        f32* maximum, f32 distance)
{
    f32 size = 0.75f * params->width;
    if (params->depth > size)
        size = params->depth;
    f32 angle = atan2(0.6f * size, distance);
    *minimum = angle * 2.0f * (f32)(180.0 / 3.141592653589793);
    angle = atan2(1.8f * size, distance);
    *maximum = angle * 2.0f * (f32)(180.0 / 3.141592653589793);
    if (*minimum < 15.0f) *minimum = 15.0f;
    if (*maximum < 15.0f) *maximum = 15.0f;
    if (*minimum > 85.0f) *minimum = 85.0f;
    if (*maximum > 85.0f) *maximum = 85.0f;
}

void _wazaSequenceCameraGetFOVRange(wazaSequenceCameraParams* params,
                                          f32* minimum, f32* maximum,
                                          f32 distance)
{
    getFOVRange(params, minimum, maximum, distance);
}

void _wazaSequenceCameraDoFOV(ModelSequence* model, wazaSequenceCameraParams* params,
                             int flags, f32 duration)
{
    int motionType = model->wazaIndex;
    TemplateExpFileHeader* tmpl = (TemplateExpFileHeader*)&model->records[motionType];
    int phaseCount = tmpl->phaseCount;
    f32 ratio, endMinimum, phaseStart, phaseEnd, minimumRatio, maximumRatio, currentFOV;
    f32 minimumFOV, maximumFOV;
    minimumRatio = 0.0f;
    maximumRatio = 1.0f;
    getFOVRange(params, &minimumFOV, &maximumFOV, params->fovDistance[0]);
    switch (params->motion) {
    case WAZA_POSITION_DOLLY:
    case WAZA_POSITION_OVERVIEW:
    case WAZA_POSITION_MODEL_SIDE: {
        int mask;
        if (flags & WAZA_CAMERA_CLOSE) mask = WAZA_CAMERA_FOV_NARROW;
        else if (flags & WAZA_CAMERA_WIDE) mask = WAZA_CAMERA_FOV_WIDE;
        else mask = WAZA_CAMERA_FOV_MIDDLE;
        selectFOVRatio(mask, &minimumRatio, &maximumRatio);
        ratio = minimumRatio + (maximumRatio - minimumRatio) * HSD_Randf();
        f32 fov = minimumFOV + ratio * (maximumFOV - minimumFOV);
        gCurrentFOV = gFOVlist[0].startFov = gFOVlist[0].endFov = gFOVlist[1].startFov = gFOVlist[1].endFov = fov;
        gCurrentFOVTime = gFOVlist[0].startTime = gFOVlist[0].endTime = gFOVlist[1].startTime = gFOVlist[1].endTime = tmpl->times[0] * duration;
        cameraSetFov(fov);
        break;
    }
    default: {
        bool attack = motionType != MODEL_MOTION_DEFENSE_FIRST && motionType != MODEL_MOTION_DEFENSE_SECOND;
        CameraPattern* pattern = wazaSequenceCameraGetPattern(attack, flags);
        CameraPatternEntry* shot = pattern->entry;
        selectFOVRatio(shot->startMask, &minimumRatio, &maximumRatio);
        ratio = minimumRatio + (maximumRatio - minimumRatio) * HSD_Randf();
        f32 fov = minimumFOV + ratio * (maximumFOV - minimumFOV);
        gCurrentFOV = gFOVlist[0].startFov = gFOVlist[0].endFov = gFOVlist[1].startFov = gFOVlist[1].endFov = fov;
        gCurrentFOVTime = gFOVlist[0].startTime = gFOVlist[0].endTime = gFOVlist[1].startTime = gFOVlist[1].endTime = tmpl->times[0] * duration;
        cameraSetFov(fov);
        if (phaseCount > 2) {
            currentFOV = fov;
            phaseEnd = tmpl->times[0];
            for (int i = 0; i < 2; ++i, ++shot) {
                phaseStart = phaseEnd;
                phaseEnd = tmpl->times[i + 1];
                if (phaseStart == phaseEnd) {
                    gFOVlist[i].startTime = phaseStart * duration;
                    gFOVlist[i].endTime = phaseStart * duration;
                    gFOVlist[i].startFov = currentFOV;
                    gFOVlist[i].endFov = currentFOV;
                } else {
                    switch (shot->kind) {
                    case WAZA_CAMERA_FOV_ZOOM_IN:
                    case WAZA_CAMERA_FOV_ZOOM_OUT: {
                        f32 zoomDuration = _wazaSequenceCameraSelectDuration(shot->durationMode, shot->chance, phaseEnd - phaseStart);
                        f32 endMaximum;
                        getFOVRange(params, &endMinimum, &endMaximum, params->fovDistance[i + 1]);
                        selectFOVRatio(shot->endMask, &minimumRatio, &maximumRatio);
                        ratio = minimumRatio + (maximumRatio - minimumRatio) * HSD_Randf();
                        f32 zoomStart, zoomEnd;
                        f32 endFOV = endMinimum + ratio * (endMaximum - endMinimum);
                        if (shot->order == WAZA_CAMERA_ZOOM_END) {
                            zoomEnd = phaseEnd;
                            zoomStart = phaseEnd - zoomDuration;
                        } else {
                            zoomStart = phaseStart;
                            zoomEnd = phaseStart + zoomDuration;
                        }
                        gFOVlist[i].startTime = zoomStart * duration;
                        gFOVlist[i].endTime = zoomEnd * duration;
                        gFOVlist[i].startFov = currentFOV;
                        gFOVlist[i].endFov = endFOV;
                        currentFOV = endFOV;
                        break;
                    }
                    case WAZA_CAMERA_FOV_NONE:
                    case WAZA_CAMERA_FOV_HOLD:
                    case WAZA_CAMERA_FOV_HOLD_ANY:
                    default:
                        gFOVlist[i].startTime = phaseStart * duration;
                        gFOVlist[i].endTime = phaseEnd * duration;
                        gFOVlist[i].startFov = currentFOV;
                        gFOVlist[i].endFov = currentFOV;
                        break;
                    }
                }
            }
        }
        break;
    }
    }
}

void _wazaSequenceCameraDoDollyPosition(TemplateExpFileHeader *record, wazaSequenceCameraParams *params, f32 speed, bool flip) {
    f32 duration;
    f32 zoomInChance;
    bool inward;
    f32 moveStart;
    f32 moveEnd;
    f32 roll;
    f32 half;
    f32 sample12;
    f32 lo12;
    f32 diff12;
    f32 distanceA;
    f32 distanceFar;
    f32 sample13;
    f32 lo13;
    f32 diff13;
    f32 distanceB;
    f32 distanceNear;
    f32 height;
    f32 sample14;
    f32 lo14;
    f32 diff14;
    f32 sample15;
    f32 lo15;
    f32 diff15;
    f32 rotation;
    f32 sample16;
    f32 a16;
    f32 diff16;
    f32 sample17;
    f32 a17;
    f32 diff17;
    GSvec position;
    GSvec target;
    f32 heightSquared;
    f32 middle;
    f32 zoomOutChance;
    zoomOutChance = 0.5f;
    zoomInChance = 0.75f;
    duration = record->times[record->phaseCount - 1];
    duration *= speed;
    if (HSD_Randf() <= 0.7f) {
        zoomOutChance = 0.3f;
        inward = true;
        zoomInChance = 0.65f;
    } else {
        inward = false;
    }
    roll = HSD_Randf();
    if (roll < zoomOutChance) {
        moveEnd = duration;
        moveStart = 0.0f;
    } else if (roll < zoomInChance) {
        moveStart = 0.0f;
        moveEnd = duration * HSD_Randf();
        half = 0.5f * duration;
        if (moveEnd < half) moveEnd = half;
    } else {
        moveStart = duration * HSD_Randf();
        half = 0.5f * duration;
        if (moveStart > half) moveStart = half;
        moveEnd = duration;
    }
    sample12 = HSD_Randf();
    lo12 = params->distanceMin;
    diff12 = params->distanceMax - lo12;
    distanceA = diff12 * sample12 + lo12;
    distanceFar = distanceA;
    sample13 = HSD_Randf();
    lo13 = params->distanceMin;
    diff13 = params->distanceMax - lo13;
    distanceB = diff13 * sample13 + lo13;
    distanceNear = distanceB;
    if (inward) {
        if (distanceA < distanceNear) {
            distanceNear = distanceA;
            distanceFar = distanceB;
        }
        sample14 = HSD_Randf();
        lo14 = params->heightMin;
        diff14 = params->heightMax - lo14;
        height = diff14 * sample14 + lo14;
    } else {
        if (distanceA > distanceNear) {
            distanceNear = distanceA;
            distanceFar = distanceB;
        }
        sample15 = HSD_Randf();
        lo15 = params->heightMin;
        diff15 = params->heightMax - lo15;
        height = diff15 * sample15 + lo15;
    }
    if (flip) {
        sample16 = HSD_Randf();
        a16 = params->rotationA;
        diff16 = params->rotationB - a16;
        rotation = (params->baseRotation - a16) - diff16 * sample16;
    } else {
        sample17 = HSD_Randf();
        a17 = params->rotationA;
        diff17 = params->rotationB - a17;
        rotation = diff17 * sample17 + (params->baseRotation + a17);
    }
    cameraSetDistance(1.25f * distanceFar);
    cameraSetHeight(height);
    cameraSetRotY(rotation);
    cameraUpdate();
    cameraGetPosition(&position);
    cameraGetTargetPos(&target);
    PSVECSubtract(&position, &target, &position);
    position.param2 = 0.0f;
    PSVECScale(&position, &position, distanceNear / distanceFar);
    position.param2 = height;
    PSVECAdd(&position, &target, &position);
    moveEnd = moveEnd - moveStart;
    cameraMovePosition(7, &position, moveEnd);
    cameraMovePositionAcc(moveEnd * (0.1f / (f32)GSgfxVideoGetVsyncRate()));
    heightSquared = height * height;
    params->fovDistance[0] = hsdSqrt(distanceFar * distanceFar + heightSquared);
    middle = 0.5f * (distanceFar + distanceNear);
    params->fovDistance[1] = hsdSqrt(middle * middle + heightSquared);
    params->fovDistance[2] = hsdSqrt(distanceNear * distanceNear + heightSquared);
}

void _wazaSequenceCameraDoPosition(ModelSequence* model, wazaSequenceCameraParams* params, f32 durationScale, bool reverse)
{
    TemplateExpFileHeader* tmpl = (TemplateExpFileHeader*)&model->records[model->wazaIndex];
    u8 lockTargetHeight;
    if (tmpl->flags & TEMPLATE_EXP_LOCK_TARGET_HEIGHT) {
        lockTargetHeight = 1;
    } else {
        lockTargetHeight = 0;
    }
    cameraLockYTarget(lockTargetHeight);
    switch (params->motion) {
    case WAZA_POSITION_DOLLY:
        _wazaSequenceCameraDoDollyPosition(tmpl, params, durationScale, reverse);
        break;
    case WAZA_POSITION_SWEEP: {
        f32 distance, height, travel, duration, squaredDistance;
        duration = tmpl->times[tmpl->phaseCount - 1];
        duration *= durationScale;
        travel = 25.0f + 10.0f * HSD_Randf();
        height = 1.0f + 9.0f * HSD_Randf();
        distance = 20.0f + 30.0f * HSD_Randf();
        cameraSetDistance(distance);
        cameraSetHeight(height);
        cameraSetRotY(0.0f);
        cameraUpdate();
        GSvec position;
        cameraGetPosition(&position);
        if (reverse) position.param1 += 10.0f;
        else position.param1 -= 10.0f;
        cameraSetPosition(&position);
        if (reverse) position.param1 += travel;
        else position.param1 -= travel;
        cameraMovePosition(7, &position, duration);
        cameraMovePositionAcc(duration * (0.1f / GSgfxVideoGetVsyncRate()));
        squaredDistance = travel * travel + height * height;
        params->fovDistance[0] = hsdSqrt(squaredDistance);
        params->fovDistance[2] = hsdSqrt(distance * distance + squaredDistance);
        params->fovDistance[1] = 0.5f * (params->fovDistance[0] + params->fovDistance[2]);
        break;
    }
    case WAZA_POSITION_ORBIT: {
        f32 duration, distance, height, endYaw, startYaw, random;
        duration = tmpl->times[tmpl->phaseCount - 1];
        duration *= durationScale;
        random = HSD_Randf();
        f32 distanceRange = params->distanceMax - params->distanceMin;
        distance = distanceRange * random + params->distanceMin;
        random = HSD_Randf();
        f32 heightRange = params->heightMax - params->heightMin;
        height = heightRange * random + params->heightMin;
        if (reverse) {
            random = HSD_Randf();
            f32 startYawRange = params->rotationB - params->rotationA;
            startYaw = (params->baseRotation - params->rotationA) - startYawRange * random;
            random = HSD_Randf();
            f32 endYawRange = params->rotationB - params->rotationA;
            endYaw = (params->baseRotation - params->rotationA) - endYawRange * random;
        } else {
            random = HSD_Randf();
            f32 startYawRange = params->rotationB - params->rotationA;
            startYaw = startYawRange * random + (params->baseRotation + params->rotationA);
            random = HSD_Randf();
            f32 endYawRange = params->rotationB - params->rotationA;
            endYaw = endYawRange * random + (params->baseRotation + params->rotationA);
        }
        if (startYaw > endYaw) {
            f32 savedYaw = startYaw;
            startYaw = endYaw;
            endYaw = savedYaw;
        }
        cameraSetDistance(1.25f * distance);
        cameraSetHeight(height);
        cameraSetRotY(startYaw);
        cameraUpdate();
        cameraMoveRotationXYZ(7, 0.0f, endYaw, 0.0f, duration);
        cameraMoveRotationAcc(duration * (0.1f / GSgfxVideoGetVsyncRate()));
        params->fovDistance[0] = params->fovDistance[1] = params->fovDistance[2] = hsdSqrt(distance * distance + height * height);
        break;
    }
    case WAZA_POSITION_HOLD: {
        f32 yaw, duration, distance, height, random;
        duration = tmpl->times[tmpl->phaseCount - 1];
        duration *= durationScale;
        random = HSD_Randf();
        f32 distanceRange = params->distanceMax - params->distanceMin;
        distance = distanceRange * random + params->distanceMin;
        random = HSD_Randf();
        f32 heightRange = params->heightMax - params->heightMin;
        height = heightRange * random + params->heightMin;
        if (reverse) {
            random = HSD_Randf();
            f32 yawRange = params->rotationB - params->rotationA;
            yaw = (params->baseRotation - params->rotationA) - yawRange * random;
        } else {
            random = HSD_Randf();
            f32 yawRange = params->rotationB - params->rotationA;
            yaw = yawRange * random + (params->baseRotation + params->rotationA);
        }
        cameraSetDistance(1.25f * distance);
        cameraSetHeight(height);
        cameraSetRotY(yaw);
        cameraUpdate();
        GSvec position;
        cameraGetPosition(&position);
        cameraMovePosition(7, &position, duration);
        params->fovDistance[0] = params->fovDistance[1] = params->fovDistance[2] = hsdSqrt(distance * distance + height * height);
        break;
    }
    case WAZA_POSITION_OVERVIEW: {
        f32 yaw, duration;
        duration = tmpl->times[tmpl->phaseCount - 1];
        if (reverse) yaw = params->baseRotation - 3.1415927f * 0.15f;
        else yaw = 3.1415927f * 0.15f + params->baseRotation;
        cameraSetDistance(110.0f);
        cameraSetHeight(25.0f);
        cameraSetRotY(yaw);
        cameraUpdate();
        GSvec position;
        cameraGetPosition(&position);
        cameraMovePosition(7, &position, duration);
        params->fovDistance[0] = params->fovDistance[1] = params->fovDistance[2] = hsdSqrt(110.0f * 110.0f + 25.0f * 25.0f);
        break;
    }
    case WAZA_POSITION_MODEL_SIDE: {
        f32 yaw, distance, duration, height, random, size;
        duration = tmpl->times[tmpl->phaseCount - 1];
        duration *= durationScale;
        switch (model->modelSize) {
        case -2: case -1: size = 0.875f; break;
        case 1: size = 1.4f; break;
        case 2: size = 1.8f; break;
        case 3: size = 3.0f; break;
        default: size = 1.0f; break;
        }
        distance = 50.0f * size;
        random = HSD_Randf();
        f32 heightRange = params->heightMax - params->heightMin;
        height = heightRange * random + params->heightMin;
        if (reverse) yaw = params->baseRotation - 0.017453292f * 45.0f;
        else yaw = 0.017453292f * 45.0f + params->baseRotation;
        cameraSetDistance(1.25f * distance);
        cameraSetHeight(height);
        cameraSetRotY(yaw);
        cameraUpdate();
        GSvec position;
        cameraGetPosition(&position);
        cameraMovePosition(7, &position, duration);
        params->fovDistance[0] = params->fovDistance[1] = params->fovDistance[2] = hsdSqrt(distance * distance + height * height);
        break;
    }
    }
}
