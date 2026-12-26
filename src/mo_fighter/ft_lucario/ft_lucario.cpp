// The unit links byte-identical. MWCC emits weak functions, type information and vtables in an order that follows the class
// definitions and the first uses, so the include order (ft/builder/ft_class_order.h), the place of the globals and the
// FT_LINK_ORDER forms of the shared headers are all part of the match.
// The template sweep at the end of the unit visits the class templates last declared first (native order: the
// parameter accesser, the kinetic mediator, the article mediator, the fighter builder, the pool sub).
template <typename Info, typename Next> class soInstancePoolSub;
template <typename Transactor> class soKineticUpdateEnergyHolderHelper;
template <class T> class soArrayFixed;
template <typename BC> class ftFighterBuilder;
template <class PoolList, class AssignmentList, class KindInfo, class Extra> class soArticleMediatorImpl;
template <typename List, typename Transactors> class soKineticMediatorImpl;
#define FT_REL_LINK_EXTERN // BYTES: the fighter REL calls the sora_melee copies of the event-unit and instance-manager constructors (no weak copies here)
// BYTES: the shared vectors live in sora_melee: their constructors, destructors and members are called there, so this unit
// defines none of them (no weak copies, no vtables).
#define SO_ARRAY_VECTOR_PRIMARY_EXTERN
#define SO_ARRAY_EXTERNAL_ABSTRACT_AT
#define SO_ARRAY_EXTERNAL_ABSTRACT_CLEAR
#define SO_ARRAY_EXTERNAL_VECTOR_IS_FULL
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_MODULE_ACCESSER_BUILDER_BASE_BUILD_DATA // BYTES: the original pool keeps 20.0f from the weak getSlopeAngleLimit copy the linker drops (ft/builder/ft_module_accesser_builder.h)
#define FT_BUILDER_HELPERS_WEAK // BYTES: the builder helpers are weak copies inside the destructor tree (ft/builder/ft_builder_noinline.h)
#define FT_LUCARIO_ARTICLE_POOLS
// The article pools, the kinetic mediator and the team and kinetic module destructors in the original's form (RTTI names,
// weak copies): wn/wn_article_pool.h, ft/builder/ft_builder_kinetic.h, so/team/so_team.h, so/kinetic/so_kinetic_module_impl.h.
#define WN_ARTICLE_POOL_INSTANCE_NAMES
#define SO_ARRAY_LINE_HIERARCHY_RENAMED
#define FT_KINETIC_MEDIATOR_TEMPLATE_NAME
#define SO_LINE_INVERT_HIERARCHY_IMPLICIT_DTOR
#define FT_KINETIC_MEDIATOR_T_TEMPLATE_NAME
#define FT_KINETIC_MEDIATOR_T_OUT_OF_CLASS
#define SO_LINE_INVERT_HIERARCHY_CLEAR_SPEED
#define SO_TEAM_DTOR_WEAK
#define SO_KINETIC_MODULE_IMPL_DTOR_WEAK
#define FT_ARTICLE_KIND_INFO ftLucarioArticleKindInfo
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define MT_VEC3F_CTOR_NOINLINE
#define MT_VEC3F_ASSIGN_NOINLINE
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_DOL_ARRAY_293_WHOLE // the 293-entry process and anim cmd vectors are sora_melee's whole classes (declared below)
#define MT_VEC3F_SCALE_XY_IN_PLACE
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/ft_event_unit_instance.h> // before the event system headers (ft/ft_manager.h is included below)
#include <gf/gf_task.h>
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
FT_DOL_ARRAY_VECTOR(soStatusUniqProcess*, 293);
FT_DOL_ARRAY_VECTOR(ftAnimCmdConvPtr, 293);
#include <ft/lucario/ft_lucario.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/lucario/ft_lucario_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <so/so_module_hyp.h>
#include <so/so_value_accesser.h>
#include <ft/lucario/ft_lucario_data.h>
#include <ft/lucario/ft_lucario_transactor.h>
#include <so/article/so_article_mediator.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <so/so_slow.h>
#include <math.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/team/so_team.h>
#include <so/param/so_param_customize_module_impl.h>

// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftLucarioBuildConfig
#include <ft/builder/ft_builder_noinline.h>
// The articles' sound builder inlines this empty destructor (same form as ft_fox.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftLucarioNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftLucarioArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftLucarioExtendParamAccesser g_ftLucarioExtendParamAccesser;

ftClassInfoImpl<Fighter_Lucario, ftLucario> g_ftClassInfoLucario;

// The status process instances of the other units (unnamed objects of their .bss in symbols.txt). In the order of the
// units' static initialisers: 254 SpecialS, 264 SpecialSThrow, 274 SpecialHi, 284 SpecialHiRush, 294 SpecialHiRushEnd,
// 2A4 SpecialHiBound, 2B4 SpecialLw, 2C4 SpecialLwSplit, 2D4 SpecialLwAppear, 2E4 Final, 2F4 FinalEntry, 304 FinalHold,
// 314 FinalAttack, 324 FinalEnd; g_ftLucarioStatusUniqProcessSpecialN is sora_melee's g_ftLucarioStatusUniqProcessSpecialN.
extern "C" {
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessSpecialN;
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessSpecialHi;
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessSpecialLw;
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessFinal;
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessSpecialSThrow;
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessSpecialHiRush;
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessSpecialHiRushEnd;
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessSpecialHiBound;
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessSpecialLwSplit;
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessSpecialLwAppear;
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessFinalEntry;
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessFinalHold;
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessFinalAttack;
extern soStatusUniqProcess g_ftLucarioStatusUniqProcessFinalEnd;
}

// ---- the article holders --------------------------------------------------------------------------------------------
#include <ft/builder/ft_builder_article.h>
// Articles borrow the owner's kind record and heap while their constructors run.
// The data lookup receives a separate snapshot of the owner's fighter kind.
struct ftLucarioArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftLucarioArticleKind() {
        kind = 0;
        subKind = Fighter_Lucario;
    }
};
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnLucarioAuraBall, const wnLucarioAuraBallData, 0, ftLucarioArticleKind, getWeaponData<wnLucarioAuraBallData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnLucarioQigong, const wnLucarioQigongData, 1, ftLucarioArticleKind, getWeaponData<wnLucarioQigongData>)

ftLucario::ftLucario(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftLucarioBuildConfig>(entryId,
                                         Fighter_Lucario,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Lucario)) {
    // Register the status processes in action order; entries without a process stay empty.
    soStatusUniqProcess* processes[19] = {0};
    processes[0] = &g_ftLucarioStatusUniqProcessSpecialN;
    processes[1] = &g_ftLucarioStatusUniqProcessSpecialS;
    processes[2] = &g_ftLucarioStatusUniqProcessSpecialHi;
    processes[3] = &g_ftLucarioStatusUniqProcessSpecialLw;
    processes[4] = &g_ftLucarioStatusUniqProcessFinal;
    processes[5] = &g_ftLucarioStatusUniqProcessSpecialN;
    processes[6] = &g_ftLucarioStatusUniqProcessSpecialN;
    processes[7] = &g_ftLucarioStatusUniqProcessSpecialN;
    processes[8] = &g_ftLucarioStatusUniqProcessSpecialSThrow;
    processes[9] = &g_ftLucarioStatusUniqProcessSpecialHiRush;
    processes[10] = &g_ftLucarioStatusUniqProcessSpecialHiRushEnd;
    processes[11] = &g_ftLucarioStatusUniqProcessSpecialHiBound;
    processes[12] = &g_ftLucarioStatusUniqProcessSpecialLwSplit;
    processes[13] = &g_ftLucarioStatusUniqProcessSpecialLwAppear;
    processes[15] = &g_ftLucarioStatusUniqProcessFinalEntry;
    processes[16] = &g_ftLucarioStatusUniqProcessFinalHold;
    processes[17] = &g_ftLucarioStatusUniqProcessFinalAttack;
    processes[18] = &g_ftLucarioStatusUniqProcessFinalEnd;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 19);
    m_moduleAccesser->getCollisionShieldModule().add(static_cast<ftLucarioData*>(m_data)->m_shieldGroup, 1);
    getPhysicsModule(m_moduleAccesser).unk6C(0x13);
}

