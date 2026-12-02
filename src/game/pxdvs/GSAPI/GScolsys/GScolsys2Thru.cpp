#include <game/pxdvs/GSAPI/GScolsys/GScolsys2ThruPrivate.hpp>
enum { GSCOLSYS2_THRU_EDGE_0_FLAG = 1, GSCOLSYS2_THRU_EDGE_1_FLAG = 2, GSCOLSYS2_THRU_EDGE_2_FLAG = 4 };

static inline bool checkThruFace(Vec* normal, Vec* triangle, GSvec* position, f32 radiusSquared)
{
    Vec closest;
    if (GScolsy2UtilGetSidePlanePoint(normal, triangle, (Vec*)position) < 0.0f) {
        return false;
    }
    GScolsy2UtilGetCpPlanePoint(&closest, normal, triangle, (Vec*)position);
    if (PSVECSquareDistance((const Vec *)&closest, (const Vec *)position) >= radiusSquared) {
        return false;
    }
    if (!(u8)GScolsy2UtilChkInTri(&closest, triangle, normal)) {
        return false;
    }
    return true;
}

static inline bool checkThruEdge(Vec* normal, Vec* triangle, GSvec* position, f32 radiusSquared, u16 flags)
{
    Vec closest;
    u16 edgeMask[3] = {GSCOLSYS2_THRU_EDGE_0_FLAG, GSCOLSYS2_THRU_EDGE_1_FLAG, GSCOLSYS2_THRU_EDGE_2_FLAG};
    if (GScolsy2UtilGetSidePlanePoint(normal, triangle, (Vec*)position) < 0.0f) {
        return false;
    }
    for (s32 edge = 0; edge < 3; edge++) {
        if (!(flags & edgeMask[edge])) {
            continue;
        }
        s32 next = edge + 1;
        if (next >= 3) {
            next = 0;
        }
        f32 parameter = GScolsys2UtilGetCpLinePoint(&closest, &triangle[edge], &triangle[next], (Vec*)position);
        if (parameter < 0.0f || parameter > 1.0f) {
            continue;
        }
        if (PSVECSquareDistance((const Vec *)&closest, (const Vec *)position) < radiusSquared) {
            return true;
        }
    }
    return false;
}

static inline bool checkThruVertex(Vec* normal, Vec* triangle, GSvec* position, f32 radiusSquared, u16 flags)
{
    u16 pointMask[3] = {GSCOLSYS2_THRU_EDGE_0_FLAG, GSCOLSYS2_THRU_EDGE_1_FLAG, GSCOLSYS2_THRU_EDGE_2_FLAG};
    if (GScolsy2UtilGetSidePlanePoint(normal, triangle, (Vec*)position) < 0.0f) {
        return false;
    }
    for (s32 vertex = 0; vertex < 3; vertex++) {
        s32 previous = vertex + 2;
        if (previous >= 3) {
            previous -= 3;
        }
        if (!(flags & pointMask[vertex]) || !(flags & pointMask[previous])) {
            continue;
        }
        if (PSVECSquareDistance((const Vec *)&triangle[vertex], (const Vec *)position) < radiusSquared) {
            return true;
        }
    }
    return false;
}


