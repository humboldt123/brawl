#include <gr/gr_visible_production_material_motion.h>
#include <gf/gf_heap_manager.h>
#include <nw4r/g3d/g3d_anmclr.h>
#include <types.h>

grVisibleProductionMaterialMotion* grVisibleProductionMaterialMotion::create(nw4r::g3d::ScnMdl* sceneModel, gfModelAnimation* modelAnim, const u32* animIndex) {
    return new (Heaps::StageInstance) grVisibleProductionMaterialMotion(sceneModel, modelAnim, animIndex);
}

void grVisibleProductionMaterialMotion::initialize() { }

void grVisibleProductionMaterialMotion::remove() { }

void grVisibleProductionMaterialMotion::productFlowStandby() { }

// The shape of gf_model.h's animation helpers, with a full 32-bit animation index (the shared ones take a u8).
static inline void grVisibleProductionSetColorAnim(u32 animId, nw4r::g3d::ResMdl model, gfModelAnimation* modelAnim, Heaps::HeapType heap) {
    if (animId < modelAnim->m_resFile.GetResAnmClrNumEntries()) {
        int instanceSize;
        nw4r::g3d::ResAnmClr anim = modelAnim->m_resFile.GetResAnmClr(animId);
        if (anim.IsValid()) {
            MEMAllocator* allocator = gfHeapManager::getMEMAllocator(heap);
            nw4r::g3d::AnmObjMatClrRes* anmObj = nw4r::g3d::AnmObjMatClrRes::Construct(allocator, &instanceSize, anim, model, false);
            if (anmObj != NULL) {
                anmObj->Bind(model);
                if (modelAnim->m_anmObjMatClrRes != NULL) {
                    modelAnim->m_anmObjMatClrRes->Destroy();
                }
                modelAnim->m_anmObjMatClrRes = anmObj;
            }
        }
    }
}

void grVisibleProductionMaterialMotion::productFlowStart() {
    grVisibleProductionSetColorAnim(m_animIndex, m_sceneModel->m_resMdl, m_modelAnim, Heaps::StageInstance);
    m_modelAnim->bindMatColAnim(m_sceneModel);
    m_modelAnim->setFrame(0.0f);
    setState(VisibleProduction_Executing);
}

void grVisibleProductionMaterialMotion::productFlowProducing(float deltaFrame) {
    nw4r::g3d::AnmObjMatClrRes* anmObj = m_modelAnim->m_anmObjMatClrRes;
    u16 animLength = anmObj->m_anmMatClrFile.ref().m_animLength;
    if (anmObj->GetFrame() >= animLength) {
        setState(VisibleProduction_Finished);
        m_visiblePermission = true;
    }
}

void grVisibleProductionMaterialMotion::productFlowEnd() { }

void grVisibleProductionMaterialMotion::setForcedEnding() { }