// The status processes whose pose helpers the node update calls.
class ftLucarioStatusUniqProcessSpecialHiRush {
public:
    static void set_pose(soModuleAccesser* moduleAccesser);
};
class ftLucarioStatusUniqProcessFinalHold {
public:
    static void set_rot_angle(soModuleAccesser* moduleAccesser);
};

void ftLucario::onActivate() {
    Fighter::onActivate();
}

void ftLucario::onStart(int unk) {
    soModuleAccesser* acc = getModuleAccesser();
    soWorkManageModule& work = acc->getWorkManageModule();
    float rate = getAuraPowerRate(acc);
    work.setFloat(rate, 0x11000013);
    work.setFloat(rate, 0x11000014);
    setAuraScale(calcAuraScale());
    Fighter::onStart(unk);
    ftLucarioTransactor::getInstance()->init_auraball(acc);
    if (getOwner()->getSpycloak()) {
        m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000047);
        m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000048);
    } else {
        // The aura flames on both hands, scaled with the aura.
        soEffectModule& effects = m_moduleAccesser->getEffectModule();
        float scale = calcAuraScale();
        int firstEffect = effects.reqFollow(static_cast<EfID>(0x220001), 0x1f, &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f), scale,
                                            true, 0x10, 0, -1);
        int secondEffect = effects.reqFollow(static_cast<EfID>(0x220001), 0x35, &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f), scale,
                                             true, 0x10, 0, -1);
        m_moduleAccesser->getWorkManageModule().setInt(firstEffect, 0x10000047);
        m_moduleAccesser->getWorkManageModule().setInt(secondEffect, 0x10000048);
    }
    m_moduleAccesser->getEffectModule().removeCommon(0x1a);
    m_moduleAccesser->getWorkManageModule().setFlag(true, 0x1200003F);
}

// BYTES: inline, so its static is a weak object at the end of .bss, after the null array's (link order).
inline ftLucarioTransactor* ftLucarioTransactor::getInstance() {
    static ftLucarioTransactor instance;
    return &instance;
}

// Placeholders for weak inline methods of library classes (their names exist in sora_melee, so the REL copies cannot be renamed): the shim calls the inline method.
extern "C" {

}

// Fighter event thunks: adjust `this` back to the Fighter base, then tail-call the Fighter method.
extern "C" {
} // extern "C"

// Leaf functions shared with other fighter modules (same module-map names and bodies).
extern "C" {
} // extern "C"

void ftLucario::setMachValidity(soModuleAccesser* moduleAccesser, bool valid) {
    ftLucario& fighter = dynamic_cast<ftLucario&>(moduleAccesser->getStageObject());
    fighter.m_moduleAccesser->getWorkManageModule().setFlag(valid, 0x1200003F);
}

// BYTES: nw4r::math::FSelect is never expanded at the optimization level of the fighter units (-O2,s; it stays a call),
// so the two selects of the clamp are written with the instruction itself, as in the Pikachu units.
inline float clampf(register float value, register float min, register float max) {
    register float difference = value - min;
    asm { fsel value, difference, value, min }
    difference = value - max;
    asm { fsel value, difference, max, value }
    return value;
}

float ftLucario::calcAuraScale() {
    const float* parameters = static_cast<const float*>(m_data->extendParam[1]);
    float aura = m_moduleAccesser->getWorkManageModule().getFloat(0x11000013);
    float rate = clampf((aura - parameters[1]) / (parameters[3] - parameters[1]), 0.0f, 1.0f);
    float remaining = 1.0f - rate;
    return parameters[0] + (parameters[2] - parameters[0]) * (1.0f - remaining * remaining);
}

