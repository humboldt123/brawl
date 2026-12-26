#define IP_INPUT_BUTTON_RAW
#define IP_NULL_STICK_ZERO_FIELDS
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define WN_PIKMIN_FULL_BUILDER
#define WN_PIKMIN_ARTICLE_UNIT
#define SO_JOSTLE_MODULE_SET_PRIORITY_ARG
#define SO_CATCH_MODULE_CLING_SLOTS
#define SO_SELECT_INSTANCE_HOLDER_SELECT_ARG
#define SO_ARTICLE_LOG_HELPER_LATE // the Weapon thunk of updateLogAttackInfo follows the vtable order here
#define SO_ARRAY_CONTRACTIBLE_TABLE_ASSIGN_EXTERN
#define WN_MOTION_TRANSITION_BUILDER_DTOR_EXTERN // BYTES: the fighter unit has the module's copy of the motion transition teardown
#define SO_COLLISION_SEARCH_BUILDER_BYTE_CATEGORY
#define SO_COLLISION_SEARCH_OBSERVER_INLINE // the handler slot is pure and the default check is a weak copy here
#define SO_EVENT_OBSERVER_CTOR_EXTERN
#define SO_ANIM_CMD_UNK44_ARGS
#define SO_SITUATION_OBSERVER_CTOR_INLINE
#define SO_CONTROLLER_CLATTER_S8
#define WN_BUILD_CONFIG_DECIDE_MODULES
// BYTES: the original object has the article builder constructor as a function of its own; with every sora_melee
// vector declared, MWCC would expand it in the weapon builder's constructor.
#define WN_ACCESSER_BUILDER_CTOR_ATTR __attribute__((never_inline))
#define WN_PIKMIN_STATUS_JAG_DTOR
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_DAMAGE_TRANSACTOR_NULL_ACCESSOR // BYTES: .bss order, the null transactor record precedes the null mediator's
#define WN_DAMAGE_ACTOR_INTERFACE // the null damage transactor has the article interface (no bind, bury and speed queries)
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define FT_REL_LINK_EXTERN
#define WN_ARTICLE_ANIMCMD_INT
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_MEDIATOR_LATE // BYTES: link order, the mediator template is declared after the accesser and builder templates
#define WN_KINETIC_POOL_SUB_LOOPS // BYTES: link order, the per-energy update loop belongs to the sub-pool
#define SO_LINE_INVERT_HIERARCHY_CLEAR_SPEED // BYTES: link order, every pool level forwards clearSpeed itself
#define SO_LINE_INVERT_HIERARCHY_IMPLICIT_DTOR // BYTES: the upper pool levels have no destructor of their own
#define WN_KINETIC_MEDIATOR_OUT_OF_CLASS // BYTES: link order, the mediator and its pools are instantiated at the end of the unit
#define WN_KINETIC_NORMAL_EXTERN
#define WN_KINETIC_NO_FIGHTER_ENERGIES // BYTES: link order, the normal energy destructor follows the base constructor in the pool chain
#define WN_KINETIC_NORMAL_HOLDER_DEFAULT
#define WN_EXTEND_PARAM_ACCESSER_NOINLINE
#define SO_ARRAY_CONTRACTIBLE_DTORS_NOINLINE
#define WN_KINETIC_GRAVITY_INLINE_DTOR
#define MT_VEC2F_SUB_NOINLINE
#define MT_VEC2F_LENGTH_INLINE_SQ
#define MT_VEC3F_FROM_VEC2_CTOR_NOINLINE
#define SO_SLOW_GET_INSTANCE_OUT_OF_LINE
#define SO_DAMAGE_EVENT_OBSERVER_WEAK_NOTIFY
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define SO_ARTICLE_MEDIATOR_FORWARD_DECLS // BYTES: link order, the null mediator is seen before the collision search observer
#define SO_KINETIC_ENERGY_ABSTRACT // the base vtable and its friction switches are weak copies here
// Link order: the weak virtual functions of the plain classes follow their vtables, and the vtables come out in the
// reverse of the order in which these classes are first seen.
#include <ip/ip_null.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <so/damage/so_damage_event_presenter.h>
#include <so/team/so_team.h>
#include <so/resource/so_resource_id_accesser.h>
#include <ft/builder/ft_dol_array_list.h>
#include <so/situation/so_situation_event_presenter.h>
#include <so/team/so_team_impl.h>
#include <so/damage/so_damage_transactor_null.h>
#include <so/damage/so_damage_effector_null.h>
#include <so/kinetic/so_kinetic_energy_null.h>
#include <so/article/so_article_mediator_null.h>
#include <so/collision/so_collision_search_event_presenter.h>
#include <so/param/so_param_customize_module_impl.h>
#include <so/so_array.h>
struct acAnimCmdConv;
#include <wn/wn_module_accesser_builder.h>
#include <ft/ft_external_value_accesser.h>
#include <so/so_module_accesser.h>
#include <so/so_slow.h>
#include <so/so_utility_lot_service.h>
#include <so/stop/so_stop_module_impl.h>
#include <math.h>
#include <so/so_value_accesser.h>
#include <so/catch/so_catch_module.h>
#include <so/team/so_team.h>
#include <wn/pikmin/wn_pikmin_pikmin.h>
#include <wn/pikmin/wn_pikmin_pikmin_module_accesser_build_data.h>
#include <wn/pikmin/wn_pikmin_pikmin_kinetic_transactor.h>
#include <so/so_kinetic_energy_normal.h>
#include <so/so_kinetic_utility.h>
#include <wn/wn_kinetic_energy_gravity.h>
#include <ft/ft_kinetic_energy.h>
#include <wn/wn_kinetic_transactor.h>
#include <so/so_type_list.h>
#include <wn/wn_activate_desc.h>
#include <types.h>
#include <wn/pikmin/wn_pikmin_pikmin_status_uniq_process.h>
#include <wn/pikmin/wn_pikmin_pikmin_work.h>

const float wnPikminPikmin::s_hitStopRate = 0.3846154f;
const float wnPikminPikmin::s_hitStopBase = 5.0f;
const float wnPikminPikmin::s_hitStopMax = 30.0f;

// The status kinds 0x1e, 0x1f and 0x2c are the dying statuses (HYPOTHESIS).
static inline bool wnPikminIsDyingStatus(int status) {
    switch (status) {
    case 0x1E:
    case 0x1F:
    case 0x2C:
        return true;
    default:
        return false;
    }
}

// The status kinds 0x2b to 0x2d are the statuses a chain holds the article in (HYPOTHESIS).
static inline bool wnPikminIsChainedStatus(int status) {
    switch (status) {
    case 0x2B:
    case 0x2C:
    case 0x2D:
        return true;
    default:
        return false;
    }
}

// The module's weak copy of the situation observer's default.
inline void soSituationEventObserver::notifyEventChangeSituation(SituationKind, SituationKind, soModuleAccesser*) { }

// True unless the float is infinity or a NaN (its exponent bits are all ones). A weak helper of the math library:
// five modules have a copy, each right after its first caller.
inline bool mtIsNormal(float value) {
    bool result = true;
    u32 bits = *(u32*)&value;
    if (((bits >> 23) & 0xFF) == 0xFF) {
        result = false;
    }
    return result;
}


// sora_melee instances the article's builders call (declared only).

#include <so/so_singleton_concrete.h>

typedef void (soAnimCmdModule::*PikminSetAddressPackFn)(int, soAnimCmdAddressPackArraySeparate*);



