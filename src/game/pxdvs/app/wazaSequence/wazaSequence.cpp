#include <game/pxdvs/app/wazaSequence/wazaSequencePrivate.hpp>
#include <dolphin/os/OSFastCast.h>

struct WazaModelState {
    ModelSequence* model;
    GSmodel* handle;
};

struct WazaRenderLayer {
    s32 id;
};

static const WazaRenderLayer wazaAnimationLayer = {4};
static const WazaRenderLayer defaultModelLayer = {2};

static const struct WazaTimeOrigin {
    f32 time;
} wazaTimeOrigin = {0.0f};

static f32 distmtx[2][3] = {{0,0,0},{0,0,0}};
static inline ModelSequence *AsModel(NullSequence *sequence) {
    if (sequence->type == 1) return (ModelSequence *)sequence;
    return 0;
}
static inline u8 *AlignData(u8 *data) { return (u8 *)(((u32)data + 31) & ~31U); }
static inline f32 WazaTime(WazaSequence *waza,u8 phase) {
    NullSequence *owner = waza->sequence;
    if (owner->type == 1) return wazaSequenceSysGetWazaTime((ModelSequence *)owner,waza,phase);
    return wazaSequenceSysNullGetWazaTime(waza,phase);
}
static inline void ResetDistortion(f32 scale) {
    distmtx[1][1] = scale;
    distmtx[0][1] = scale;
    for (GSgfxLayer *layer=GSgfxLayerGetLayerList();layer!=0;layer=layer->next) {
        if (layer->kind == 1) layer->SetDistortionParams(distmtx,0);
    }
}

static inline void StopEntries(SequenceEntry *e) {
    for (;e!=0;e=e->next) e->Stop(true);
}
static inline void ApplyStopInline(WazaSequence *w) {
    w->stopped = 0;
    if (w->active != 0) {
        if (g_LastStartedWaza == w) g_LastStartedWaza = 0;
        ModelSequence *model = AsModel(w->sequence);
        if (model != 0) {
            GSmodel* handle = model->model;
            if (w->flags & 0x08000000) GSmodelLinkToGSparticleBank(handle,model->particleBank);
            if (model->isPokemon == 0) model->DoDefaultAnimation(ANIM_TYPE_1,false);
            if ((w->flags & 2) && g_EnableModelLayerChange != 0) {
                WazaRenderLayer layer = defaultModelLayer;
                GSmodelSetRenderLayer(handle, 1, &layer.id);
            }
        }
        StopEntries(w->entries);
        ResetDistortion(0.5f);
        w->active = 0;
        w->ended = 0;
    }
}

bool WazaSequence::Load(u8 *data,unsigned long group,unsigned long id) {
    MainSequenceEntry main(0,&data);
    wazaSequenceSysGetResID();
    WazaSequenceData *header=(WazaSequenceData *)data;
    data+=sizeof(WazaSequenceData);
    u16 count=header->entryCount-1;
    data=AlignData(data);
    header->camera=0;
    if ((s32)header->cameraSize != 0) {
        void *archive=::operator new(0x44);
        if (archive != 0) {
            header->camera=archive;
            HSD_ArchiveParse(archive,data,header->cameraSize);
        }
        data += (header->cameraSize+31)&~31U;
    }
    if (count != 0) {
        for (u16 i=0;i<count;++i) {
            switch (*(u32 *)(data+4)) {
            case 1:if (!CameraEntry::Load(&data)) return false;break;
            case 2:if (!ModelEntry::Load(&data)) return false;break;
            case 3:if (!ParticleEntry::Load(&data)) return false;break;
            case 4:if (!EffectEntry::Load(&data)) return false;break;
            case 5:if (!SoundEntry::Load(&data)) return false;break;
            case 6:if (!EventEntry::Load(&data)) return false;break;
            case 7:if (!LensFlareEntry::Load(&data)) return false;break;
            default:return false;
            }
        }
    }
    return true;
}

void WazaSequence::Unload(u8 *data) {
    MainSequenceEntry main(0,&data);
    WazaSequenceData *header=(WazaSequenceData *)data;
    data+=sizeof(WazaSequenceData);
    u16 count=header->entryCount-1;
    data=AlignData(data);
    if (header->camera != 0) {
        ::operator delete(header->camera);
        header->camera=0;
    }
    if ((s32)header->cameraSize != 0) data += (header->cameraSize+31)&~31U;
    if (count != 0) {
        for (u16 i=0;i<count;++i) {
            switch (*(u32 *)(data+4)) {
            case 1:CameraEntry::Unload(&data);break;
            case 2:ModelEntry::Unload(&data);break;
            case 3:ParticleEntry::Unload(&data);break;
            case 4:EffectEntry::Unload(&data);break;
            case 5:SoundEntry::Unload(&data);break;
            case 6:EventEntry::Unload(&data);break;
            case 7:LensFlareEntry::Unload(&data);break;
            }
        }
    }
}

