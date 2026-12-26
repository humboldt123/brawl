#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_ANIMCMD_RESET_MODE_BOX
#define WN_ANIMCMD_STACK_PTR
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define MT_VEC3F_IMPLICIT_ASSIGN
#define WN_STATUS_MODULE_KIND_COUNT_ZERO
#define WN_EVENT_UNIT_NULL_CTOR_OWNER
#define SO_COLLISION_GROUP_ALIGNED
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define WN_KINETIC_GRAVITY_INLINE_DTOR
#define SO_KINETIC_ENERGY_3F_FULL
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT
#define WN_ZELDA_LIGHTING_BOW_UNIT
#define SO_BUILD_DATA_SLOPE_LIMIT_EXTERNAL
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define SO_OTHER_ANIM_CTOR
#define WN_TRANSITION_CTOR_INLINE
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#define WN_STATUS_NO_TAIL
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_ARTICLE_BUILDER_CTOR_INLINE
#define WN_ACCESSER_CTOR_INLINE
#define WN_DUMMY_FIGHTER_FULL_BUILDER // BYTES: this unit calls the team builder constructor out of line, as the dummy fighter does
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/snake/wn_snake_rpg7.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <memory.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }
// The same for the small getters the article constructor expands.
inline soEventObserverRegistrationDesc* soEventObserverRegistrationDescNull::getNullInstance() { return FT_NULL_OBSERVER_DESC; }
inline int gfTask::getId() { return m_taskId; }
inline gfTask::Category gfTask::getCategory() { return m_taskCategory; }

// BYTES: the article constructor expands the module accesser builder constructor, which calls the module builders.
#pragma dont_inline on
#define WN_ARTICLE_BUILDER_DTOR_IN_CLASS // the destructor is defined below, outside this region: it expands the module builders
#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnSnakeRpg7ModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>
#pragma dont_inline reset

inline soModuleAccesserBuilder<wnSnakeRpg7ModuleAccesserBuildConfig>::~soModuleAccesserBuilder() { }

wnSnakeRpg7::wnSnakeRpg7(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeRpg7Data* data) :
    wnWeaponBuilder<wnSnakeRpg7ModuleAccesserBuildConfig>(
        "SnakeRpg7", articleId, info,
        wnModuleAccesserBuildData(0x15, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &g_soParamAccesserNull,
                                  0, 0, 0, 0, 0, 0, 0)) {
    Weapon::deactivate(false);
}

void wnSnakeRpg7::activate(int founderTaskId, int etcResourceId) {
    Vec3f pos(0.0f, 0.0f, 0.0f);
    wnActivateDesc desc(founderTaskId, etcResourceId, etcResourceId, etcResourceId, -1, -1, 0, 0, pos, 0.0f, -1, 0, 2,
                        0x80, 0, 0x35F, 0);
    desc.flagBit7 = 1;
    desc.flagBit6 = 1;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
}