void ftLucario::setAuraScale(float scale) {
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    soEffectModule& effects = m_moduleAccesser->getEffectModule();
    int firstEffect = work.getInt(0x10000047);
    int secondEffect = work.getInt(0x10000048);
    Vec3f auraScale;
    auraScale.m_x = scale;
    auraScale.m_y = scale;
    auraScale.m_z = scale;
    effects.setScale(firstEffect, &auraScale);
    effects.setScale(secondEffect, &auraScale);
}

// Rescales the aura flames when the aura power changed since the last frame.
inline void ftLucario::updateAuraScale(soModuleAccesser* moduleAccesser) {
    ftLucario& fighter = dynamic_cast<ftLucario&>(moduleAccesser->getStageObject());
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    float previous = work.getFloat(0x11000014);
    float current = work.getFloat(0x11000013);
    if (current != previous) {
        fighter.setAuraScale(fighter.calcAuraScale());
        work.setFloat(current, 0x11000014);
    }
}

void ftLucario::processUpdate() {
    Fighter::processUpdate();
    if (soSlow::getInstance()->isEstimate() == true) {
        soModuleAccesser* acc = getModuleAccesser();
        soWorkManageModule& work = acc->getWorkManageModule();
        work.setFloat(work.getFloat(0x11000013), 0x11000014);
        work.setFloat(getAuraPowerRate(acc), 0x11000013);
        updateAuraScale(acc);
        ftLucarioTransactor::getInstance()->processUpdate(acc);
    }
}

void ftLucario::updateNodeSRT() {
    soModuleAccesser* acc = m_moduleAccesser;
    switch (acc->getStatusModule().getStatusKind()) {
    case 0x11b:
        ftLucarioStatusUniqProcessSpecialHiRush::set_pose(acc);
        break;
    case 0x122:
    case 0x123:
    case 0x124:
        ftLucarioStatusUniqProcessFinalHold::set_rot_angle(acc);
        break;
    }
    float size = acc->getPostureModule().getScale();
    Vec3f scale;
    scale.m_z = size;
    scale.m_y = size;
    scale.m_x = size;
    Vec3f rotation;
    Vec3f position;
    position = acc->getPostureModule().getPos();
    rotation = acc->getPostureModule().getRot(0);
    rotation.m_y += acc->getPostureModule().getRotYLr();
    acc->getModelModule().setNodeSRT(0, &scale, &rotation, &position);
}