wnPikminPikmin::wnPikminPikmin(s32 articleId, const wnArticleBuildInfo& info, const wnPikminPikminData* data) :
    wnWeaponBuilder<wnPikminPikminModuleAccesserBuildConfig>(
        "PikminPikmin", articleId, info,
        wnPikminPikminModuleAccesserBuildData(0x43, data, info.getHeapModule()->getInstanceHeap(),
                                              info.getHeapModule()->getNWModelInstanceHeap(),
                                              info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNoWord),
                                              (const void*)data->unk34, -1, &m_paramAccesser, data->unk84, data->unk90,
                                              data->unk94)),
    soDamageEventObserver(static_cast<soEventManager&>(m_moduleAccesser->getEventManageModule()).getManageId(), -1),
    soCollisionSearchEventObserver(static_cast<soEventManager&>(m_moduleAccesser->getEventManageModule()).getManageId(), -1),
    soSituationEventObserver(static_cast<soEventManager&>(m_moduleAccesser->getEventManageModule()).getManageId(), -1),
    m_data(data), m_waitAnimTable(data->m_waitAnimTable74),
    m_param(data->m_param78), m_paramAccesser(data->m_param78, data->m_particular7C),
    m_animCmdPack0(&m_animCmdTable0, (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance,
                   (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance),
    m_animCmdPack1(&m_animCmdTable1, (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance,
                   (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance),
    m_animCmdPack2(&m_animCmdTable2, (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance,
                   (soArrayFixed<const acAnimCmdConv*>*)&soSingletonConcrete<soArrayFixedNull<const acAnimCmdConv*> >::ms_instance),
    m_hitStatusTable((const soCollisionHitStatus*)data->m_hitStatusData, 0x34) {
    m_moduleAccesser->getAnimCmdModule().unk44(1, &m_animCmdPack0);
    m_moduleAccesser->getAnimCmdModule().unk44(2, &m_animCmdPack1);
    m_moduleAccesser->getAnimCmdModule().unk44(3, &m_animCmdPack2);
    m_moduleAccesser->getCollisionHitModule().add((soSet<soCollisionHitData>*)data->m_hitData, 0);
    soStatusUniqProcess* uniqProcs[0x34];
    uniqProcs[0] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[1] = &g_wnPikminPikminStatusUniqProcessTurn;
    uniqProcs[2] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[3] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[4] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[5] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[6] = &g_wnPikminPikminStatusUniqProcessGroundFollow;
    uniqProcs[7] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[8] = &g_wnPikminPikminStatusUniqProcessAirFollow;
    uniqProcs[9] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[10] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[11] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[12] = &g_wnPikminPikminStatusUniqProcessJump;
    uniqProcs[13] = &g_wnPikminPikminStatusUniqProcessJump;
    uniqProcs[14] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[15] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[16] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[17] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[18] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[19] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[20] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[21] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[22] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[23] = &g_wnPikminPikminStatusUniqProcessSpecialSCling;
    uniqProcs[24] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[25] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[26] = &g_wnPikminPikminStatusUniqProcessSpecialLwComp;
    uniqProcs[27] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[28] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[29] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[30] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[31] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[32] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[33] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[34] = &g_wnPikminPikminStatusUniqProcessCatchCommon;
    uniqProcs[35] = &g_wnPikminPikminStatusUniqProcessCatchCommon;
    uniqProcs[36] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[37] = &g_wnPikminPikminStatusUniqProcessCatchCommon;
    uniqProcs[38] = &g_wnPikminPikminStatusUniqProcessCatchCommon;
    uniqProcs[39] = &g_wnPikminPikminStatusUniqProcessCatchCommon;
    uniqProcs[40] = &g_wnPikminPikminStatusUniqProcessCatchCommon;
    uniqProcs[41] = &g_wnPikminPikminStatusUniqProcessCatchCommon;
    uniqProcs[42] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[43] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[44] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[45] = &g_wnPikminPikminStatusUniqProcessWaterFollow;
    uniqProcs[46] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[47] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[48] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[49] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[50] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    uniqProcs[51] = (soStatusUniqProcess*)&g_soStatusUniqProcessNull;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 0x34);
    Weapon::deactivate(false);
}

wnAnimCmdModuleSubBuilder<wnPikminAnimCmdModuleSubBuildConfig>::wnAnimCmdModuleSubBuilder(soModuleAccesser* acc,
                                                                                      const soModuleAccesserBuildData& bd) :
    m_unit0(acc, bd.getAnimCmdData(0, 0), bd.getAnimCmdData(0, 1), bd.getAnimCmdData(0, 2)),
    m_unit1(acc, bd.getAnimCmdData(1, 0), bd.getAnimCmdData(1, 1), bd.getAnimCmdData(1, 2)),
    m_unit2(acc, bd.getAnimCmdData(2, 0), bd.getAnimCmdData(2, 1), bd.getAnimCmdData(2, 2)),
    m_unit3(acc, bd.getAnimCmdData(3, 0), bd.getAnimCmdData(3, 1), bd.getAnimCmdData(3, 2)), m_unit4(acc),
    m_unit5(acc, bd.getAnimCmdData(5, 0), bd.getAnimCmdData(5, 1), bd.getAnimCmdData(5, 2)) { }

void wnPikminPikmin::activate(float lr, int variation, Vec3f* pos, int founderTaskId, int resourceId, int team, int initStatus,
                              float pullOutMotionRate, bool pullOut, int ownerTeam, float attackPowerMulScale) {
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, variation, 0, *pos, lr, team, 0, 2,
                        0x80, 0, 0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.unk4DHigh = 0;
    desc.flagsLowNibble = 0;
    Weapon::activate(&desc);

    m_moduleAccesser->getMotionModule().cacheAnimChrForce(0);
    m_moduleAccesser->getMotionModule().cacheAnimChrForce(7);
    m_moduleAccesser->getMotionModule().cacheAnimChrForce(8);
    m_moduleAccesser->getMotionModule().cacheAnimChrForce(9);
    m_moduleAccesser->getMotionModule().cacheAnimChrForce(0xB);
    m_animCmdTable0 = soArrayContractibleTable<const acAnimCmdConv*>(m_data->animCmdTable[0][variation], 0x3B);
    m_animCmdTable1 = soArrayContractibleTable<const acAnimCmdConv*>(m_data->animCmdTable[1][variation], 0x3B);
    m_animCmdTable2 = soArrayContractibleTable<const acAnimCmdConv*>(m_data->animCmdTable[2][variation], 0x3B);
    if (initStatus == 0) {
        if (m_moduleAccesser->getGroundModule().attachGround(0) == true) {
            m_moduleAccesser->getSituationModule().setKind(Situation_Ground, false);
        } else {
            m_moduleAccesser->getSituationModule().setKind(Situation_Air, false);
            initStatus = 10;
        }
    }
    m_moduleAccesser->getStatusModule().changeStatusForce(initStatus, m_moduleAccesser);
    if (initStatus == 3) {
        m_moduleAccesser->getWorkManageModule().setFloat(pullOutMotionRate, 0x21000000);
        if (pullOut == 1) {
            m_moduleAccesser->getWorkManageModule().onFlag(0x22000000);
        }
    }
    m_moduleAccesser->getWorkManageModule().setInt(variation, Work_Int_Variation);
    m_moduleAccesser->getVisibilityModule().setStatusDefault(0, 0, true);
    m_moduleAccesser->getVisibilityModule().setDefaultAll();
    m_moduleAccesser->getWorkManageModule().setInt(0, Work_Int_BloomStage);
    m_moduleAccesser->getWorkManageModule().setFloat(0.0f, Work_Float_TargetPosX);
    m_moduleAccesser->getWorkManageModule().setFloat(0.0f, Work_Float_TargetPosY);
    m_moduleAccesser->getWorkManageModule().offFlag(Work_Flag_Autonomy);
    m_moduleAccesser->getWorkManageModule().setInt(soValueAccesser::getConstantInt(m_moduleAccesser, 0x5DC9, 0), Work_Int_Life);
    getModuleAccesser()->getWorkManageModule().setInt(-1, Work_Int_AttackLogGroup);
    getModuleAccesser()->getLinkModule().setAnmFileTransactorLinkNo(3);
    soKineticEnergyStop* energy = dynamic_cast<soKineticEnergyStop*>(getModuleAccesser()->getKineticModule().getEnergy(5));
    energy->setStopSpeed(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFBF, 0));
    energy->enable();
    getModuleAccesser()->getWorkManageModule().setInt(ownerTeam, Work_Int_OwnerTeam);
    getModuleAccesser()->getTeamModule().set2nd(ownerTeam);
    getModuleAccesser()->getTeamModule().setHit2nd(ownerTeam);
    getModuleAccesser()->getParamCustomizeModule().setAttackPowerMulScale(attackPowerMulScale);
    getModuleAccesser()->getWorkManageModule().offFlag(Work_Flag_Chain);
}

void wnPikminPikmin::onDeactivate() {
    Weapon::onDeactivate();
    static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->catchCut(false, false);
    if (isActive() == 1) {
        unRefLogGroup();
    }
    StageObject* parent = m_moduleAccesser->getLinkModule().getParent(3);
    bool linked = true;
    int founder = m_moduleAccesser->getWorkManageModule().getInt(Work_Int_FounderTaskId);
    if (parent == NULL) {
        linked = m_moduleAccesser->getLinkModule().link(3, founder);
    } else if (founder != parent->m_taskId) {
        m_moduleAccesser->getLinkModule().unlink(3);
        if (m_moduleAccesser->getLinkModule().isLink(3) == false) {
            linked = m_moduleAccesser->getLinkModule().link(3, founder);
        }
    }
    if (linked == true) {
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x21) {
            wnPikminLinkEvent event(0x456);
            m_moduleAccesser->getLinkModule().sendEventParents(3, event);
        }
        wnPikminLinkEvent event(2);
        m_moduleAccesser->getLinkModule().sendEventParents(3, event);
    }
}

void wnPikminPikmin::processUpdate() {
    m_moduleAccesser->getWorkManageModule().offFlag(Work_Flag_Unk4);
    if (soSlow::getInstance()->isEstimate() == true && m_moduleAccesser->getStopModule().isStop() == false) {
        updateBloomState();
        updateAutonomy();
        if (m_moduleAccesser->getSituationModule().getKind() != Situation_Water &&
            m_moduleAccesser->getWorkManageModule().getInt(0x1000000C) >= 0) {
            m_moduleAccesser->getWorkManageModule().decInt(0x1000000C);
        }
    }
    m_moduleAccesser->getWorkManageModule().setFloat(0.0f, Work_Float_ActiveFrame);
    Weapon::processUpdate();
}

void wnPikminPikmin::processHit() {
    Weapon::processHit();
    int status = m_moduleAccesser->getStatusModule().getStatusKind();
    bool chained = wnPikminIsChainedStatus(status);
    if (chained == true) {
        if (m_moduleAccesser->getGroundModule().isTouch(grCollStatus::TOUCH_MASK_DOWN, 0) == true) {
            bool dying = wnPikminIsDyingStatus(status);
            if (dying == false) {
                if (m_moduleAccesser->getAreaModule().isEnableArea(0) != 0) {
                    if (m_moduleAccesser->getAreaModule().getEnviromentElementChecker()->isWater() != 0) {
                        return;
                    }
                }
                m_moduleAccesser->getSituationModule().setKind(Situation_Ground, false);
                m_moduleAccesser->getStatusModule().changeStatusRequest(6, m_moduleAccesser);
            }
        }
    } else if (isEnableDrownTrigger(status) == true &&
               m_moduleAccesser->getAreaModule().isEnableArea(0) == true &&
               m_moduleAccesser->getAreaModule().getEnviromentElementChecker()->isWater() == true) {
        m_moduleAccesser->getStatusModule().changeStatusRequest(0x2B, m_moduleAccesser);
        int waterAreaId = m_moduleAccesser->getAreaModule().getEnviromentElementChecker()->getWaterAreaId();
        m_moduleAccesser->getWorkManageModule().setInt(waterAreaId, 0x20000002);
    }
}

void wnPikminPikmin::setOwnerPos(Vec2f* pos) {
    m_moduleAccesser->getWorkManageModule().setFloat(pos->m_x, Work_Float_OwnerPosX);
    m_moduleAccesser->getWorkManageModule().setFloat(pos->m_y, Work_Float_OwnerPosY);
}

void wnPikminPikmin::setTargetPos(Vec2f* pos) {
    m_moduleAccesser->getWorkManageModule().setFloat(pos->m_x, Work_Float_TargetPosX);
    m_moduleAccesser->getWorkManageModule().setFloat(pos->m_y, Work_Float_TargetPosY);
}

void wnPikminPikmin::setOwnerConditionCurrent(int condition) {
    m_moduleAccesser->getWorkManageModule().setInt(condition, 0x1000000F);
}

void wnPikminPikmin::setOwnerConditionFollow(int condition) {
    m_moduleAccesser->getWorkManageModule().setInt(condition, Work_Int_OwnerConditionFollow);
}

void wnPikminPikmin::setOwnerLrCurrent(float lr) {
    m_moduleAccesser->getWorkManageModule().setFloat(lr, Work_Float_OwnerLrCurrent);
}

void wnPikminPikmin::setOwnerLrFollow(float lr) {
    m_moduleAccesser->getWorkManageModule().setFloat(lr, Work_Float_OwnerLrFollow);
}

bool wnPikminPikmin::isLiberty() {
    int status = m_moduleAccesser->getStatusModule().getStatusKind();
    bool result;
    switch (status) {
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
        result = true;
        break;
    default:
        result = false;
        break;
    }
    return result;
}

bool wnPikminPikmin::isEnableHold() {
    int status = m_moduleAccesser->getStatusModule().getStatusKind();
    bool dying = wnPikminIsDyingStatus(status);
    if (dying == true) {
        return false;
    }
    switch (status) {
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
        return false;
    }
    Vec2f diff = getTargetDiffVec();
    int normal = mtIsNormal(diff.m_x) && mtIsNormal(diff.m_y);
    bool enable = normal == 1;
    if (enable) {
        soModuleAccesser* acc = m_moduleAccesser;
        float limit = static_cast<soParamAccesser*>(acc->getWorkManageModule().getParamAccesser())->getParamFloat(acc, 0xFAD, 0);
        enable = diff.length() <= limit;
    }
    return enable;
}

float wnPikminPikmin::getParamFloat(int index) {
    soModuleAccesser* acc = m_moduleAccesser;
    soParamAccesser* params = (soParamAccesser*)acc->getWorkManageModule().getParamAccesser();
    return params->getParamFloat(acc, index, 0);
}

const void* wnPikminPikmin::getWaitAnimTable() {
    return m_waitAnimTable;
}

// The simple link events are temporaries in the original (their stack slots come after the named locals); the cast
// lets one bind to the non-const reference parameter.
void wnPikminPikmin::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Weapon::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    switch (statusKind) {
    case 0x1E:
    case 0x2C: {
        m_moduleAccesser->getLinkModule().sendEventParents(1, static_cast<soLinkEventArgs&>(wnPikminLinkEvent(2)));
        detachConstraint(false);
        return;
    }
    case 4:
        if (m_moduleAccesser->getLinkModule().isValidParentShape(3) == true) {
            Vec2f center = m_moduleAccesser->getLinkModule().getParentShapeCenterPos(3);
            m_moduleAccesser->getGroundModule().setShapeSafePos(&center, 0);
        }
        break;
    case 0x13:
    case 0x21:
        if (m_moduleAccesser->getGroundModule().attachGround(0) == true) {
            m_moduleAccesser->getSituationModule().setKind(Situation_Ground, false);
            m_moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Ground_Cliff_Stop, 0);
        }
        break;
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29: {
        wnPikminLinkEventCling event(0xB, statusKind + 0x50);
        m_moduleAccesser->getLinkModule().sendEventNodes(0, event, 0);
        soModuleAccesser* acc = m_moduleAccesser;
        soLinkModule& link = acc->getLinkModule();
        soWorkManageModule& work = acc->getWorkManageModule();
        work.setInt(link.getNodeTaskId(0), 0x20000001);
        m_moduleAccesser->getWorkManageModule().setInt(event.unkC, 0x20000002);
        m_moduleAccesser->getWorkManageModule().setInt(event.unk10, 0x20000003);
        break;
    }
    case 0x15:
        m_moduleAccesser->getWorkManageModule().setInt(-1, 0x20000000);
        break;
    case 0x2F: {
        if (m_moduleAccesser->getLinkModule().isLink(3) == true) {
            m_moduleAccesser->getLinkModule().unlink(3);
        }
        soModuleAccesser* acc = m_moduleAccesser;
        soWorkManageModule& work = acc->getWorkManageModule();
        soLinkModule& link = acc->getLinkModule();
        if (link.link(3, work.getInt(0x20000000)) == false) {
            return;
        }
        soModuleAccesser* acc2 = m_moduleAccesser;
        soWorkManageModule& work2 = acc2->getWorkManageModule();
        soLinkModule& link2 = acc2->getLinkModule();
        link2.setModelConstraintPosOrt(3, 4, work2.getInt(0x20000001), 3, true);
        break;
    }
    case 0x33: {
        m_moduleAccesser->getLinkModule().sendEventParents(1, static_cast<soLinkEventArgs&>(wnPikminLinkEvent(0x45C)));
        break;
    }
    case 0x22:
        ((soCatchModule*)m_moduleAccesser->m_enumerationStart->m_catchModule)->setCatch(-1);
        break;
    case 0x2E:
        m_moduleAccesser->getWorkManageModule().offFlag(Work_Flag_Autonomy);
        break;
    case 1:
        m_moduleAccesser->getWorkManageModule().offFlag(0x22000000);
        if (prevStatusKind == 0x21) {
            m_moduleAccesser->getWorkManageModule().onFlag(0x22000000);
        }
        break;
    }
    switch (prevStatusKind) {
    case 0x21:
        if (statusKind != 0x22) {
            m_moduleAccesser->getLinkModule().sendEventParents(3, static_cast<soLinkEventArgs&>(wnPikminLinkEvent(0x456)));
        }
        break;
    case 0x22:
        if (statusKind == 0x23) {
            m_moduleAccesser->getWorkManageModule().offFlag(0x22000000);
            m_moduleAccesser->getWorkManageModule().offFlag(0x22000001);
            m_moduleAccesser->getWorkManageModule().offFlag(0x22000002);
            m_moduleAccesser->getWorkManageModule().offFlag(0x22000003);
            m_moduleAccesser->getLinkModule().sendEventParents(3, static_cast<soLinkEventArgs&>(wnPikminLinkEvent(0x455)));
        }
        break;
    case 0x2F:
        if (m_moduleAccesser->getWorkManageModule().getInt(Work_Int_AttackLogGroup) >= 0) {
            m_moduleAccesser->getCollisionAttackModule().unRefLogGroup(0);
            m_moduleAccesser->getWorkManageModule().setInt(-1, Work_Int_AttackLogGroup);
        }
        break;
    case 0x15:
        if (statusKind != 0x17) {
            resetTeamOwnerId();
        }
        break;
    case 0x11:
    case 0x13:
    case 0x16:
    case 0x17:
    case 0x1D:
        resetTeamOwnerId();
        break;
    }
    updateHitStatus();
    updateAttackInfoStatus();
}