static inline void copyEvent(ThruEvent *out,Vec *vertices,Vec *normal,u16 id) {
    for(s32 i=0;i<3;i++) *(Vec *)&out->vertices[i]=vertices[i];
    out->normal=*normal;
    out->eventID=id;
}
static inline void copyEvent(ThruEvent *out,ThruEvent *in) {
    for(s32 i=0;i<3;i++) *(Vec *)&out->vertices[i]=*(Vec *)&in->vertices[i];
    out->normal=in->normal;
    out->eventID=in->eventID;
}
static inline u8 segmentContact(Vec *crossing,f32 *rate,Vec *normal,Vec *vertices,GSvec *start,GSvec *end) {
    if(!GScolsys2UtilGetCpPlaneLine(crossing,rate,normal,vertices,(Vec *)start,(Vec *)end)) return 0;
    if(*rate<0.0f || *rate>1.0f) return 0;
    if(!GScolsy2UtilChkInTri(crossing,vertices,normal)) return 0;
    return 1;
}
static s32 getMdlEventListPass(GSvec *start,GSvec *end,CCD_THRUMDL_HEAD *model,GSmtx *matrix,GSmtx *rotation,ThruEvent *events) {
    Vec triangle[3],normal,direction,crossing;
    f32 rate;
    ThruEvent *output;
    ThruPolygon *polygon;
    u32 i;
    s32 count=0;
    PSVECSubtract((Vec *)end,(Vec *)start,&direction);
    polygon=model->polygons;
    output=events;
    for(i=0;i<model->count && count<4;i++,polygon++) {
        ThruEvent *existing=events;
        s32 duplicate;
        for(duplicate=0;duplicate<count;existing++,duplicate++) if(polygon->eventID==existing->eventID) break;
        if(duplicate<count) continue;
        PSMTXMultVec(rotation->m,&polygon->normal,&normal);
        if(PSVECDotProduct(&normal,&direction)>=0.0f) continue;
        s32 j;
        for(j=0;j<3;j++) PSMTXMultVec(matrix->m,&((Vec *)polygon)[j],&triangle[j]);
        if(segmentContact(&crossing,&rate,&normal,triangle,start,end)) {
            count++;
            copyEvent(output,triangle,&normal,polygon->eventID);
            output++;
        }
    }
    return count;
}
static inline u8 checkStaticThruPass(GSvec* start, GSvec* end, Vec* normal, Vec* triangle) {
    Vec crossing;
    f32 parameter;
    if (!GScolsys2UtilGetCpPlaneLine((Vec*)&crossing, &parameter, normal, triangle, (Vec*)start, (Vec*)end)) return 0;
    if (parameter < 0.0f || parameter > 1.0f) return 0;
    if (!GScolsy2UtilChkInTri((Vec*)&crossing, triangle, normal)) return 0;
    return 1;
}
inline void appendStaticThruPassTrigger(GSvec* start, GSvec* end, Vec* direction,
                                         ThruPolygon* model, ThruEvent* events,
                                         s32& eventCount)
{
    s32 duplicate;
    for (duplicate = 0; duplicate < eventCount; duplicate++) {
        if (events[duplicate].eventID == model->eventID) break;
    }
    if (duplicate < eventCount) return;
    if (PSVECDotProduct((const Vec *)&model->normal, (const Vec *)direction) >= 0.0f) return;
    Vec* normal = &model->normal;
    if (!checkStaticThruPass(start, end, normal, model->vertices)) return;
    u16 eventId = model->eventID;
    for (s32 point = 0; point < 3; point++) {
        *(Vec*)&events[eventCount].vertices[point] = model->vertices[point];
    }
    events[eventCount].normal = model->normal;
    events[eventCount].eventID = eventId;
    eventCount++;
}
inline s32 collectFixedThruPassEvents(GSvec* start, GSvec* end,
                                      CCD_THRUMDL_HEAD* head, ThruEvent* out)
{
    ThruPolygon* modelCursor;
    u32 modelIndex;
    s32 passEventCount;
    Vec travelDirection;

    passEventCount = 0;
    PSVECSubtract((const Vec *)end, (const Vec *)start, (Vec *)&travelDirection);
    modelCursor = (ThruPolygon*)head->polygons;
    for (modelIndex = 0; modelIndex < (u32)head->count && passEventCount < 4; modelIndex++, modelCursor++) {
        appendStaticThruPassTrigger(start, end, &travelDirection, modelCursor, out, passEventCount);
    }
    return passEventCount;
}
extern "C" s32 GScolsys2ThruPassEventID(GSvec* start, GSvec* end, ThruEvent* out)
{
    ThruFile* collisionFile;
    ThruObject* objectCursor;
    CCD_THRUMDL_HEAD* head;
    u32 objectIndex;
    s32 eventCount = 0;
    ThruEvent objectEvents[4];
    GSmtx objectMatrix;
    GSmtx rotationMatrix;

    collisionFile = GScolsys2GetCCDFileHead();
    if (collisionFile == 0) {
        return 0;
    }
    objectCursor = collisionFile->objects;
    for (objectIndex = 0; objectIndex < (u32)collisionFile->count && eventCount < 4; objectIndex++, objectCursor++) {
        u8 enabled;
        s32 objectEventCount;
        s32 eventIndex;

        GScolsys2GetObjEnable(objectIndex, &enabled);
        if (enabled == 0) continue;
        head = objectCursor->model;
        if (head == 0) continue;
        if (objectCursor->flags & 1) {
            GScolsys2GetObjMatrix(objectMatrix.m, objectIndex);
            GScolsys2GetObjRotMatrix(rotationMatrix.m, objectIndex);
            objectEventCount = getMdlEventListPass(start, end, head, &objectMatrix, &rotationMatrix, objectEvents);
        } else {
            objectEventCount = collectFixedThruPassEvents(start, end, head, objectEvents);
        }
        for (eventIndex = 0; eventIndex < objectEventCount && eventCount < 4; eventIndex++) {
            s32 duplicateIndex;

            for (duplicateIndex = 0; duplicateIndex < eventCount; duplicateIndex++) {
                if (out[duplicateIndex].eventID == objectEvents[eventIndex].eventID) {
                    break;
                }
            }
            if (duplicateIndex < eventCount) {
                continue;
            }
            s32 outputIndex = eventCount++;
            for (s32 point = 0; point < 3; point++) {
                out[outputIndex].vertices[point] = objectEvents[eventIndex].vertices[point];
            }
            out[outputIndex].normal = objectEvents[eventIndex].normal;
            out[outputIndex].eventID = objectEvents[eventIndex].eventID;

        }
    }
    return eventCount;
}
static inline void getThruCellBounds(GSvec* start, f32 radius, CCD_THRUMDL_HEAD* head, s32* ix0, s32* iz0, s32* ix1, s32* iz1)
{
    Vec minimum, maximum;
    minimum.x = start->x - radius;
    minimum.z = start->z - radius;
    maximum.x = start->x + radius;
    maximum.z = start->z + radius;
    (*ix0) = (s32)((minimum.x - head->originX) / head->cellWidth);

    if ((*ix0) < 0) {
        (*ix0) = 0;
    }
    (*iz0) = (s32)((minimum.z - head->originZ) / head->cellDepth);

    if ((*iz0) < 0) {
        (*iz0) = 0;
    }
    (*ix1) = (s32)((maximum.x - head->originX) / head->cellWidth);

    if ((*ix1) > head->width - 1) {
        (*ix1) = head->width - 1;
    }
    (*iz1) = (s32)((maximum.z - head->originZ) / head->cellDepth);

    if ((*iz1) > head->depth - 1) {
        (*iz1) = head->depth - 1;
    }
}