WazaSequence::WazaSequence(NullSequence *owner,u16 id,u8 moveKind,u8 variant) {
    time=wazaTimeOrigin.time;startOffset=wazaTimeOrigin.time;flags=0;wazaId=0;kind=0;failed=0;resId=0;
    entryCount=0;index=0;active=0;ended=0;field16=0;stopped=0;
    cameraResource=0;entries=0;sequence=0;next=0;previous=0;
    if (owner == 0) {failed=1;return;}
    if (moveKind == 0) {failed=1;return;}
    ModelSequence *model = owner->type == 1 ? (ModelSequence *)owner : 0;
    u16 resource=wazaSequenceSysGetResourceID(model,id,moveKind,variant);
    if (resource == 0) {failed=1;return;}
    u32 group=waza_resource_data[resource].group;
    u32 resourceId=waza_resource_data[resource].id;
    if (group == 0 || resourceId == 0) {failed=1;return;}
    u8 *data=(u8 *)wazaSequenceSysLoadResource(group,resourceId);
    resId=group;
    if (data == 0) {failed=1;return;}
    wazaId=id;kind=moveKind;
    owner->Add(this);
    if (!LoadData(data)) failed=2;
}

WazaSequence::~WazaSequence() {
    if (active != 0) ApplyStopInline(this);
    if (entries != 0) delete entries;
    if (cameraResource != 0) GSresFreeResource(20000,cameraResource);
    wazaSequenceSysFreeWazaResource(this);
    if (sequence != 0) sequence->Remove(this);
}

s32 WazaSequence::GetNumVariations(u16 id,u16 kind) {
    s32 count=0;
    if (kind == 0) return 0;
    if (kind == 4) {
        if (id == 0 || id >= waza_generic_wzx_data_number) return 0;
        if (waza_generic_wzx_data[id] != 0) count=1;
    } else {
        u16 index=kind-1;
        WazaExtEntry *ext=waza_ext_wzx_data;
        if (id == 0 || id >= waza_wzx_data_number) return 0;
        if (waza_wzx_data[id][index] != 0) count=1;
        for (u32 i=0;i<waza_ext_wzx_data_number;++i,++ext) {
            if (ext->wazaId == id && ext->res[index] != 0) ++count;
        }
    }
    return count;
}

void WazaSequence::SetRenderCamera(_GScamera *camera) {
    for (SequenceEntry *entry=entries;entry!=0;entry=entry->next) {
        bool active=false;
        s32 state = entry->state;
        if (state == 1 || state == 3) active=true;
        if (active) entry->SetRenderCamera(camera);
    }
}

#pragma push
#pragma opt_propagation off
void WazaSequence::Start(bool camera) {
    WazaModelState state;

    if (active != 0) ApplyStop();
    wazaSequenceSysApplyStop();
    SequenceEntry* entry = entries;
    state.model = AsModel(sequence);
    if (state.model != 0) {
        state.handle = state.model->model;
        state.model->LinkWithWazaSequence(this);
        if (state.model->isPokemon != 0 && kind == 2) wazaSequenceSysResetAnimationExcept(state.model);
        if (flags & 0x80000000) state.model->DestroyParticles(!(flags & 0x8000), false);
        if (flags & 0x08000000) GSmodelLinkToGSparticleBank(state.handle, 0);
        state.model->ModelMotionStart();
        if ((flags & 2) && g_EnableModelLayerChange != 0) {
            WazaRenderLayer layer = wazaAnimationLayer;
            GSmodelSetRenderLayer(state.handle, 1, &layer.id);
        }
        if (camera) battleCameraStartWaza(this);
        if (flags & 0x04000000) battleGridHideModelsExcept(state.model);
    }
    active = 1;
    for (; entry != 0; entry = entry->next) entry->state = 0;

    f32 scale = 0.5f * distortion;
    distmtx[1][1] = scale;
    distmtx[0][1] = scale;
    for (GSgfxLayer* layer = GSgfxLayerGetLayerList(); layer != 0; layer = layer->next) {
        if (layer->kind == 1) layer->SetDistortionParams(distmtx, 0);
    }

    time = wazaTimeOrigin.time;
    ended = 0;
    g_LastStartedWaza = Update(wazaTimeOrigin.time) ? this : 0;
}
#pragma pop

void WazaSequence::ApplyStop() {
    WazaModelState state;

    stopped = 0;
    if (active != 0) {
        if (g_LastStartedWaza == this) g_LastStartedWaza = 0;
        state.model = AsModel(sequence);
        if (state.model != 0) {
            state.handle = state.model->model;
            if (flags & 0x08000000) GSmodelLinkToGSparticleBank(state.handle, state.model->particleBank);
            if (state.model->isPokemon == 0) state.model->DoDefaultAnimation(ANIM_TYPE_1, false);
            if ((flags & 2) && g_EnableModelLayerChange != 0) {
                WazaRenderLayer layer = defaultModelLayer;
                GSmodelSetRenderLayer(state.handle, 1, &layer.id);
            }
        }
        for (SequenceEntry* entry = entries; entry != 0; entry = entry->next) entry->Stop(true);
        ResetDistortion(0.5f);
        active = 0;
        ended = 0;
    }
}

