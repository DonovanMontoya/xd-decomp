#include <game/pxdvs/GSAPI/GScolsys/GScolsys2CheckPrivate.hpp>
static bool getMdlEventList(GSvec *start, GSvec *end, GSvec *direction, CCD_CHECKMDL_HEAD *model, GSmtx *matrix, GSmtx *rotation, CCDCheckEvent *events) {
    Vec triangle[3];
    Vec normal, crossing;
    f32 rate;
    CCDCheckEvent *output = events;
    CCDCheckEvent *entry;
    u32 i;
    s32 count = 0;
    i = 0;
    entry = model->triangles;
    for (; i < model->count && count < 4; i++, entry++) {
        CCDCheckEvent *existing = events;
        s32 j;
        for (j=0; j<count; existing++, j++) if (entry->eventID == existing->eventID) break;
        if (j < count) continue;
        PSMTXMultVec(rotation->m, &entry->normal, &normal);
        if (PSVECDotProduct(&normal, (Vec *)direction) >= 0.0f) continue;
        for (s32 k = 0; k < 3; k++) PSMTXMultVec(matrix->m, (Vec *)&entry->vertices[k], &triangle[k]);
        u8 hit;
        if (!GScolsys2UtilGetCpPlaneLine(&crossing,&rate,&normal,triangle,(Vec *)start,(Vec *)end)) hit=0;
        else if (rate<0.0f || rate>1.0f) hit=0;
        else if (!GScolsy2UtilChkInTri(&crossing,triangle,&normal)) hit=0;
        else hit=1;
        if (hit) {
            u16 id = entry->eventID;
            count++;
            for (s32 v=0;v<3;v++) *(Vec *)&output->vertices[v] = triangle[v];
            output->normal = normal;
            output->eventID = id;
            output++;
        }
    }
    return count != 0;
}
static s32 getEventList(GSvec* start, GSvec* end, CCDCheckEvent* out)
{
    CCDCheckFile* collisionFile;
    CCDCheckObject* objectCursor;
    CCD_CHECKMDL_HEAD* head;
    s32 eventIndex;
    s32 duplicateIndex;
    u32 objectIndex;
    u8 objectEventCount;
    s32 eventCount;

    eventCount = 0;
    CCDCheckEvent objectEvents[4];
    GSmtx objectMatrix;
    GSmtx rotationMatrix;
    Vec direction;

    collisionFile = GScolsys2GetCCDFileHead();
    PSVECSubtract((const Vec *)end, (const Vec *)start, &direction);
    objectCursor = collisionFile->objects;
    for (objectIndex = 0; objectIndex < collisionFile->count && eventCount < 4; objectIndex++, objectCursor++) {
        u8 enabled;

        GScolsys2GetObjEnable(objectIndex, &enabled);
        if (enabled == 0) {
            continue;
        }
        head = objectCursor->checks;
        if (head == 0) {
            continue;
        }
        GScolsys2GetObjMatrix(objectMatrix.m, objectIndex);
        GScolsys2GetObjRotMatrix(rotationMatrix.m, objectIndex);
        objectEventCount = getMdlEventList(start, end, (GSvec *)&direction, head, &objectMatrix, &rotationMatrix, objectEvents);
        for (eventIndex = 0; eventIndex < objectEventCount && eventCount < 4; eventIndex++) {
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
extern "C" s32 GScolsys2CheckGetEventID(GSvec *start,GSvec *end,CCDCheckEvent *events) {
    if (!GScolsys2GetCCDFileHead()) return 0;
    if (PSVECDistance((Vec *)end,(Vec *)start) <= 0.0f) return 0;
    return getEventList(start,end,events);
}