static s32 getFixedMdlEventList(GSvec* start, GSvec* end, f32 radius,
                         CCD_THRUMDL_HEAD* head, ThruEvent* out)
{
    ThruPolygon* model;
    u32 cellEntryIndex;
    ThruCell* cell;
    u32* triangleIndices;
    s32 cellX;
    enum { triggerEdgeMask = GSCOLSYS2_THRU_EDGE_0_FLAG | GSCOLSYS2_THRU_EDGE_1_FLAG | GSCOLSYS2_THRU_EDGE_2_FLAG };
    s32 minCellX;
    s32 minCellZ;
    s32 maxCellX;
    s32 maxCellZ;
    s32 eventCount;
    s32 cellZ;
    f32 radiusSquared;

    eventCount = 0;
    getThruCellBounds(start,radius,head,&minCellX,&minCellZ,&maxCellX,&maxCellZ);
    radiusSquared = radius * radius;
    for (cellZ = minCellZ; cellZ <= maxCellZ && eventCount < 4; cellZ++) {
        cell = head->cells;
        cell += minCellX + cellZ * head->width;

        for (cellX = minCellX; cellX <= maxCellX && eventCount < 4; cellX++, cell++) {
            triangleIndices = head->indices;
            triangleIndices += cell->first;

            for (cellEntryIndex = 0; cellEntryIndex < cell->count && eventCount < 4; cellEntryIndex++, triangleIndices++) {
                model = head->polygons;
                model += *triangleIndices;

                s32 duplicateIndex;
                for (duplicateIndex = 0; duplicateIndex < eventCount; duplicateIndex++) {
                    if (out[duplicateIndex].eventID == model->eventID) break;
                }
                if (duplicateIndex < eventCount) continue;
                if (PSVECDotProduct((const Vec *)&model->normal, (const Vec *)end)
                    >= 0.0f) {
                    continue;
                }
                if (!checkThruFace(&model->normal, model->vertices, start, radiusSquared)) continue;
                copyEvent(&out[eventCount], model->vertices, &model->normal, model->eventID);
                eventCount++;
            }
        }
    }
    for (cellZ = minCellZ; cellZ <= maxCellZ && eventCount < 4; cellZ++) {
        cell = head->cells;
        cell += minCellX + cellZ * head->width;

        for (cellX = minCellX; cellX <= maxCellX && eventCount < 4; cellX++, cell++) {
            triangleIndices = head->indices;
            triangleIndices += cell->first;

            for (cellEntryIndex = 0; cellEntryIndex < cell->count && eventCount < 4; cellEntryIndex++, triangleIndices++) {
                model = head->polygons;
                model += *triangleIndices;
                u16 flags = model->edgeFlags;

                if (!(flags & triggerEdgeMask)) {
                    continue;
                }
                s32 duplicateIndex;
                for (duplicateIndex = 0; duplicateIndex < eventCount; duplicateIndex++) {
                    if (out[duplicateIndex].eventID == model->eventID) break;
                }
                if (duplicateIndex < eventCount) continue;
                if (PSVECDotProduct((const Vec *)&model->normal, (const Vec *)end)
                    >= 0.0f) {
                    continue;
                }
                if (!checkThruEdge(&model->normal, model->vertices, start, radiusSquared, model->edgeFlags)) continue;
                copyEvent(&out[eventCount], model->vertices, &model->normal, model->eventID);
                eventCount++;
            }
        }
    }
    for (cellZ = minCellZ; cellZ <= maxCellZ && eventCount < 4; cellZ++) {
        cell = head->cells;
        cell += minCellX + cellZ * head->width;

        for (cellX = minCellX; cellX <= maxCellX && eventCount < 4; cellX++, cell++) {
            triangleIndices = head->indices;
            triangleIndices += cell->first;

            for (cellEntryIndex = 0; cellEntryIndex < cell->count && eventCount < 4; cellEntryIndex++, triangleIndices++) {
                model = head->polygons;
                model += *triangleIndices;
                u16 flags = model->edgeFlags;

                if (!(flags & triggerEdgeMask)) {
                    continue;
                }
                s32 duplicateIndex;
                for (duplicateIndex = 0; duplicateIndex < eventCount; duplicateIndex++) {
                    if (out[duplicateIndex].eventID == model->eventID) break;
                }
                if (duplicateIndex < eventCount) continue;
                if (PSVECDotProduct((const Vec *)&model->normal, (const Vec *)end)
                    >= 0.0f) {
                    continue;
                }
                if (!checkThruVertex(&model->normal, model->vertices, start, radiusSquared, model->edgeFlags)) continue;
                copyEvent(&out[eventCount], model->vertices, &model->normal, model->eventID);
                eventCount++;
            }
        }
    }

    return eventCount;
}