void ftLucario::notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if (groupIndex == 1) {
        moduleAccesser->getWorkManageModule().onFlag(0x22000010);
    }
    Fighter::notifyEventCollisionShield(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

// HYPOTHESIS: the catch request (event 8) of a fighter Lucario grabs with the Force Palm (status 0x113): the receiver
// marks it done and answers with the node it is held by and Lucario's work int 0x10000033.
struct ftLucarioLinkEventCatch : soLinkEventArgs {
    int m_nodeId; // +0x8
    int m_request;
    int unk10;
    int unk14;
    int unk18;
};

void ftLucario::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    soStatusModule& status = moduleAccesser->getStatusModule();
    switch (eventInfo->m_eventKind) {
    case 8:
        if (status.getStatusKind() == 0x113) {
            ftLucarioLinkEventCatch* event = static_cast<ftLucarioLinkEventCatch*>(eventInfo);
            event->m_nodeId = moduleAccesser->getModelModule().getCorrectNodeId(0x12c);
            event->_0x4 = true;
            event->unk18 = moduleAccesser->getWorkManageModule().getInt(0x10000033);
            status.changeStatusRequest(0x11a, moduleAccesser);
            return;
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

void ftLucario::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    if (kind != 0) {
        m_moduleAccesser->getWorkManageModule().setFlag(true, 0x1200003F);
    }
    Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser);
}

void ftLucario::notifyEventOnDamage(soDamage* damage, bool isDamage, soModuleAccesser* moduleAccesser) {
    m_moduleAccesser->getWorkManageModule().setFlag(true, 0x1200003F);
    Fighter::notifyEventOnDamage(damage, isDamage, moduleAccesser);
}

float ftLucario::getAuraPowerRate(soModuleAccesser* moduleAccesser) {
    if (g_ftManager->m_isStamina) {
        return getAuraPowerRateHpMode(moduleAccesser);
    }
    return getAuraPowerRateNormal(moduleAccesser);
}

// The rate grows from parameters[0] to 1 up to the damage parameters[3] and on to parameters[1] at parameters[4].
float ftLucario::getAuraPowerRateNormal(soModuleAccesser* moduleAccesser) {
    const float* parameters = static_cast<const float*>(g_ftCommonDataAccesser.getData(Fighter_Lucario)->extendParam[2]);
    float damage = moduleAccesser->getDamageModule().getDamage(0);
    float rate;
    if (damage <= parameters[3]) {
        rate = parameters[0] +
               (1.0f - parameters[0]) * clampf((damage - parameters[2]) / (parameters[3] - parameters[2]), 0.0f, 1.0f);
    } else {
        rate = 1.0f + (parameters[1] - 1.0f) * clampf((damage - parameters[3]) / (parameters[4] - parameters[3]), 0.0f, 1.0f);
    }
    float handicap = clampf(soValueAccesser::getConstantFloat(moduleAccesser, 0xdb2, 0), -1.0f, 1.0f);
    return clampf(parameters[5] * (rate / (1.0f + 0.5f * handicap)), parameters[7], parameters[6]);
}

// The stamina match version: the rate falls with the remaining share of the hit points.
float ftLucario::getAuraPowerRateHpMode(soModuleAccesser* moduleAccesser) {
    Fighter& fighter = dynamic_cast<Fighter&>(moduleAccesser->getStageObject());
    const float* parameters = static_cast<const ftLucarioData*>(g_ftCommonDataAccesser.getData(Fighter_Lucario))->m_auraHpModeParam;
    float hitPointMax = fighter.getOwner()->getHitPointMax();
    float hitPoint = fighter.getOwner()->getHitPoint();
    float percent = clampf(100.0f * (static_cast<float>(fabs(hitPointMax)) > 1.1920929e-7f ? hitPoint / hitPointMax : 1.0f), 0.0f, 100.0f);
    float rate;
    if (hitPointMax <= 1.0f) {
        rate = parameters[1];
    } else if (percent <= parameters[3]) {
        rate = parameters[1] -
               (parameters[1] - 1.0f) * clampf((percent - parameters[4]) / (parameters[3] - parameters[4]), 0.0f, 1.0f);
    } else {
        rate = 1.0f - (1.0f - parameters[0]) * clampf((percent - parameters[3]) / (parameters[2] - parameters[3]), 0.0f, 1.0f);
    }
    float handicap = clampf(soValueAccesser::getConstantFloat(moduleAccesser, 0xdb2, 0), -1.0f, 1.0f);
    rate /= 1.0f + 0.5f * handicap;
    return clampf(rate, parameters[6], parameters[5]);
}

// Trivial functions of this translation unit (empty virtuals, constant returns, field accessors) under their placeholder names.
extern "C" {

}

void ftLucario::effect_suspend() {
    soModuleAccesser* acc = m_moduleAccesser;
    acc->set_visible(0x10000047, false);
    acc->set_visible(0x10000048, false);
    acc->set_visible(0x10000043, false);
    acc->set_visible(0x10000044, false);
}

void ftLucario::effect_resume() {
    soModuleAccesser* acc = m_moduleAccesser;
    acc->set_visible(0x10000047, true);
    acc->set_visible(0x10000048, true);
    acc->set_visible(0x10000043, true);
    acc->set_visible(0x10000044, true);
}

// HYPOTHESIS: the work manage module maps the id to an effect handle, which the effect module then shows or hides.
inline void soModuleAccesser::set_visible(unsigned long id, bool visible) {
    soWorkManageModule& workManageModule = getWorkManageModule();
    soEffectModule& effectModule = getEffectModule();
    int handle = workManageModule.getInt(id);
    if (handle != 0) {
        effectModule.setVisible(handle, visible);
    }
}

// The Aura Sphere of the Force Palm starts in front of the fighter (the offsets differ on the ground and in the air)
// with the current aura power.
bool ftLucario::activeArticle(wnLucarioQigong* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soPostureModule& posture = acc->getPostureModule();
    float lr = posture.getLr();
    Vec3f pos = acc->getPostureModule().getPos();
    Vec3f offset(0.0f, 0.0f, 0.0f);
    if (acc->getSituationModule().getKind() == 0) {
        offset.m_x = 0.0f;
        offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfb5, 0);
        offset.m_z = soValueAccesser::getConstantFloat(acc, 0xfb4, 0);
    } else {
        offset.m_x = 0.0f;
        offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfb7, 0);
        offset.m_z = soValueAccesser::getConstantFloat(acc, 0xfb6, 0);
    }
    Vec3fScale(&offset, &offset, posture.getScale());
    pos.m_x += offset.m_z * lr;
    pos.m_y += offset.m_y;
    float powerMul = acc->getWorkManageModule().getFloat(0x11000013);
    int founderTaskId = fighter.getTaskId();
    weapon->activate(founderTaskId, fighter.getOwner()->getTeam(), lr, &pos, powerMul);
    return false;
}