void wnPikminPikmin::renderDebug() {
    StageObject::renderDebug();
}

void wnPikminPikmin::syncLr(float lr) {
    m_moduleAccesser->getPostureModule().setLr(lr);
    m_moduleAccesser->getPostureModule().updateRotYLr();
}

void wnPikminPikmin::syncPos(Vec2f* pos) {
    m_moduleAccesser->getPostureModule().setPos(&Vec3f(*pos, 0.0f));
}

bool wnPikminPikmin::attachGround() {
    bool result = m_moduleAccesser->getGroundModule().attachGround(0);
    if (result == true) {
        m_moduleAccesser->getSituationModule().setKind(Situation_Ground, false);
    }
    return result;
}

int wnPikminPikmin::getVariation() {
    return m_moduleAccesser->getWorkManageModule().getInt(Work_Int_Variation);
}

static inline float wnPikminParamFloat(soModuleAccesser* acc, int id) {
    return static_cast<soParamAccesser*>(acc->getWorkManageModule().getParamAccesser())->getParamFloat(acc, id, 0);
}

bool wnPikminPikmin::isEnableSort() {
    int status = m_moduleAccesser->getStatusModule().getStatusKind();
    bool dying = wnPikminIsDyingStatus(status);
    if (dying == true) {
        return false;
    }
    if (isAutonomy() == true || isLiberty() == true) {
        Vec2f diff = getTargetDiffVec();
        int normal = mtIsNormal(diff.m_x) && mtIsNormal(diff.m_y);
        if (normal == 0 || diff.length() > wnPikminParamFloat(m_moduleAccesser, 0xFBC)) {
            return false;
        }
    }
    bool result;
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x10:
    case 0x13:
    case 0x15:
    case 0x19:
    case 0x1A:
    case 0x1C:
        result = false;
        break;
    default:
        result = true;
        break;
    }
    return result;
}

