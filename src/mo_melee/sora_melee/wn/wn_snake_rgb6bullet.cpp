#define WN_SNAKE_RGB6BULLET_UNIT // the article unit mode of this source (the real class and its builders)
#define WN_SNAKE_RGB6SIGHT_UNIT // the sight parts header in this unit mode (as the clip unit sees it)
#define WN_ANIMCMD_RESET_MODE_BOX
#define WN_ANIMCMD_STACK_PTR
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define WN_EVENT_UNIT_DTOR_INLINE
#define WN_STATUS_MODULE_KIND_COUNT_ZERO
#define WN_EVENT_UNIT_NULL_CTOR_OWNER
#define SO_COLLISION_GROUP_ALIGNED
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define SO_KINETIC_ENERGY_3F_FULL
#define SO_KINETIC_ENERGY_3F_DEFAULT_CTOR // the energy member is constructed in this unit
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT
#define WN_ZELDA_LIGHTING_BOW_UNIT
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_SHARED_ARRAYS_1
#define SO_OTHER_ANIM_CTOR
#define WN_TRANSITION_CTOR_INLINE
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/snake/wn_snake_status_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/snake/wn_snake_rgb6_bullet.h>
#include <wn/wn_extend_param_accesser.h>
#include <so/so_module_accesser.h>
#include <so/model/so_model_module_impl.h>
#include <so/effect/so_effect_module_impl.h>
#include <so/kinetic/so_kinetic_energy_3f.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <memory.h>

inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

wnSnakeRgb6Bullet::wnSnakeRgb6Bullet(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeRgb6BulletData* data) :
    wnWeaponBuilder<wnSnakeRgb6BulletModuleAccesserBuildConfig>(
        "SnakeRgb6Bullet", articleId, info,
        wnModuleAccesserBuildData(0x8a, data, info.getHeapModule()->getInstanceHeap(), Heaps::FighterTechqniq,
                                  info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1,
                                  &m_paramAccesser, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    m_moduleAccesser->getKineticModule().addEnergy(&m_energy3f, 2, soKineticEnergy::AttributeFlag(1), -1);
    Weapon::deactivate(false);
}

#define WN_ZELDA_BUILDER_CTOR_WEAK
#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnSnakeRgb6BulletModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

void wnSnakeRgb6Bullet::onDeactivate() {
    m_moduleAccesser->getEffectModule().killAll(0, false, true);
}

void wnSnakeRgb6Bullet::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData,
                                                soModuleAccesser* moduleAccesser) {
    Weapon::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    if (statusKind == 1) {
        Vec3f pos(m_moduleAccesser->getWorkManageModule().getFloat(0x11000001),
                  m_moduleAccesser->getWorkManageModule().getFloat(0x11000002), 0.0f);
        m_moduleAccesser->getPostureModule().setPos(&pos);
        updateNodeSRT();
        soKineticEnergy3f* energy = dynamic_cast<soKineticEnergy3f*>(m_moduleAccesser->getKineticModule().getEnergy(2));
        if (energy != nullptr) {
            energy->clearSpeed();
            energy->disable();
        }
    }
}

bool wnSnakeRgb6Bullet::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 6) {
        return false;
    }
    return Weapon::notifyEventCollisionAttackCheck(flags);
}

