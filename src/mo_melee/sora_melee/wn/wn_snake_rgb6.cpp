#define FT_FIGHTER_FIELDS // the two-argument constructor of the motion event observer (so_motion_event_presenter.h)
#define WN_SNAKE_RGB6SIGHT_UNIT
#define WN_ANIMCMD_RESET_MODE_BOX
#define WN_ANIMCMD_STACK_PTR
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define MT_VEC3F_IMPLICIT_ASSIGN
#define WN_EVENT_UNIT_DTOR_INLINE
#define WN_STATUS_MODULE_KIND_COUNT_ZERO
#define WN_EVENT_UNIT_NULL_CTOR_OWNER
#define SO_COLLISION_GROUP_ALIGNED
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define WN_KINETIC_GRAVITY_INLINE_DTOR
#define SO_KINETIC_ENERGY_3F_FULL
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT
#define WN_ZELDA_LIGHTING_BOW_UNIT
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define SO_OTHER_ANIM_CTOR
#define WN_TRANSITION_CTOR_INLINE
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/snake/wn_snake_status_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/snake/wn_snake_rgb6.h>
#include <wn/wn_extend_param_accesser.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <so/model/so_model_module_impl.h>
#include <so/effect/so_effect_module_impl.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <so/so_value_accesser.h>
#include <so/link/so_link_module_impl.h>
#include <mt/mt_matrix.h>
#include <memory.h>

inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

#pragma push
#pragma pool_data off
wnSnakeRgb6::wnSnakeRgb6(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeRgb6Data* data) :
    wnWeaponBuilder<wnSnakeRgb6ModuleAccesserBuildConfig>(
        "SnakeRgb6", articleId, info,
        wnModuleAccesserBuildData(0x87, data, info.getHeapModule()->getInstanceHeap(), Heaps::FighterTechqniq,
                                  info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1,
                                  &m_paramAccesser, 0, 0, 0, 0, 0, 0, 0)),
    soMotionEventObserver(ftGetManageId(m_moduleAccesser), -1), m_param(data->m_param), m_paramAccesser(data->m_param) {
    Weapon::deactivate(false);
}
#pragma pop

#define WN_ZELDA_BUILDER_CTOR_WEAK
#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnSnakeRgb6ModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

void wnSnakeRgb6::activate(int founderTaskId, int resourceId, int team) {
    Vec3f position(0.0f, 0.0f, 0.0f);
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0, position, 0.0f, team, 0, 2, 0x80, 0,
                        0x35F, 0);
    desc.flagBit7 = 1;
    desc.flagBit6 = 1;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    nw4r::g3d::ScnMdl* scnMdl = m_moduleAccesser->getModelModule().getScnMdl(false);
    if (scnMdl != NULL) {
        scnMdl->SetPriorityDrawOpa(0xFF);
    }
    m_moduleAccesser->getModelModule().resetLayerType(gfSceneRoot::Layer_Effect_Fighter);
    m_moduleAccesser->getModelModule().setScaleZ(1.0f);
    m_moduleAccesser->getEffectModule().ignoreScaleZ(true);
}

void wnSnakeRgb6::notifyEventChangeMotion(int motionKind, int prevMotionKind, void*, soModuleAccesser*) {
    if (motionKind == 1) {
        m_moduleAccesser->getLinkModule().removeModelConstraint(true);
        constraint(-1, 10, 0);
    }
    if (prevMotionKind == 1) {
        m_moduleAccesser->getLinkModule().removeModelConstraint(true);
        constraint(-1, 0x39, 1);
    }
}

void wnSnakeRgb6::processFixCamera() {
    Weapon::processFixCamera();
}

Vec3f wnSnakeRgb6::getShootPos() {
    Matrix mtx(true);
    m_moduleAccesser->getModelModule().getNodeGlobalMtx(4, &mtx, false);
    Vec3f pos(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFA0, 0),
              soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFA1, 0),
              soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFA2, 0));
    mtx.mulPos(&pos, &pos);
    return pos;
}