#define FT_POOL_ROOT_NONPOLYMORPHIC

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 AuraBall, 1 Qigong (the rest are unused).

#define FT_LUCARIO_POOL_AURABALL_BASE static_cast<ftLucarioAuraBallLevel&>(m_pools)
#define FT_LUCARIO_POOL_AURABALL FT_LUCARIO_POOL_AURABALL_BASE.getSub()
#define FT_LUCARIO_POOL_QIGONG_BASE static_cast<ftLucarioQigongLevel&>(m_pools)
#define FT_LUCARIO_POOL_QIGONG FT_LUCARIO_POOL_QIGONG_BASE.getSub()

#define FT_LUCARIO_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(2, value) WN_ARTICLE_UNUSED_SLOT(3, value) WN_ARTICLE_UNUSED_SLOT(4, value) \
    WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) \
    WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) \
    WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) \
    WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftLucarioArticleActivator;
template <> struct ftLucarioArticleActivator<wnLucarioAuraBall> {
    static bool activate(wnLucarioAuraBall* weapon, soModuleAccesser* acc) { return ftLucarioTransactor::getInstance()->activeArticle1(weapon, acc); }
};
template <> struct ftLucarioArticleActivator<wnLucarioQigong> {
    static bool activate(wnLucarioQigong* weapon, soModuleAccesser* acc) { return ftLucario::activeArticle(weapon, acc); }
};

template <int S, int L>
inline bool ftLucarioShootSlot0(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    return ftLucarioTransactor::getInstance()->shootArticle(&dynamic_cast<wnLucarioAuraBall&>(*article), acc);
}

template <int S, int L>
inline bool ftLucarioShootSlot1(soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    (void)dynamic_cast<wnLucarioQigong&>(*article);
    return false;
}

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftLucarioArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftLucarioArticleActivator<wnLucarioAuraBall> >(static_cast<ftLucarioAuraBallLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftLucarioArticleActivator<wnLucarioQigong> >(static_cast<ftLucarioQigongLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_LUCARIO_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftLucarioArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftLucarioAuraBallLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftLucarioQigongLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_LUCARIO_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftLucarioArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftLucarioAuraBallLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftLucarioQigongLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_LUCARIO_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftLucarioArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(3, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_LUCARIO_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftLucarioArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return ftLucarioShootSlot0(acc, article, WN_ARTICLE_SLOT_TAGS);
    case 1: return ftLucarioShootSlot1(article, WN_ARTICLE_SLOT_TAGS);
    FT_LUCARIO_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftLucarioArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftLucarioArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 2; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftLucarioArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