bool wnPikminPikmin::isNeedSortRepond() {
    bool result;
    int status = m_moduleAccesser->getStatusModule().getStatusKind();
    bool dying = wnPikminIsDyingStatus(status);
    if (dying == true) {
        result = false;
    } else {
        switch (status) {
        case 0x19:
        case 0x1A:
            result = false;
            break;
        default:
            if (isAutonomy() == true) {
                result = true;
            } else {
                switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
                case 0x17:
                    result = true;
                    break;
                default:
                    result = false;
                    break;
                }
            }
            break;
        }
    }
    return result;
}

__declspec(weak) Vec2f wnPikminPikmin::getTargetDiffVec() {
    Vec2f current(getModuleAccesser()->getPostureModule().getPos().m_x, getModuleAccesser()->getPostureModule().getPos().m_y);
    // A temporary keeps the constructor's return register as the left operand of the subtraction.
    return Vec2f(getModuleAccesser()->getWorkManageModule().getFloat(Work_Float_TargetPosX),
                 getModuleAccesser()->getWorkManageModule().getFloat(Work_Float_TargetPosY)) - current;
}

void wnPikminPikmin::onStatusFlag(u32 flag) {
    m_moduleAccesser->getWorkManageModule().onFlag(flag);
}

void wnPikminPikmin::setStatusFloat(float value, u32 index) {
    m_moduleAccesser->getWorkManageModule().setFloat(value, index);
}