bool WazaSequence::Update(f32 delta) {
    SequenceEntry *entry;
    s32 pending=0;
    entry=entries;
    s32 running=0;
    time += delta;
    if (WazaTime(this,3) > time) running=1;
    ModelSequence *model=AsModel(sequence);
    if (model != 0) {
        if ((model->flags & 8) != 8 && (model->flags & 16) == 16) {
            if (WazaTime(this,2) < time) return false;
        }
        if (model->animationActive != 0 && (model->flags & 4) != 4) ++running;
    }
    for (;entry!=0;entry=entry->next) {
        switch (entry->state) {
        case 2:break;
        case 0:
            if (entry->startTime <= 0.00001f+time) {
                if (entry->Start()) ++running;
                else entry->state=-1;
            } else {
                entry->time=entry->startTime;
                ++pending;
            }
            break;
        case 1:
            if (!entry->Update(delta)) entry->Stop(false);
            else ++running;
            break;
        case 3:
            if (!entry->Update(delta)) entry->Stop(false);
            break;
        }
    }
    if (running+pending == 0) return false;
    return ended == 0;
}

SequenceEntry *WazaSequence::GetEntryFromID(u8 id) {
    SequenceEntry *entry=entries;
    while (entry!=0) {
        if (entry->id == id) return entry;
        entry=entry->next;
    }
    return entry;
}

s32 WazaSequence::IsImpactPoint(u8 phase) {
    if (phase == 4) return active != 0 ? 0 : 1;
    return time >= WazaTime(this,phase);
}

bool WazaSequence::LoadData(u8 *data) {
    MainSequenceEntry main(this,&data);
    if (sequence == 0) return false;
    WazaSequenceData *header = (WazaSequenceData *)data;
    data += sizeof(WazaSequenceData);
    entryCount = header->entryCount - 1;
    index = header->index;
    u16 rawDistortion;
    if (header->version >= 6) { rawDistortion = header->distortion; distortion = __OSu16tof32(&rawDistortion) / 65535.0f; }
    else distortion=1.0f;
    ModelSequence *model = AsModel(sequence);
    if (model != 0) {
        switch (index) {
        case 11:
            if (model->animationCount < index) index=0;
            break;
        case 12:
        case 13:
        case 14:
        case 15:
            if (model->animationCount < index) index=1;
            break;
        }
    }
    flags=header->flags;
    field16=header->fieldC;
    data=AlignData(data);
    if (header->version <= 3) flags |= 0x78;
    if (header->version <= 5) flags &= 0xFFE07FFF;
    if (header->camera != 0) {
        s32 resource=wazaSequenceSysGetResID();
        loadCamera(header->camera,20000,resource);
        GSresIsUniqueID(20000,resource,0);
        if (GSresGetResource(20000,resource) != 0) cameraResource=resource;
        data += (header->cameraSize+31)&~31U;
    } else cameraResource=0;
    if (entryCount != 0) {
        for (u16 i=0;i<entryCount;++i) {
            SequenceEntry *entry;
            switch (*(u32 *)(data+4)) {
            case 1:entry=new CameraEntry(this,&data);break;
            case 2:entry=new ModelEntry(this,&data);break;
            case 3:entry=new ParticleEntry(this,&data);break;
            case 4:entry=new EffectEntry(this,&data);break;
            case 5:entry=new SoundEntry(this,&data);break;
            case 6:entry=new EventEntry(this,&data);break;
            case 7:entry=new LensFlareEntry(this,&data);break;
            default:return false;
            }
            entry->Link();
        }
        SequenceEntry *entry=entries;
        startOffset=wazaTimeOrigin.time;
        for (;entry!=0;entry=entry->next) {
            if (entry->startTime < startOffset) startOffset=entry->startTime;
        }
        if (startOffset < wazaTimeOrigin.time) {
            startOffset=-startOffset;
            for (SequenceEntry *entry=entries;entry!=0;entry=entry->next) {
                entry->startTime += startOffset;
                entry->time += startOffset;
            }
        }
    }
    return true;
}

extern "C" {

void WazaSequence_Start(void *arg,bool camera) {
    WazaSequence *waza=(WazaSequence*)arg;
    if (waza != 0 && wazaSequenceSysIsValidWaza(waza)) waza->Start(camera);
}

void WazaSequence_Stop(WazaSequence *waza) {
    if (waza != 0 && wazaSequenceSysIsValidWaza(waza)) waza->stopped=1;
}

void WazaSequence_Free(WazaSequence *waza) {
    if (waza != 0 && wazaSequenceSysIsValidWaza(waza)) delete waza;
}

WazaSequence *Sequence_LoadWaza(NullSequence *sequence,u16 id,u8 kind,u8 variant) {
    struct { WazaSequence* value; } result;
    result.value = new WazaSequence(sequence,id,kind,variant);
    if (result.value == 0) result.value = 0;
    else if (result.value->failed != 0) {
        delete result.value;
        result.value = 0;
    }
    return result.value;
}

s32 WazaSequence_IsActive(WazaSequence *waza) {
    if (waza == 0) return 0;
    if (wazaSequenceSysIsValidWaza(waza)) {
        s32 result = 0;
        if (waza->active != 0 && waza->stopped == 0) result = 1;
        return result;
    }
    return 0;
}

}
