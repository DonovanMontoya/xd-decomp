#include <game/pxdvs/GSAPI/GSgfxM/video.hpp>
#include <game/pxdvs/GSAPI/GSparticle/peModelPrivate.hpp>
#include <dolphin/gx.h>
static u32 _primitive_instance_memory;
static inline void updatePrimitiveMemory() {
 g_particle_debug_stats.primitiveMemory-=_primitive_instance_memory;
 g_particle_debug_stats.total-=_primitive_instance_memory;
 _primitive_instance_memory=shapeGetInstancedMemorySizeAll();
 g_particle_debug_stats.primitiveMemory+=_primitive_instance_memory;
 g_particle_debug_stats.total+=_primitive_instance_memory;
}
static inline void freeModelInstance(peModelNode *node,_peModel *model) {
 if(model->flags&0x40) {shapeFreePrimitiveInstance(model->resource.primitive-1,node->instance);updatePrimitiveMemory();}
}
void peModelContainer::Stop() {
 if(active) {
  PreUpdate();active=0;
  if(model->flags&0x40) {
   peModelNode *node=(peModelNode*)nodes;
   while(node) {peModelNode *next=(peModelNode*)node->next;freeModelInstance(node,model);node=next;}
  }
  RemoveAll();
 }
}
static inline u8 modelVisible(peModelContainer *container) {
 if(!container->active)return 0;
 u32 flags=container->model->flags;
 if(!container->count)return 0;
 if(g_render_pass!=1)return 0;
 switch(((ParticleLayerState*)g_current_layer)->unk28) {
 case 2:if(flags&2)return 0;break;
 case 4:if(!(flags&2))return 0;break;
 case 3:default:return 0;
 }
 return 1;
}
static inline void setModelMatrix(ModelJObj *jobj,Mtx matrix) {
 if(!jobj)__assert("jobj.h",0x495,"jobj");
 if((u32)matrix==0)__assert("jobj.h",0x496,"mtx");
 PSMTXCopy(matrix,jobj->matrix);jobj->flags|=0x03800000;
 if(jobj) {
  if(!jobj)__assert("jobj.h",0x25d,"jobj");
  u32 flags=jobj->flags;u8 dirty=0;
  if(!(flags&0x800000)&&(flags&0x40))dirty=1;
  if(!dirty)HSD_JObjSetMtxDirtySub(jobj);
 }
}
#pragma opt_loop_invariants off
static inline void renderModelNode(peModelNode *node, _peModel *definition) {
    Mtx rotation;
    Mtx transform;
    u16 primitive;
    u32 mask;
    ModelJObj *jobj;
    PSMTXQuat(rotation, &node->world.rotation);
    PSMTXScale(transform, node->world.scale.x, node->world.scale.y, node->world.scale.z);
    PSMTXConcat(rotation, transform, transform);
    PSMTXTransApply(transform, transform, node->world.position.x, node->world.position.y, node->world.position.z);
    if (definition->flags & 0x40) {
        primitive = definition->resource.primitive - 1;
        shapeUpdate(primitive, node->life - node->time, node->instance);
        pushMult__16GSgfxMatrixStackFP5GSmtx(((ParticleLayerState *)g_current_layer)->unk19A0, transform);
        shapeRender(primitive, node->instance, ((ParticleLayerState *)g_current_layer)->unk28);
        pop__16GSgfxMatrixStackFv(((ParticleLayerState *)g_current_layer)->unk19A0);
    } else {
        jobj = reinterpret_cast<ModelJObj*>(definition->resource.jobj);
        if (jobj) {
            switch (g_render_pass) {
            case 0: mask = 1; break;
            case 1: mask = 6; break;
            default: return;
            }
            setModelMatrix(jobj, transform);
            if (definition->duration > 0.00001f) {
                f32 time = (node->life - node->time) * (f32)GSgfxVideoGetVsyncRate();
                f32 frame = (f32)fmod(time, definition->duration);
                HSD_JObjReqAnimAll(jobj, frame);
                HSD_JObjAnimAll(jobj);
                HSD_JObjDispAll(jobj, 0, mask, 0);
            }
        }
    }
}