void wnPikminPikmin::onInstanceFlag(u32 flag) {
    m_moduleAccesser->getWorkManageModule().onFlag(flag);
}

bool wnPikminPikmin::isAutonomy() {
    return m_moduleAccesser->getWorkManageModule().isFlag(Work_Flag_Autonomy);
}

bool wnPikminPikmin::isEnableDrownTrigger(int status) {
    bool dying = wnPikminIsDyingStatus(status);
    if (dying == true) {
        return false;
    }
    bool chained = wnPikminIsChainedStatus(status);
    if (chained == true) {
        return false;
    }
    return true;
}

bool wnPikminPikmin::isEnableReflect() {
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x10:
    case 0x13:
    case 0x15:
    case 0x1C:
        return true;
    default:
        return false;
    }
}

void wnPikminPikmin::updateHitStatus() {
    int hitStatus;
    if (m_moduleAccesser->getWorkManageModule().isFlag(Work_Flag_Autonomy) == true) {
        hitStatus = 0;
    } else {
        int status = m_moduleAccesser->getStatusModule().getStatusKind();
        hitStatus = m_hitStatusTable.at(status);
    }
    if (hitStatus == 3) {
        m_moduleAccesser->getCollisionHitModule().sleep(true);
    } else {
        m_moduleAccesser->getCollisionHitModule().sleep(false);
    }
    m_moduleAccesser->getCollisionHitModule().setWhole(hitStatus, 0);
}

void wnPikminPikmin::updateAttackInfoStatus() {
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x14:
    case 0x1B:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2F:
        updateLogAttackInfo();
    }
}

void wnPikminPikmin::notifyEventOnDamage(soDamage* damage, bool unk1, soModuleAccesser* moduleAccesser) {
    if (isAcceptDamage(damage) == 0) {
        return;
    }
    if (damage->m_damageAdd > 0.0f) {
        getModuleAccesser()->getWorkManageModule().subInt((int)damage->m_damageAdd, Work_Int_Life);
        if (getModuleAccesser()->getWorkManageModule().getInt(Work_Int_Life) <= 0) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(0x1E, m_moduleAccesser);
            return;
        }
    }
    u32 hit = 0;
    if (getModuleAccesser()->getStatusModule().getStatusKind() == 0x17 && damage->m_powerMax > 0.0f &&
        soUtilityLotService::lotRate(damage->m_powerMax / (float)soValueAccesser::getConstantInt(m_moduleAccesser, 0x5DC6, 0)) != 0) {
        m_moduleAccesser->getStatusModule().changeStatusRequest(0x18, m_moduleAccesser);
        hit = 1;
    } else if (damage->m_powerMax <= 0.0f) {
        if (getModuleAccesser()->getLinkModule().isModelConstraint() == 0) {
            hit = 1;
        }
    } else {
        hit = 1;
        m_moduleAccesser->getStatusModule().changeStatusRequest(0x31, m_moduleAccesser);
        float flyFrame = damage->m_reaction * soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFD7, 0);
        getModuleAccesser()->getWorkManageModule().setInt((int)flyFrame, 0x20000000);
        if (damage->m_reaction > 0.0f) {
            int frames = soStopModuleImpl::calcHitStopFrame(damage->m_powerMax, s_hitStopRate, s_hitStopBase, 1.0f, s_hitStopMax);
            getModuleAccesser()->getStopModule().setHitStopFrame(frames, true);
        }
    }
    if (hit == 1) {
        float angle;
        int vector = damage->m_attackData.m_vector;
        float degrees = (float)vector;
        if (vector == 0x169) {
            angle = 0.017453292f * soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFBE, 0);
        } else {
            angle = 0.017453292f * degrees;
        }
        Vec2f speed;
        speed.m_x = 0.0f;
        speed.m_y = 0.0f;
        if (damage->m_attackData.m_vector == 0x16D) {
            speed = damage->m_speed;
        } else {
            float magnitude = damage->m_reaction * soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFD6, 0);
            float c = cos(angle);
            speed.m_x = -damage->m_lr * (magnitude * c);
            speed.m_y = magnitude * (float)sin(angle);
        }
        soKineticEnergyStop* energy = dynamic_cast<soKineticEnergyStop*>(getModuleAccesser()->getKineticModule().getEnergy(5));
        if (energy != NULL) {
            energy->m_speed = speed;
        }
    }
}

void wnPikminPikmin::notifyEventLink(soLinkEventArgs* args, soModuleAccesser* moduleAccesser, StageObject* sender, int unk4) {
    switch (args->m_eventKind) {
    case 8:
        if (m_moduleAccesser->getStatusModule().getStatusKind() != 0x21) {
            args->_0x4 = false;
        } else {
            m_moduleAccesser->getStatusModule().changeStatusRequest(0x22, m_moduleAccesser);
            ((wnPikminLinkEventBind*)args)->nodeId = m_moduleAccesser->getModelModule().getCorrectNodeId(0xD);
            args->_0x4 = true;
        }
        return;
    case 9:
        static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->setSendCutEvent(false);
        if (m_moduleAccesser->getGroundModule().isTouch(grCollStatus::TOUCH_MASK_DOWN, 0) == false) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(10, m_moduleAccesser);
        } else if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x22 ||
                   m_moduleAccesser->getStatusModule().getStatusKind() == 0x23 ||
                   m_moduleAccesser->getStatusModule().getStatusKind() == 0x24 ||
                   m_moduleAccesser->getStatusModule().getStatusKind() == 0x25) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(0x24, m_moduleAccesser);
        }
        return;
    case 0x3D:
        if (unk4 == 3) {
            if (sender->soGetKind() == 2 && sender->soGetSubKind() == 0x90) {
                m_moduleAccesser->getWorkManageModule().onFlag(Work_Flag_Unk4);
                detachChain(8);
            } else if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x17 &&
                       m_moduleAccesser->getWorkManageModule().isFlag(0x22000000) == false) {
                m_moduleAccesser->getStatusModule().changeStatusRequest(0x18, m_moduleAccesser);
            }
        }
        break;
    case 2:
    case 0x38:
        if (unk4 == 3 && m_moduleAccesser->getStatusModule().getStatusKind() == 0x17) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(0x18, m_moduleAccesser);
        }
        break;
    case 0x37:
        if (unk4 == 3 && m_moduleAccesser->getLinkModule().isModelConstraint() == true) {
            m_moduleAccesser->getVisibilityModule().setWhole(((wnPikminLinkEventVisibility*)args)->visible);
        }
        break;
    }
    if (sender->soGetKind() == 0 && sender->soGetSubKind() == 0x19 && unk4 == 1) {
        switch (args->m_eventKind) {
        case 0x457:
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->catchCut(false, false);
            if (m_moduleAccesser->getGroundModule().isTouch(grCollStatus::TOUCH_MASK_DOWN, 0) == false) {
                m_moduleAccesser->getStatusModule().changeStatusRequest(10, m_moduleAccesser);
            } else if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x22 ||
                       m_moduleAccesser->getStatusModule().getStatusKind() == 0x23 ||
                       m_moduleAccesser->getStatusModule().getStatusKind() == 0x24 ||
                       m_moduleAccesser->getStatusModule().getStatusKind() == 0x25) {
                m_moduleAccesser->getStatusModule().changeStatusRequest(0x24, m_moduleAccesser);
            }
            break;
        case 2: {
            int status = m_moduleAccesser->getStatusModule().getStatusKind();
            bool dying = wnPikminIsDyingStatus(status);
            if (!dying) {
                m_moduleAccesser->getStatusModule().changeStatusRequest(0x1F, m_moduleAccesser);
            }
            unRefLogGroup();
            break;
        }
        }
    }
    if (sender->soGetKind() == 0 && unk4 == 3) {
        switch (args->m_eventKind) {
        case 0x454:
            if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x17 && m_moduleAccesser->getLinkModule().isLink(3) == true) {
                m_moduleAccesser->getStatusModule().changeStatusRequest(0x18, m_moduleAccesser);
            }
            break;
        }
    }
    Weapon::notifyEventLink(args, moduleAccesser, sender, unk4);
}