/* The same three trigger passes as getFixedMdlEventList, run against a mesh
 * that moves: every triangle is transformed into world space by mtx before it
 * is tested, and the normal by rotMtx. */
static s32 getMdlEventList(GSvec* start, GSvec* end, f32 radius, CCD_THRUMDL_HEAD* head,
                    GSmtx* mtx, GSmtx* rotMtx, ThruEvent* out)
{
    enum { triggerEdgeMask = GSCOLSYS2_THRU_EDGE_0_FLAG | GSCOLSYS2_THRU_EDGE_1_FLAG | GSCOLSYS2_THRU_EDGE_2_FLAG };
    Vec worldNormal;
    Vec worldPoints[3];
    ThruPolygon* modelCursor;
    f32 radiusSquared = radius * radius;
    s32 eventCount;
    u32 modelIndex;

    eventCount = 0;
    modelCursor = head->polygons;
    for (modelIndex = 0; modelIndex < head->count && eventCount < 4; modelIndex++, modelCursor++) {
        ThruPolygon* model = modelCursor;
        s32 vertexIndex;

        s32 duplicateIndex;
        for (duplicateIndex = 0; duplicateIndex < eventCount; duplicateIndex++) {
            if (out[duplicateIndex].eventID == model->eventID) break;
        }
        if (duplicateIndex < eventCount) continue;
        PSMTXMultVec((MtxPtr)rotMtx, (const Vec *)&model->normal, (Vec *)&worldNormal);
        if (PSVECDotProduct((const Vec *)&worldNormal, (const Vec *)end) >= 0.0f) {
            continue;
        }
        for (vertexIndex = 0; vertexIndex < 3; vertexIndex++) {
            PSMTXMultVec((MtxPtr)mtx, (const Vec *)&model->vertices[vertexIndex], (Vec *)&worldPoints[vertexIndex]);
        }
        if (!checkThruFace(&worldNormal, worldPoints, start, radiusSquared)) continue;
        copyEvent(&out[eventCount], worldPoints, &worldNormal, model->eventID);
        eventCount++;
    }
    /* Edges and vertices use the enabled edge flags. */
    for (modelIndex = 0, modelCursor = head->polygons;
         modelIndex < head->count && eventCount < 4;
         modelIndex++, modelCursor++) {
        ThruPolygon* model = modelCursor;
        u16 flags = model->edgeFlags;
        s32 vertexIndex;

        if (!(flags & triggerEdgeMask)) {
            continue;
        }
        s32 duplicateIndex;
        for (duplicateIndex = 0; duplicateIndex < eventCount; duplicateIndex++) {
            if (out[duplicateIndex].eventID == model->eventID) break;
        }
        if (duplicateIndex < eventCount) continue;
        PSMTXMultVec((MtxPtr)rotMtx, (const Vec *)&model->normal, (Vec *)&worldNormal);
        if (PSVECDotProduct((const Vec *)&worldNormal, (const Vec *)end) >= 0.0f) {
            continue;
        }
        for (vertexIndex = 0; vertexIndex < 3; vertexIndex++) {
            PSMTXMultVec((MtxPtr)mtx, (const Vec *)&model->vertices[vertexIndex], (Vec *)&worldPoints[vertexIndex]);
        }
        if (!checkThruEdge(&worldNormal, worldPoints, start, radiusSquared, model->edgeFlags)) continue;
        copyEvent(&out[eventCount], worldPoints, &worldNormal, model->eventID);
        eventCount++;
    }
    for (modelIndex = 0, modelCursor = head->polygons;
         modelIndex < head->count && eventCount < 4;
         modelIndex++, modelCursor++) {
        ThruPolygon* model = modelCursor;
        u16 flags = model->edgeFlags;
        s32 vertexIndex;

        if (!(flags & triggerEdgeMask)) continue;
        s32 duplicateIndex;
        for (duplicateIndex = 0; duplicateIndex < eventCount; duplicateIndex++) {
            if (out[duplicateIndex].eventID == model->eventID) break;
        }
        if (duplicateIndex < eventCount) continue;
        PSMTXMultVec((MtxPtr)rotMtx, (const Vec *)&model->normal, (Vec *)&worldNormal);
        if (PSVECDotProduct((const Vec *)&worldNormal, (const Vec *)end) >= 0.0f) {
            continue;
        }
        for (vertexIndex = 0; vertexIndex < 3; vertexIndex++) {
            PSMTXMultVec((MtxPtr)mtx, (const Vec *)&model->vertices[vertexIndex], (Vec *)&worldPoints[vertexIndex]);
        }
        if (!checkThruVertex(&worldNormal, worldPoints, start, radiusSquared, model->edgeFlags)) continue;
        copyEvent(&out[eventCount], worldPoints, &worldNormal, model->eventID);
        eventCount++;
    }
    return eventCount;
}
static s32 getEventList(GSvec *point,GSvec *direction,f32 radius,ThruEvent *events) {
    ThruObject *object;
    GSmtx matrix;
    ThruEvent *existing;
    u32 i;
    s32 found;
    s32 count;
    count=0;
    GSmtx rotation;
    ThruEvent *entry;
    s32 j;
    s32 duplicate;
    u8 enabled;
    ThruEvent temporary[4];
    CCD_THRUMDL_HEAD *model;
    ThruFile *head;
    head=GScolsys2GetCCDFileHead();
    i=0;
    object=head->objects;
    for(;i<head->count && count<4;i++,object++) {
        GScolsys2GetObjEnable(i,&enabled);
        if(enabled) {
            model=object->model;
            if(model) {
                if(object->flags&1) {
                    GScolsys2GetObjMatrix(matrix.m,i);
                    GScolsys2GetObjRotMatrix(rotation.m,i);
                    found=getMdlEventList(point,direction,radius,model,&matrix,&rotation,temporary);
                } else found=getFixedMdlEventList(point,direction,radius,model,temporary);
                entry=temporary;
                for(j=0;j<found && count<4;entry++,j++) {
                    existing=events;
                    for(duplicate=0;duplicate<count;existing++,duplicate++) if(existing->eventID==entry->eventID) break;
                    if(duplicate>=count) {
                        copyEvent(&events[count++],entry);
                    }
                }
            }
        }
    }
    return count;
}
extern "C" s32 GScolsys2ThruGetEventID(GSvec *start,GSvec *end,ThruEvent *events,f32 radius) {
    ThruEvent temporary[4];
    Vec direction,point;
    s32 count=0;
    if(!GScolsys2GetCCDFileHead()) return 0;
    PSVECSubtract((Vec *)end,(Vec *)start,&direction);
    f32 length=PSVECMag(&direction);
    if(length<=0.0f) return 0;
    f32 progress;
    f32 step=radius/length;
    if(step>1.0f) step=1.0f;
    progress=0.0f;
    for(;progress<1.0f && count<4;) {
        f32 t=progress+step;
        if(t>1.0f) t=1.0f;
        PSVECScale(&direction,&point,t);
        PSVECAdd(&point,(Vec *)start,&point);
        s32 found=getEventList((GSvec *)&point,(GSvec *)&direction,radius,temporary);
        ThruEvent *existing;
        ThruEvent *entry=temporary;
        for(s32 j=0;j<found && count<4;entry++,j++) {
            existing=events;
            s32 duplicate;
            for(duplicate=0;duplicate<count;existing++,duplicate++) if(entry->eventID==existing->eventID) break;
            if(duplicate>=count) {
                copyEvent(&events[count++],entry);
            }
        }
        if(step<=0.0f) break;
        progress+=step;
    }
    return count;
}