void peModelContainer::Render() {
    if (active && modelVisible(this)) {
        if (!(model->flags & 0x40)) {
            ModelCamera *camera = GScameraGetActiveCamera();
            if (!camera) return;
            GXSetClipMode(GX_CLIP_ENABLE);
            HSD_StateInvalidate(-1);
            HSD_CObjSetCurrent(camera->camera);
            GSlightSetupLights(camera->camera);
        }
        for (peNode *node = nodes; node; node = node->next) {
            renderModelNode((peModelNode *)node, model);
        }
        if (!(model->flags & 0x40)) {
            InvalidateState__10GSgfxLayerFv(g_current_layer);
        }
        particleEngineSetDefaultRenderState(1);
    }
}
#pragma opt_loop_invariants reset
void peModelContainer::Update(f32 time) {
 if(active) {
  peModelNode *node=(peModelNode*)nodes;
  while(node) {
   peModelNode *next=(peModelNode*)node->next;
   if(!node->Update(owner,model,time)){freeModelInstance(node,model);RemoveNode(node);}
   node=next;
  }
  if(active&&(model->flags&0x10000)&&count>=2) {
   peModelNode *sorting=(peModelNode*)nodes->next;
   while(sorting) {
    f32 depth=sorting->depth;peModelNode *before=sorting,*previous=(peModelNode*)sorting->previous;
    while(previous&&previous->depth<depth){before=previous;previous=(peModelNode*)previous->previous;}
    peModelNode *next=(peModelNode*)sorting->next;
    if(before!=sorting)MoveNode(sorting,before);
    sorting=next;
   }
  }
  if(g_currentBound&&nodes)GSboundAlwaysInView(g_currentBound,1);
 }
}
u16 peModelContainer::Emit(u16 requested) {
 if(!active)return 0;
 u16 remaining=CreateNodes(requested);_EmitParams *params=g_emitParams;peNode *node=nodes;peNode *next;u16 result=remaining;
 while(remaining){next=node->next;((peModelNode*)node)->Start(owner,model,params);node=next;--remaining;++params;}
 return result;
}
peModelContainer::~peModelContainer(){g_particle_debug_stats.node-=0x24;g_particle_debug_stats.total-=0x24;}
peModelContainer::peModelContainer(peEmitterNode *emitter,_peModel *data,u16 maximum):peContainer(emitter,0x98,maximum) {model=data;g_particle_debug_stats.node+=0x24;g_particle_debug_stats.total+=0x24;}
static inline f32 modelSpline(PeSpline *spline,f32 progress) {
 if(!spline||!(spline->flags&3))return 1.0f;
 f32 difference=spline->time-progress;if(difference<0.0f)difference=-difference;
 if(difference<=0.00001f)return spline->value;
 return peSplineGetValue(spline,progress);
}
static inline s32 modelFloatClass(f32 x) {
    union {f32 value;s32 bits;} v;v.value=x;
    s32 result;
    switch(v.bits&0x7f800000) {
    case 0x7f800000:if(v.bits&0x7fffff)result=1;else result=2;break;
    case 0:if(v.bits&0x7fffff)result=5;else result=3;break;
    default:result=4;break;
    }
    return result;
}
extern "C" f32 __float_nan[];
u8 peModelNode::Update(peEmitterNode *emitter,_peModel *model,f32 delta) {
 NodeTransform local;
 Mtx matrix;
 Vec angles;
 Quaternion flipped;
 Vec direction;
 Quaternion step;
 Vec copy,distance,rotation;
 Quaternion combined;
 u32 flags=model->flags;
 if(!peNode::Update(emitter,delta))return 0;
 if((flags&8)&&(life-time>=model->duration))return 0;
 u32 emitterFlags=emitter->emitter->flags;
 f32 progress=1.0f-time/life;

 if(emitterFlags&0x400) {
  direction.x=velocity.x;direction.y=velocity.y;direction.z=velocity.z;
  if(emitterFlags&0x40){PSMTXQuat(matrix,(Quaternion*)((u8*)transform+12));PSMTXMultVecSR(matrix,&direction,&direction);}
  f32 horizontal=direction.x*direction.x+direction.z*direction.z;
  if(horizontal>0.0f) {
   f64 guess=__frsqrte(horizontal);
   guess=0.5*guess*(3.0-(f64)horizontal*(guess*guess));
   guess=0.5*guess*(3.0-(f64)horizontal*(guess*guess));
   guess=0.5*guess*(3.0-(f64)horizontal*(guess*guess));
   horizontal=(f32)((f64)horizontal*guess);
  } else if((f64)horizontal<0.0)horizontal=__float_nan[0];
  else if(modelFloatClass(horizontal)==1)horizontal=__float_nan[0];
  angles.x=(f32)atan2(-direction.y,horizontal);angles.y=(f32)atan2(direction.x,direction.z);angles.z=0.0f;
  EulerToQuat(&angles,&localRotation);
 } else if(flags&0x20) {
  angles.x=model->rotation.x*modelSpline(model->rotationSpline[0],progress);
  angles.y=model->rotation.y*modelSpline(model->rotationSpline[1],progress);
  angles.z=model->rotation.z*modelSpline(model->rotationSpline[2],progress);
  EulerToQuat(&angles,&localRotation);
 } else {
  PSVECScale(&angularSpeed,&rotation,delta);angles=rotation;
  EulerToQuat(&angles,&step);PSQUATMultiply(&localRotation,&step,&localRotation);
 }

 if(flips&1)flipped.x=-localRotation.x;else flipped.x=localRotation.x;
 if(flips&2)flipped.y=-localRotation.y;else flipped.y=localRotation.y;
 if(flips&4)flipped.z=-localRotation.z;else flipped.z=localRotation.z;flipped.w=localRotation.w;
 angles.x=baseScale.x*modelSpline(model->scaleSpline[0],progress);
 angles.y=baseScale.y*modelSpline(model->scaleSpline[1],progress);
 angles.z=baseScale.z*modelSpline(model->scaleSpline[2],progress);
 local.position=position;PSQUATMultiply(&randomRotation,&flipped,&combined);local.rotation=combined;local.scale=angles;
 peNodeTransformsConcat(&world,transform,&local,false);
 PSVECSubtract(&world.position,&g_CameraPosition,&distance);copy.x=distance.x;copy.y=distance.y;copy.z=distance.z;depth=PSVECDotProduct(&g_CameraLookDir,&copy);
 return 1;
}
void peModelNode::Start(peEmitterNode *emitter,_peModel *model,_EmitParams *params) {
 Vec randomAngles,scale;u32 flags=model->flags;
 peNode::Start(emitter,params);flips=0;
 PSVECScale(&model->scaleRange,&scale,HSD_Randf());
 f32 sy=scale.y,sz=scale.z,sx=scale.x;baseScale.x=sx;baseScale.y=sy;baseScale.z=sz;PSVECAdd(&baseScale,&model->scale,&baseScale);
 randomRotation.x=0.0f;randomRotation.y=0.0f;randomRotation.z=0.0f;randomRotation.w=1.0f;
 world.position.x=0.0f;world.position.y=0.0f;world.position.z=0.0f;
 world.rotation.x=0.0f;world.rotation.y=0.0f;world.rotation.z=0.0f;world.rotation.w=1.0f;world.scale=unitScaleVector;
 if(!(emitter->emitter->flags&0x400)) {
  EulerToQuat(&model->rotation,&localRotation);
  if(flags&0xe380) {
   if(flags&0x80){f32 random=HSD_Randf();randomAngles.x=6.2831855f*random;}else {randomAngles.x=0.0f;}
   if(flags&0x100)randomAngles.y=6.2831855f*HSD_Randf();else randomAngles.y=0.0f;
   if(flags&0x200)randomAngles.z=6.2831855f*HSD_Randf();else randomAngles.z=0.0f;
   if((flags&0x2000)&&HSD_Randf()<0.5f)flips|=1;
   if((flags&0x4000)&&HSD_Randf()<0.5f)flips|=2;
   if((flags&0x8000)&&HSD_Randf()<0.5f)flips|=4;
   EulerToQuat(&randomAngles,&randomRotation);
  }
 }
 angularSpeed=model->angularSpeed;
 if(flags&0x400)angularSpeed.x*=HSD_Randf();
 if(flags&0x800)angularSpeed.y*=HSD_Randf();
 if(flags&0x1000)angularSpeed.z*=HSD_Randf();
 if(model->flags&0x40){instance=shapeCreatePrimitiveInstance(model->resource.primitive-1);updatePrimitiveMemory();}
}