void wnPikminPikmin::detachConstraint(bool force) {
    if (m_moduleAccesser->getLinkModule().isModelConstraint() != 0 || force != 0) {
        Vec3f pos = m_moduleAccesser->getModelModule().getNodeGlobalPosition(5, true);
        pos.m_z = m_moduleAccesser->getGroundModule().getZ();
        m_moduleAccesser->getPostureModule().setPos(&pos);
        m_moduleAccesser->getPostureModule().setRot(&Vec3f(0.0f, 0.0f, 0.0f), 0);
        if (m_moduleAccesser->getLinkModule().isModelConstraint() == true) {
            m_moduleAccesser->getLinkModule().removeModelConstraint(true);
        }
        updateNodeSRT();
        pos = m_moduleAccesser->getModelModule().getTopNodeGlobalPosFromNode(5, &pos);
        pos.m_z = m_moduleAccesser->getGroundModule().getZ();
        m_moduleAccesser->getPostureModule().setPos(&pos);
    }
}

void wnPikminPikmin::setPowerMulStatus(float power) {
    m_moduleAccesser->getCollisionAttackModule().setPowerMulStatus(power);
}

void wnPikminPikmin::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (m_moduleAccesser->getWorkManageModule().getFloat(Work_Float_ActiveFrame) < power) {
        m_moduleAccesser->getWorkManageModule().setFloat(power, Work_Float_ActiveFrame);
    }
}

bool wnPikminPikmin::isHitStopStatus() {
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 0xE:
    case 0x10:
    case 0x13:
    case 0x15:
    case 0x1C:
    case 0x25:
    case 0x2F:
        return true;
    default:
        return false;
    }
}

bool wnPikminPikmin::isConstraintTarget(u32 taskId) {
    bool result = false;
    if (m_moduleAccesser->getLinkModule().isModelConstraint() == true) {
        bool matches = true;
        if (taskId != -1 && taskId != m_moduleAccesser->getLinkModule().getParentTaskId(3)) {
            matches = false;
        }
        if (matches) {
            result = true;
        }
    }
    return result;
}

bool wnPikminPikmin::notifyEventCollisionAttackCheck(u32 flags) {
    if (isHitStopStatus() != 0) {
        if (m_moduleAccesser->getWorkManageModule().getFloat(Work_Float_ActiveFrame) > 0.0f) {
            setHitStop(m_moduleAccesser->getWorkManageModule().getFloat(Work_Float_ActiveFrame), 0, 1.0f);
        }
    }
    // HYPOTHESIS: bit 3 of the attack check flags asks whether the attack may be reflected.
    union {
        u32 raw;
        struct {
            u32 unk0 : 28;
            u32 reflectable : 1;
            u32 unk29 : 3;
        } bits;
    } check;
    check.raw = flags;
    u32 reflectable = check.bits.reflectable;
    if (reflectable != 0) {
        reflectable = m_moduleAccesser->getReflectModule().isReflect() == 1;
    }
    u32 otherTeam = reflectable;
    if (reflectable != 0) {
        soReflectModule& reflect = m_moduleAccesser->getReflectModule();
        otherTeam = reflect.getTeam() != m_moduleAccesser->getTeamModule().getTeam()->getNo();
    }
    u32 enable = otherTeam;
    if (otherTeam != 0) {
        enable = isEnableReflect() == 1;
    }
    bool result;
    if (enable != 0) {
        Vec2f accelMul;
        accelMul.m_x = -m_moduleAccesser->getReflectModule().getSpeedMul();
        accelMul.m_y = 1.0f;
        Vec2f speedMul;
        speedMul.m_x = -m_moduleAccesser->getReflectModule().getSpeedMul();
        speedMul.m_y = 1.0f;
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x15) {
            accelMul.m_x = 1.0f;
            speedMul.m_y = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFBB, 0);
        }
        result = reflectRequest(&speedMul, &accelMul);
    } else {
        result = false;
    }
    return result;
}

void wnPikminPikmin::resetTeamOwnerId() {
    m_moduleAccesser->getWorkManageModule().offFlag(Work_Flag_Reflected);
    m_moduleAccesser->getReflectModule().resetInfo();
    m_moduleAccesser->getTeamModule().setTeamOwnerId(m_moduleAccesser->getWorkManageModule().getInt(Work_Int_FounderTaskId));
    int owner2nd = m_moduleAccesser->getWorkManageModule().getInt(Work_Int_OwnerTeam);
    m_moduleAccesser->getTeamModule().set2nd(owner2nd);
    m_moduleAccesser->getTeamModule().setHit2nd(owner2nd);
}

void wnPikminPikmin::setTeam(int team, int teamOwnerId) {
    soModuleAccesser* acc = m_moduleAccesser;
    acc->getTeamModule().setTeam(team, false);
    acc->getTeamModule().setHitTeam(team);
    acc->getTeamModule().set2nd(teamOwnerId);
    acc->getTeamModule().setHit2nd(teamOwnerId);
}

void wnPikminPikmin::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (collisionLog != NULL && m_moduleAccesser->getStatusModule().getStatusKind() == 0x15) {
        if (collisionLog->m_kind == 3) {
            if (collisionLog->m_teamNo != m_moduleAccesser->getTeamModule().getTeam()->getNo() &&
                m_moduleAccesser->getReflectModule().isReflect() == 1) {
                m_moduleAccesser->getWorkManageModule().onFlag(0x22000001);
            }
        } else if (collisionLog->m_kind != 2) {
            if (collisionLog->m_taskCategory != 10 ||
                collisionLog->m_teamNo == m_moduleAccesser->getTeamModule().getTeam()->getNo()) {
                return;
            }
            if ((m_moduleAccesser->getLinkModule().isModelConstraint() != 1 ||
                 (u32)collisionLog->m_taskId != m_moduleAccesser->getLinkModule().getParentTaskId(3)) &&
                gfTask::getTask(collisionLog->m_taskId) != NULL) {
                m_moduleAccesser->getWorkManageModule().setInt(collisionLog->m_taskId, 0x20000000);
                m_moduleAccesser->getWorkManageModule().setInt(collisionLog->m_collsionIndex, 0x20000001);
            }
        }
    }
}

bool wnPikminPikmin::notifyEventCollisionSearchCheck() {
    bool result;
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x15) {
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x22000001) != 0) {
            m_moduleAccesser->getWorkManageModule().offFlag(0x22000001);
            m_moduleAccesser->getWorkManageModule().setInt(-1, 0x20000000);
            m_moduleAccesser->getWorkManageModule().setInt(0, 0x20000001);
            // The original tests the falling direction and never uses the result (the compare is still in the code).
            float fallDir = 1.0f;
            if (m_moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).m_y < 0.0f) {
                fallDir = -1.0f;
            }
            result = reflectRequest(&Vec2f(-m_moduleAccesser->getReflectModule().getSpeedMul(),
                                           soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFBB, 0)),
                                    &Vec2f(1.0f, 1.0f));
        } else if (m_moduleAccesser->getWorkManageModule().getInt(0x20000000) == -1) {
            result = false;
        } else {
            if (m_moduleAccesser->getLinkModule().isLink(3) == true) {
                m_moduleAccesser->getLinkModule().unlink(3);
            }
            if (m_moduleAccesser->getLinkModule().link(3, m_moduleAccesser->getWorkManageModule().getInt(0x20000000)) == false) {
                result = false;
            } else {
                soModuleAccesser* acc2 = m_moduleAccesser;
                soWorkManageModule& work2 = acc2->getWorkManageModule();
                soLinkModule& link2 = acc2->getLinkModule();
                link2.setModelConstraintPosOrt(3, 0, ftExternalValueAccesser::getNodeIdFromHitNo(work2.getInt(0x20000001)), 3, true);
                m_moduleAccesser->getLinkModule().setAttribute(3, soLinkConnection::Attribute(4), true);
                float base = (float)soValueAccesser::getConstantInt(m_moduleAccesser, 0x5DC3, 0);
                float remain = base - m_moduleAccesser->getLinkModule().getParentDamage(3);
                if (remain < 0.0f) {
                    remain = 0.0f;
                }
                float clatter = remain + (float)soValueAccesser::getConstantInt(m_moduleAccesser, 0x5DC4, 0);
                soControllerModule& controller = m_moduleAccesser->getControllerModule();
                controller.startClatter(clatter, 1.0f, (float)soValueAccesser::getConstantInt(m_moduleAccesser, 0x5DC5, 0), 0, -1, 0, false);
                m_moduleAccesser->getStatusModule().changeStatusRequest(0x17, m_moduleAccesser);
                result = true;
            }
        }
    } else {
        result = false;
    }
    return result;
}

bool wnPikminPikmin::isAcceptDamage(soDamage* damage) {
    int status = m_moduleAccesser->getStatusModule().getStatusKind();
    bool dying = wnPikminIsDyingStatus(status);
    bool result;
    if (dying == true) {
        result = false;
    } else if (damage->m_attackData.m_attribute == soCollisionAttackData::Attribute_Flower) {
        result = false;
    } else if (getVariation() == 0 && damage->m_attackData.m_attribute == soCollisionAttackData::Attribute_Fire) {
        result = false;
    } else if (getVariation() == 1 && damage->m_attackData.m_attribute == soCollisionAttackData::Attribute_Electric) {
        result = false;
    } else if (getVariation() == 2 && damage->m_attackData.m_attribute == soCollisionAttackData::Attribute_Water) {
        result = false;
    } else {
        result = true;
    }
    return result;
}

bool wnPikminPikmin::reflectRequest(Vec2f* speedMul, Vec2f* accelMul) {
    m_moduleAccesser->getWorkManageModule().onFlag(Work_Flag_Reflected);
    m_moduleAccesser->getPostureModule().reverseLr();
    m_moduleAccesser->getPostureModule().updateRotYLr();
    int team = m_moduleAccesser->getReflectModule().getTeam();
    m_moduleAccesser->getTeamModule().setTeam(team, true);
    m_moduleAccesser->getTeamModule().setHitTeam(team);
    m_moduleAccesser->getTeamModule().setTeamOwnerId(m_moduleAccesser->getReflectModule().getTaskId());
    m_moduleAccesser->getTeamModule().set2nd(-1);
    m_moduleAccesser->getTeamModule().setHit2nd(-1);
    if (speedMul->m_x != 1.0f || speedMul->m_y != 1.0f) {
        m_moduleAccesser->getKineticModule().mulSpeed(&Vec3f(speedMul->m_x, speedMul->m_y, 1.0f), soKineticEnergy::AttributeFlag(1));
    }
    if (accelMul->m_x != 1.0f || accelMul->m_y != 1.0f) {
        m_moduleAccesser->getKineticModule().mulAccel(&Vec3f(accelMul->m_x, accelMul->m_y, 1.0f), soKineticEnergy::AttributeFlag(1));
    }
    return false;
}

void wnPikminPikmin::attachChain(int unk1, int unk2, int logGroup) {
    m_moduleAccesser->getWorkManageModule().onFlag(Work_Flag_Chain);
    m_moduleAccesser->getStatusModule().changeStatusRequest(0x2E, m_moduleAccesser);
    m_moduleAccesser->getWorkManageModule().setInt(unk1, 0x20000000);
    m_moduleAccesser->getWorkManageModule().setInt(unk2, 0x20000001);
    if (logGroup >= 0) {
        m_moduleAccesser->getWorkManageModule().setInt(logGroup, Work_Int_AttackLogGroup);
        m_moduleAccesser->getCollisionAttackModule().refLogGroup(0, logGroup);
    } else {
        m_moduleAccesser->getWorkManageModule().setInt(-1, Work_Int_AttackLogGroup);
    }
}

void wnPikminPikmin::detachChain(int status) {
    if (m_moduleAccesser->getWorkManageModule().isFlag(Work_Flag_Chain) != 0 &&
        (m_moduleAccesser->getStatusModule().getStatusKind() == 0x2E ||
         m_moduleAccesser->getStatusModule().getStatusKind() == 0x2F ||
         m_moduleAccesser->getStatusModule().getStatusKind() == 0x30)) {
        m_moduleAccesser->getWorkManageModule().offFlag(Work_Flag_Chain);
        detachConstraint(true);
        m_moduleAccesser->getStatusModule().changeStatusRequest(status, m_moduleAccesser);
        if (m_moduleAccesser->getLinkModule().isLink(3) == true) {
            m_moduleAccesser->getLinkModule().unlink(3);
        }
        StageObject* parent = m_moduleAccesser->getLinkModule().getParent(3);
        int founder = m_moduleAccesser->getWorkManageModule().getInt(Work_Int_FounderTaskId);
        if (parent == NULL) {
            m_moduleAccesser->getLinkModule().link(3, founder);
        } else if (founder != parent->m_taskId) {
            m_moduleAccesser->getLinkModule().unlink(3);
            if (m_moduleAccesser->getLinkModule().isLink(3) == false) {
                m_moduleAccesser->getLinkModule().link(3, founder);
            }
        }
        setGroundShapeSafePosWithAncestor();
        unRefLogGroup();
    }
}

void wnPikminPikmin::unRefLogGroup() {
    if (m_moduleAccesser->getWorkManageModule().getInt(Work_Int_AttackLogGroup) >= 0) {
        m_moduleAccesser->getCollisionAttackModule().unRefLogGroup(0);
        m_moduleAccesser->getWorkManageModule().setInt(-1, Work_Int_AttackLogGroup);
    }
}

void wnPikminPikmin::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    bool isAir = false;
    if (kind == Situation_Air) {
        isAir = true;
    }
    m_moduleAccesser->getWorkManageModule().setInt(isAir, Work_Int_IsAir);
}

int wnPikminPikmin::getCatchKind() {
    if (m_moduleAccesser->getLinkModule().isLinked(0) == false) {
        return 0;
    }
    StageObject* node = m_moduleAccesser->getLinkModule().getNode(0);
    if (node == NULL) {
        return 0;
    }
    return node->soGetKind();
}

void wnPikminPikmin::changeStatus(int statusKind) {
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x1E:
    case 0x1F:
    case 0x2C:
        return;
    default:
        Weapon::changeStatus(statusKind);
        return;
    }
}

void wnPikminPikmin::setJostlePriority(int priority) {
    m_moduleAccesser->getJostleModule().unk44(priority);
}

void wnPikminPikmin::setVisible(u8 visible) {
    m_moduleAccesser->getVisibilityModule().setWhole(visible);
}

void wnPikminPikmin::linkOwner(int unk, int ownerTaskId) {
    Weapon::linkOwner(unk, ownerTaskId);
    if (unk == 1) {
        m_moduleAccesser->getLinkModule().setAttribute(1, soLinkConnection::Attribute(2), true);
        m_moduleAccesser->getLinkModule().setAttribute(1, soLinkConnection::Attribute(0xD), true);
        m_moduleAccesser->getLinkModule().setAttribute(1, soLinkConnection::Attribute(0x10), true);
    }
}

void wnPikminPikmin::setOwnerInfo(wnPikminPikminOwnerInfo* owner, wnPikminPikminOwnerInfo* follow) {
    setOwnerPos((Vec2f*)&owner->unk0);
    setOwnerConditionCurrent((int)owner->unkc.unkc >> 27);
    setOwnerLrCurrent(owner->getLr());
    setTargetPos((Vec2f*)&follow->unk0);
    setOwnerLrFollow(follow->getLr());
    setOwnerConditionFollow((int)follow->unkc.unkc >> 27);
    u8 slot = follow->getSlot();
    m_moduleAccesser->getWorkManageModule().setInt(slot, Work_Int_OwnerSlot);
}

void wnPikminPikmin::processFixPosition() {
    Weapon::processFixPosition();
    if (soSlow::getInstance()->isEstimate() == true) {
        if (m_moduleAccesser->getStopModule().isStop() == false) {
            switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
            case 7:
                const Vec3f& pos = m_moduleAccesser->getPostureModule().getPos();
                Vec2f current(pos.m_x, pos.m_y);
                Vec2f diff = Vec2f(getModuleAccesser()->getWorkManageModule().getFloat(Work_Float_TargetPosX),
                                   getModuleAccesser()->getWorkManageModule().getFloat(Work_Float_TargetPosY)) -
                             current;
                float lr = m_moduleAccesser->getPostureModule().getLr();
                float ownerLr = m_moduleAccesser->getWorkManageModule().getFloat(Work_Float_OwnerLrCurrent);
                if (lr * diff.m_x < 0.0f && lr * ownerLr < 0.0f) {
                    m_moduleAccesser->getKineticModule().clearSpeedAll();
                    m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
                }
                break;
            }
        }
    }
}

void wnPikminPikmin::updateBloomState() {
    int stage = m_moduleAccesser->getWorkManageModule().getInt(Work_Int_BloomStage);
    if (stage < 2) {
        m_moduleAccesser->getWorkManageModule().incInt(Work_Int_BloomFrame);
        int frame = m_moduleAccesser->getWorkManageModule().getInt(Work_Int_BloomFrame);
        if (stage == 0 && (float)frame >= m_param->bloomFrame1) {
            m_moduleAccesser->getVisibilityModule().setStatusDefault(0, 1, true);
            m_moduleAccesser->getWorkManageModule().setInt(1, Work_Int_BloomStage);
        } else if (stage == 1 && (float)frame >= m_param->bloomFrame2) {
            m_moduleAccesser->getVisibilityModule().setStatusDefault(0, 2, true);
            m_moduleAccesser->getWorkManageModule().setInt(2, Work_Int_BloomStage);
            wnPikminLinkEvent event(0x45B);
            m_moduleAccesser->getLinkModule().sendEventParents(1, event);
        } else {
            return;
        }
        m_moduleAccesser->getVisibilityModule().setDefaultAll();
    }
}

void wnPikminPikmin::updateAutonomy() {
    int status = m_moduleAccesser->getStatusModule().getStatusKind();
    if (status == 0x33 || (u32)(status - 0x2E) <= 1) {
        return;
    }
    Vec2f diff = getTargetDiffVec();
    bool normal = mtIsNormal(diff.m_x) && mtIsNormal(diff.m_y);
    if (normal == 1) {
        // BYTES: the accesser of the first range test is a local of this function, set inside the condition. Read
        // through wnPikminParamFloat it is numbered above the work module of the frame store below, which then
        // takes r28 instead of r29 (register graph).
        soModuleAccesser* acc;
        if (m_moduleAccesser->getWorkManageModule().isFlag(Work_Flag_Autonomy) == false &&
            (acc = m_moduleAccesser, diff.length() >= static_cast<soParamAccesser*>(acc->getWorkManageModule().getParamAccesser())->getParamFloat(acc, 0xFA2, 0))) {
            m_moduleAccesser->getWorkManageModule().onFlag(Work_Flag_Autonomy);
            m_moduleAccesser->getWorkManageModule().setInt(soValueAccesser::getConstantInt(m_moduleAccesser, 24000, 0), Work_Int_AutonomyFrame);
            updateHitStatus();
        } else if (m_moduleAccesser->getWorkManageModule().isFlag(Work_Flag_Autonomy) == true) {
            soModuleAccesser* nearAcc = m_moduleAccesser;
            float limit = static_cast<soParamAccesser*>(nearAcc->getWorkManageModule().getParamAccesser())->getParamFloat(nearAcc, 0xFA3, 0);
            if (diff.length() <= limit) {
                m_moduleAccesser->getWorkManageModule().offFlag(Work_Flag_Autonomy);
                updateHitStatus();
                m_moduleAccesser->getEffectModule().removeCommon(0);
            }
        }
    }
    if (m_moduleAccesser->getWorkManageModule().isFlag(Work_Flag_Autonomy) == true) {
        if (m_moduleAccesser->getStatusModule().getStatusKind() != 0x1E) {
            if (m_moduleAccesser->getStatusModule().getStatusKind() != 0x1F) {
                m_moduleAccesser->getWorkManageModule().decInt(Work_Int_AutonomyFrame);
                if (m_moduleAccesser->getWorkManageModule().getInt(Work_Int_AutonomyFrame) <= 0) {
                    m_moduleAccesser->getStatusModule().changeStatusRequest(0x1E, m_moduleAccesser);
                }
            }
        }
    }
    soModuleAccesser* acc = m_moduleAccesser;
    int total = soValueAccesser::getConstantInt(acc, 24000, 0);
    int sub = soValueAccesser::getConstantInt(acc, 0x5DC1, 0);
    float threshold = (float)(total - sub);
    if (isAutonomy() == true) {
        bool dying = wnPikminIsDyingStatus(status);
        if (!dying) {
            if (threshold == (float)m_moduleAccesser->getWorkManageModule().getInt(Work_Int_AutonomyFrame)) {
                m_moduleAccesser->getEffectModule().reqCommon(0, 0.0f);
            }
        }
    }
}

void wnPikminPikmin::updatePosture(bool flag) {
    StageObject::updatePosture(flag);
}

// The observer bases keep an empty default in this object. The article overrides the ones it handles.
