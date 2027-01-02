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
#define FT_PIKMIN_ARTICLE_POOLS
#define FT_PIKMIN_FULL_ARTICLES
#define FT_PIKMIN_LINK_FORM
#define FT_PIKMIN_OWNER_INFO_DTOR_OUT_OF_LINE
#define SO_ARRAY_EXTERNAL_ABSTRACT_PUSH
#define WN_KINETIC_MEDIATOR_OUT_OF_CLASS
#define SO_ARRAY_LIST_DTOR_EXTERN
#define SO_ANIMCMD_FIRST_MEMBER_SELECT_HOLDER
#define MT_VEC2F_FROM_VEC3_CTOR_NOINLINE
#define MT_VEC2F_SUB_OUT_OF_LINE
#define MT_VEC2F_LENGTH_SQ_OUT_OF_LINE
#define SO_SELECT_INSTANCE_HOLDER_SELECT_ARG
#define FT_PIKMIN_ATTACK4_TROOPS_HOLDER
#define FT_BUILDER_TERRITORY_PARAM_FIRST
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_GENERIC_IN_FIGHTER_TU
#define WN_KINETIC_MEDIATOR_INLINE_DTOR // BYTES: the kinetic module builder destructor of the weapons inlines the null mediator teardown
// BYTES: the fire breath calls the weak copy of the three-float vector constructor.
#define MT_VEC3F_CTOR_NOINLINE
#define FT_PARAM_ACCESSER_TYPED_DTOR
#define FT_NO_REFLECTOR_INSTANTIATION
#define FT_DISGUISE_NULL_ENTRIES_INLINE // BYTES, link order: ft/builder/ft_builder_animcmd.h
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
#define FT_ARTICLE_KIND_INFO ftPikminArticleKindInfo
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_KINETIC_GENERIC_DTOR_INLINE
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <math.h>
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ft_event_unit_instance.h>
#include <so/so_array.h>
#include <so/templates/so_array_value_wnPikminPikminOwnerInfo.h>
#include <ft/pikmin/ft_pikmin.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/pikmin/ft_pikmin_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/ft_kinetic_energy.h>
#include <ft/builder/ft_builder_animcmd.h>
#include <ft/ft_reflector_group.h>
#include <ft/ft_owner.h>
#include <ft/ft_util.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/builder/ft_builder_article.h>
#include <so/article/so_generate_article_manage_module.h>
#include <wn/wn_article_pool.h>
#include <so/so_external_value_accesser.h>
#include <ft/ft_common_data_accesser.h>
#include <so/so_module_accesser.h>
#include <so/so_heap_module.h>
#include <so/so_value_accesser.h>
#include <so/catch/so_catch_module.h>
#include <mt/mt_matrix.h>
#include <ft/pikmin/ft_pikmin_utility.h>
#include <so/so_slow.h>
#include <ft/ft_manager.h>
#include <cm/cm_camera_controller.h>
#include <st/stage.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/ground/so_ground_util.h>
#include <so/sound/so_sound_module_impl.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftPikminBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_pit.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

ftPikminExtendParamAccesser g_ftPikminExtendParamAccesser;

ftClassInfoImpl<Fighter_Pikmin, ftPikmin> g_ftClassInfoPikmin;

// BYTES, link order: as an inline specialization the null array's getter (and pushRange) comes out ahead of the select
// holder's destructor.
template <>
inline soArrayNull<const acAnimCmdConv*>* soAnimCmdNullArrayHolder::getInstance() {
    static soArrayNull<const acAnimCmdConv*> instance;
    return &instance;
}

// ---- the article holders --------------------------------------------------------------------------------------------
// Every article of the fighter is built from the owner's kind record (kind 0, sub kind Pikmin), its heap module and the data
// block of the fighter kind.
struct ftPikminArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftPikminArticleKind() {
        kind = 0;
        subKind = Fighter_Pikmin;
    }
};

FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnPikminPikmin, const wnPikminPikminData, 0, ftPikminArticleKind, getWeaponData<wnPikminPikminData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnPikminDolfin, const wnPikminDolfinData, 1, ftPikminArticleKind, getWeaponData<wnPikminDolfinData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnPikminChain, const wnPikminChainData, 2, ftPikminArticleKind, getWeaponData<wnPikminChainData>)

// The Pikmin destructor expands these teardowns.
inline soControllerModuleLinkRef::~soControllerModuleLinkRef() { }
inline soDamageEventObserver::~soDamageEventObserver() { }
inline wnKineticEnergyGravity::~wnKineticEnergyGravity() { }
template <> soArrayVector<soInstanceUnitFullProperty<soTransitionTerm>, 16>::~soArrayVector(); // sora_melee's copy

// HYPOTHESIS: the name; the original's constructor calls such a getter, whose own copy sits in this unit.
inline ftCommonDataAccesser* ftPikminGetCommonDataAccesser() { return &g_ftCommonDataAccesser; }

ftPikmin::ftPikmin(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftPikminBuildConfig>(entryId,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap,
                                         -1),
    m_commonData(ftPikminGetCommonDataAccesser()->getData(Fighter_Pikmin)),
    m_troops(),
    m_owners(0),
    m_specialS(&m_troops),
    m_attackAir(&m_troops),
    m_attackS4Start(&m_troops),
    m_attackS4Hold(&m_troops),
    m_attackS4(&m_troops),
    m_attackHi4Start(&m_troops),
    m_attackHi4Hold(&m_troops),
    m_attackHi4(&m_troops),
    m_specialHi(&m_troops),
    m_catch(&m_troops),
    m_catchWait(&m_troops) {
    // The status processes of the fighter's own moves: the throws and smashes, the aerials, the grab; the side and up special are
    // the processes at the special move status range.
    getModuleAccesser()->getStatusModule().setUniqProc(0x3c, ftPikminStatusUniqProcessThrow::getInstance());
    getModuleAccesser()->getStatusModule().setUniqProc(0x2a, &m_attackS4Start);
    getModuleAccesser()->getStatusModule().setUniqProc(0x2b, &m_attackS4Hold);
    getModuleAccesser()->getStatusModule().setUniqProc(0x2c, &m_attackS4);
    getModuleAccesser()->getStatusModule().setUniqProc(0x30, &m_attackHi4Start);
    getModuleAccesser()->getStatusModule().setUniqProc(0x31, &m_attackHi4Hold);
    getModuleAccesser()->getStatusModule().setUniqProc(0x32, &m_attackHi4);
    getModuleAccesser()->getStatusModule().setUniqProc(0x2f, ftPikminStatusUniqProcessSmashAttack::getInstance());
    getModuleAccesser()->getStatusModule().setUniqProc(0x33, &m_attackAir);
    getModuleAccesser()->getStatusModule().setUniqProc(0x34, &m_catch);
    getModuleAccesser()->getStatusModule().setUniqProc(0x36, &m_catch);
    getModuleAccesser()->getStatusModule().setUniqProc(0x38, &m_catch);
    getModuleAccesser()->getStatusModule().setUniqProc(0x39, &m_catchWait);
    getModuleAccesser()->getStatusModule().setUniqProc(0x3a, &m_catchWait);
    // HYPOTHESIS: the locals. The compiler stops expanding inline functions in a function with this many statements, which is why
    // the original calls every member constructor and accessor of this constructor out of line.
    s32 slotS = 1;
    s32 slotHi = 2;
    s32 slotNum = 10;
    soStatusUniqProcess* special[10] = {0};
    special[slotS] = &m_specialS;
    special[slotHi] = &m_specialHi;
    getModuleAccesser()->getStatusModule().addRangeUniqProc(special, slotNum);
}

// ---- the fighter overrides ------------------------------------------------------------------------------------------
// A Pikmin article (slot 0) that leaves the pool leaves the line too.
// BYTES: the id goes through a local of an inline getter, so it is read before the address of the troops is made.
static inline int pikminArticleTaskId(soModuleAccesser* accesser) {
    StageObject* article = accesser->m_stageObject;
    return article->m_taskId;
}

// HYPOTHESIS: the camera controller keeps a one-bit flag (set while Olimar runs the Final Smash) in the byte at 0x44.
#define FT_PIKMIN_CAMERA_FLAG_BYTE (*(reinterpret_cast<s8*>(CameraController::getInstance()) + 0x44))

// The link events of the Pikmin articles and of the other objects Olimar is linked to.
// HYPOTHESIS: all event and status numbers; the sender kind 2 / sub kind 0x90 is the Pikmin article, 0x43 the Pikmin Final Smash
// object.
struct ftPikminLinkArgs : soLinkEventArgs {
    int unk8;
};

// BYTES: the original calls the constructor and destructor of the local Vec2f array out of line (they live in the REL).
// The REL's own copy takes an int (the special-hi unit emits it), unlike the DOL instances.
#undef FT_DOL_ARRAY_VECTOR_SIZE_T
#define FT_DOL_ARRAY_VECTOR_SIZE_T int
FT_DOL_ARRAY_VECTOR(Vec2f, 10);
#undef FT_DOL_ARRAY_VECTOR_SIZE_T
#define FT_DOL_ARRAY_VECTOR_SIZE_T s32

static inline Vec2f addVec2f(Vec2f& a, Vec2f& b) {
    Vec2f sum;
    a.add(&b, &sum);
    return sum;
}

// Work 0x10000040 / 0x10000041 are reset to -1 when Olimar becomes active.
// HYPOTHESIS: meaning of the works.
void ftPikmin::onActivate() {
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000041);
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000040);
}

// The line of Pikmin is dropped and, unless the owner wears the spycloak, the common effect 0x1a000e (HYPOTHESIS: the start
// glow) follows the model, tinted by the costume.
void ftPikmin::onStart(int startKind) {
    m_moduleAccesser->getGenerateArticleManageModule().deactivate(true);
    m_troops.reset();
    Fighter::onStart(startKind);
    if (g_ftManager->getOwner(m_moduleAccesser->getWorkManageModule().getInt(0x10000000))->getSpycloak() == false) {
        int variation = soValueAccesser::getValueInt(m_moduleAccesser, 0x10000036, 0);
        if (variation == 12) {
            variation = 0;
        }
        m_moduleAccesser->getEffectModule().reqFollow(static_cast<EfID>(0x1a000e), 0x1e, &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, true, 0x10, variation, -1);
    }
}

// On the start kinds 1 to 3 the three Pikmin of the first article slot are generated and entered at once.
void ftPikmin::postStart(int startKind, bool isRebirth) {
    switch (startKind) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
        for (int i = 0; i < 3; i++) {
            soArticle* article = m_moduleAccesser->getGenerateArticleManageModule().generate(0, false, false);
            if (article->isNull() == false) {
                m_moduleAccesser->getGenerateArticleManageModule().entry(article);
            }
        }
        break;
    case 4:
    case 5:
        break;
    }
}

void ftPikmin::processUpdate() {
    bool update = false;
    if (soSlow::getInstance()->isEstimate() == true) {
        if (m_moduleAccesser->getStopModule().isStop() == 0 && m_moduleAccesser->getSlowModule().isSkip() == 0) {
            update = true;
        }
    }
    if (update == true) {
        updatePikmin();
        // HYPOTHESIS: the flag 0x22000010 asks to sort the line again while the status 0x115 runs.
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x115 &&
            m_moduleAccesser->getWorkManageModule().isFlag(0x22000010) == true) {
            m_troops.sortPikmin();
            m_moduleAccesser->getWorkManageModule().offFlag(0x22000010);
        }
    }
    Fighter::processUpdate();
    if (update == true) {
        updateHoldPikmin();
    }
}

// Olimar's status decides what happens to the Pikmin: entering the hold statuses (0x2d, 0x3a, 0x80) hands them the matching
// Pikmin status, leaving a status that showed them (the second switch) lets them fall back into the line.
// HYPOTHESIS: all status numbers and the Pikmin status numbers 0xa, 0x12, 0x25, 0x2f, 0x30.
void ftPikmin::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    switch (statusKind) {
    case 0x2d: {
        m_troops.holdPikmin(2);
        if (m_troops.getHoldPikminNum() > 0) {
            const soArrayList<wnPikminPikmin*, 10>* hold = m_troops.getHoldPikminList();
            hold->at(0)->changeStatus(0x12);
            soPostureModule& posture = m_moduleAccesser->getPostureModule();
            wnPikminPikmin* const& first = hold->at(0);
            m_troops.syncLr(first, posture.getLr());
            if (hold->size() > 1) {
                hold->at(1)->changeStatus(0x12);
                soPostureModule& posture2 = m_moduleAccesser->getPostureModule();
                wnPikminPikmin* const& second = hold->at(1);
                m_troops.syncLr(second, -posture2.getLr());
            }
        }
        break;
    }
    case 0xbd:
        m_troops.reset();
        break;
    case 0x3a:
        if (m_troops.getHoldPikminNum() > 0) {
            m_troops.getHoldPikminTop()->changeStatus(0x25);
        }
        break;
    case 0x116: {
        m_moduleAccesser->getGenerateArticleManageModule().removeExist(1, 0);
        soArticle* article = m_moduleAccesser->getGenerateArticleManageModule().generate(1, 0, 0);
        if (m_moduleAccesser->getLinkModule().link(6, article->getTaskId()) == false) {
            return;
        }
        m_moduleAccesser->getGenerateArticleManageModule().entry(article);
        FT_PIKMIN_CAMERA_FLAG_BYTE |= 1;
        break;
    }
    case 0x118: {
        m_moduleAccesser->getEffectModule().setSyncScale(false);
        m_moduleAccesser->getEffectModule().req2D(static_cast<EfID>(0xf70001), &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, 0);
        m_moduleAccesser->getEffectModule().setSyncScale(true);
        Stage* stage = g_Stage;
        if (stage == NULL) {
            return;
        }
        Vec3f center(0.0f, 0.0f, 0.0f);
        stage->getKirifudaPos(&center, 2);
        m_moduleAccesser->getCameraModule().setWhole(true);
        Vec3f focus = center;
        m_moduleAccesser->getCameraModule().updateForce(0, &Vec3f(focus), &Vec3f(focus));
        m_moduleAccesser->getCameraModule().setEnableUpdatePos(false, -1);
        break;
    }
    case 0x80: {
        const soArrayList<wnPikminPikmin*, 10>* hold = m_troops.getHoldPikminList();
        if (hold->size() > 0) {
            for (int i = 0; i < hold->size(); i++) {
                hold->at(i)->changeStatus(0x2f);
            }
            m_troops.setVisibilityChain(1, -1, 0);
        }
        break;
    }
    case 0x7a:
        refreshOwnerInfoPos();
        break;
    }
    switch (prevStatusKind) {
    case 0x2d:
    case 0x2e:
        if (statusKind != 0x2e && statusKind != 0x2f) {
            if (m_troops.getHoldPikminNum() > 0) {
                const soArrayList<wnPikminPikmin*, 10>* hold = m_troops.getHoldPikminList();
                for (int i = 0; i < hold->size(); i++) {
                    hold->at(i)->changeStatus(0xa);
                }
                m_troops.reducePikminAll(&getOwners());
            }
        }
        break;
    case 0x39:
    case 0x3a:
        if (m_troops.getHoldPikminNum() > 0) {
            if (statusKind == 0x3b) {
                m_troops.reducePikminAll(&getOwners());
            } else if (statusKind != 0x3c && statusKind != 0x3a && statusKind != 0x39) {
                if (soExternalValueAccesser::getStatusKind(m_troops.getHoldPikminTop()) != 0x24) {
                    m_troops.getHoldPikminTop()->changeStatus(0xa);
                }
                m_troops.reducePikminAll(&getOwners());
            }
        }
        break;
    case 0x3c:
        m_troops.reducePikminAll(&getOwners());
        break;
    case 0x80:
        if (statusKind == 0x81) {
            const soArrayList<wnPikminPikmin*, 10>* hold = m_troops.getHoldPikminList();
            for (int i = 0; i < hold->size(); i++) {
                wnPikminPikmin* pikmin = hold->at(i);
                int pikminStatus = soExternalValueAccesser::getStatusKind(pikmin);
                if (pikminStatus == 0x2e || pikminStatus == 0x2f) {
                    pikmin->changeStatus(0x30);
                }
            }
        } else if (ftPikminUtility::isHideOrderOwnerCondition(statusKind) == false) {
            reduceHideWaitPikmin(8);
        }
        ftPikminUtility::unRefLogGroup(moduleAccesser);
        break;
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x95:
        if (ftPikminUtility::isHideOrderOwnerCondition(statusKind) == false) {
            reduceHideWaitPikmin(0);
        }
        break;
    case 0x75:
        if (statusKind != 0x76 && statusKind != 0x77 && statusKind != 0x78 && statusKind != 0x79) {
            if (ftPikminUtility::isHideOrderOwnerCondition(statusKind) == false) {
                reduceHideWaitPikmin(8);
            }
        }
        if (statusKind == 0xe) {
            refreshOwnerInfoPos();
        }
        break;
    case 0x79:
        if (ftPikminUtility::isHideOrderOwnerCondition(statusKind) == false) {
            reduceHideWaitPikmin(8);
        }
        break;
    case 0x94:
        if (statusKind != 0x95) {
            if (ftPikminUtility::isHideOrderOwnerCondition(statusKind) == false) {
                reduceHideWaitPikmin(8);
            }
        }
        break;
    case 0xc0:
    case 0xc2:
        if (ftPikminUtility::isHideOrderOwnerCondition(statusKind) == false) {
            reduceHideWaitPikmin(8);
        }
        break;
    case 0x82:
        if (ftPikminUtility::isHideOrderOwnerCondition(statusKind) == false) {
            reduceHideWaitPikmin(8);
        }
        break;
    case 0x81:
        if (statusKind != 0x82) {
            if (ftPikminUtility::isHideOrderOwnerCondition(statusKind) == false) {
                reduceHideWaitPikmin(8);
            }
        }
        break;
    case 0x116:
    case 0x117:
        if (statusKind >= 0x119 || statusKind < 0x117) {
            FT_PIKMIN_CAMERA_FLAG_BYTE &= ~1;
        }
        break;
    case 0x118:
        m_moduleAccesser->getEffectModule().killKind(0xf70001, true, true);
        FT_PIKMIN_CAMERA_FLAG_BYTE &= ~1;
        break;
    }
}

// ftPikmin's overrides that only forward to StageObject (they skip Fighter's versions).
void ftPikmin::renderDebug() { StageObject::renderDebug(); }

void ftPikmin::notifyArticleEventEject(int unk1, int unk2, int* unk3) {
    if (unk1 == 0) {
        m_troops.erasePikmin(pikminArticleTaskId(reinterpret_cast<soModuleAccesser*>(unk3)));
        m_troops.updateJostlePriority();
    }
    StageObject::notifyArticleEventEject(unk1, unk2, unk3);
}

void ftPikmin::notifyArticleEventRemove(int unk1, int* unk2) {
    if (unk1 == 0) {
        m_troops.erasePikmin(pikminArticleTaskId(reinterpret_cast<soModuleAccesser*>(unk2)));
        m_troops.updateJostlePriority();
    }
    StageObject::notifyArticleEventRemove(unk1, unk2);
}

void ftPikmin::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    int status = m_moduleAccesser->getStatusModule().getStatusKind();
    switch (eventInfo->m_eventKind) {
    case 0x455:
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x34 || m_moduleAccesser->getStatusModule().getStatusKind() == 0x36 ||
            m_moduleAccesser->getStatusModule().getStatusKind() == 0x38) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(0x39, m_moduleAccesser);
        }
        break;
    case 0x456:
        if (status == 0x34 || status == 0x38 || status == 0x36) {
            moduleAccesser->getWorkManageModule().onFlag(0x22000010);
            moduleAccesser->getWorkManageModule().onFlag(0x22000011);
        } else if (status == 0x39) {
            if (m_moduleAccesser->getSituationModule().getKind() == 0) {
                m_moduleAccesser->getStatusModule().changeStatusRequest(0, m_moduleAccesser);
            } else {
                m_moduleAccesser->getStatusModule().changeStatusRequest(0xe, m_moduleAccesser);
            }
        }
        break;
    case 0x457:
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x34 || m_moduleAccesser->getStatusModule().getStatusKind() == 0x36 ||
            m_moduleAccesser->getStatusModule().getStatusKind() == 0x38 || m_moduleAccesser->getStatusModule().getStatusKind() == 0x39 ||
            m_moduleAccesser->getStatusModule().getStatusKind() == 0x3a) {
            if (m_troops.getHoldPikminNum() > 0) {
                if (m_troops.getHoldPikminTop()->m_taskId != stageObj->m_taskId) {
                    break;
                }
            }
            moduleAccesser->getWorkManageModule().onFlag(0x22000011);
            m_moduleAccesser->getStatusModule().changeStatusRequest(0x3b, m_moduleAccesser);
        }
        break;
    case 0x458:
        m_moduleAccesser->getStatusModule().changeStatusRequest(0x118, m_moduleAccesser);
        break;
    case 0x459:
        m_moduleAccesser->getStatusModule().changeStatusRequest(0x119, m_moduleAccesser);
        break;
    case 0x45a:
        m_moduleAccesser->getStatusModule().changeStatusRequest(0x11a, m_moduleAccesser);
        break;
    case 0x45b:
        if (m_moduleAccesser->getGenerateArticleManageModule().getNum(0) >= 6 && m_troops.isMakeBloodAll() == true) {
            m_outsideEventPresenter.notifyEventPikminMakeBloomAll();
        }
        break;
    case 0x45c:
        if (stageObj->soGetKind() == 2 && stageObj->soGetSubKind() == 0x43) {
            m_troops.holdPikminForce(stageObj->m_taskId);
        }
        break;
    }
    if (stageObj->soGetKind() == 2 && stageObj->soGetSubKind() == 0x90) {
        switch (eventInfo->m_eventKind) {
        case 0x83b:
            if (stageObj->soGetKind() == 2 && stageObj->soGetSubKind() == 0x90) {
                int* value = static_cast<int*>(soValueAccesser::getConstantIndefinite(moduleAccesser, 0xA80E, 0));
                moduleAccesser->getWorkManageModule().setInt(*value, 0x20000001);
                moduleAccesser->getStatusModule().changeStatusRequest(0x81, moduleAccesser);
                if (moduleAccesser->getGenerateArticleManageModule().isExist(2) == true) {
                    if (moduleAccesser->getLinkModule().link(3, moduleAccesser->getGenerateArticleManageModule().getArticle(2)->getTaskId()) == true) {
                        moduleAccesser->getLinkModule().setModelConstraintPosOrt(3, moduleAccesser->getModelModule().getCorrectNodeId(0x12e), static_cast<ftPikminLinkArgs*>(eventInfo)->unk8, 5, false);
                    }
                }
            }
            break;
        case 0x83c:
            if (stageObj->soGetKind() == 2 && stageObj->soGetSubKind() == 0x90) {
                moduleAccesser->getGenerateArticleManageModule().removeExist(2, 0);
                if (moduleAccesser->getGroundModule().isStCliff(0) != 0) {
                    moduleAccesser->getStatusModule().changeStatusRequest(0x75, moduleAccesser);
                    Vec3f position = m_moduleAccesser->getPostureModule().getPos();
                    Vec2f pos(position);
                    const soArrayList<wnPikminPikmin*, 10>* hold = m_troops.getHoldPikminList();
                    for (int i = 0; i < hold->size(); i++) {
                        wnPikminPikmin* pikmin = hold->at(i);
                        m_troops.syncPos(pikmin, &pos);
                        m_troops.updateNodeSRT(pikmin);
                        pikmin->changeStatus(0x33);
                    }
                } else {
                    moduleAccesser->getStatusModule().changeStatusRequest(0x7b, moduleAccesser);
                    const soArrayList<wnPikminPikmin*, 10>* hold = m_troops.getHoldPikminList();
                    for (int i = 0; i < hold->size(); i++) {
                        hold->at(i)->changeStatus(8);
                    }
                    m_troops.reducePikminAll(&getOwners());
                }
                ftPikminUtility::unRefLogGroup(m_moduleAccesser);
            }
            break;
        case 0x83d: {
            const soArrayList<wnPikminPikmin*, 10>* hold = m_troops.getHoldPikminList();
            for (int i = 0; i < hold->size(); i++) {
                int pikminStatus = soExternalValueAccesser::getStatusKind(hold->at(i));
                if (pikminStatus == 0x2e || pikminStatus == 0x2f) {
                    hold->at(i)->changeStatus(0x30);
                }
            }
            break;
        }
        case 0x83e:
            moduleAccesser->getStatusModule().changeStatusRequest(0x83, moduleAccesser);
            return;
        case 0x83f:
            m_troops.setVisibilityChain(1, static_cast<ftPikminLinkArgs*>(eventInfo)->unk8, 1);
            break;
        }
    } else if (stageObj->soGetKind() == 2 && stageObj->soGetSubKind() == 0x43) {
        switch (eventInfo->m_eventKind) {
        case 0x45b:
            if (m_moduleAccesser->getGenerateArticleManageModule().getNum(0) >= 6 && m_troops.isMakeBloodAll() == true) {
                m_outsideEventPresenter.notifyEventPikminMakeBloomAll();
            }
            break;
        case 2:
            m_troops.erasePikmin(stageObj->m_taskId);
            m_troops.updateJostlePriority();
            break;
        }
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

// While the status 0x119 holds the flag 0x12000001, falling into the dead area clears it.
void ftPikmin::processFixCamera() {
    Fighter::processFixCamera();
    if (soSlow::getInstance()->isAdjust() != 0) {
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x119 &&
            m_moduleAccesser->getWorkManageModule().isFlag(0x12000001) == true) {
            Vec3f pos = getModuleAccesser()->getModelModule().getNodeGlobalPosition(
                getModuleAccesser()->getModelModule().getCorrectNodeId(0x12d), false);
            if (soGroundUtil::checkDeadArea(&pos, 0.0f, 0.0f) == -1) {
                m_moduleAccesser->getWorkManageModule().offFlag(0x12000001);
            }
        }
    }
}

void ftPikmin::updateNodeSRT() { StageObject::updateNodeSRT(); }

// The Pikmin of the hold list stand hidden at Olimar's position while he runs a status that shows none of them: the owner info
// takes the condition, every hold Pikmin in the waiting status 0x33 follows and is set to `status` (0 means: back to the
// ground if it can attach there, else status 0xa).
// HYPOTHESIS: names of the statuses and of the argument.
void ftPikmin::reduceHideWaitPikmin(int status) {
    refreshOwnerInfoPos();
    const soArrayList<wnPikminPikmin*, 10>* hold = m_troops.getHoldPikminList();
    int num = hold->size();
    if (num > 0) {
        Vec3f position = m_moduleAccesser->getPostureModule().getPos();
        Vec2f pos(position);
        int condition = ftPikminUtility::getPikminOwnerCondition(m_moduleAccesser, 0.0f);
        getOwners().at(0).m_condition = condition;
        float lr = m_moduleAccesser->getPostureModule().getLr();
        for (int i = 0; i < num; i++) {
            wnPikminPikmin* pikmin = hold->at(i);
            if (soExternalValueAccesser::getStatusKind(pikmin) == 0x33) {
                m_troops.syncPos(pikmin, &pos);
                m_troops.syncLr(pikmin, lr);
                m_troops.updateNodeSRT(pikmin);
                m_troops.setTargetPos(pikmin, &pos);
                m_troops.setOwnerCondition(pikmin, condition);
                m_troops.onInstanceFlag(pikmin, 0x12000004);
                if (status == 0) {
                    if (m_troops.attachGround(pikmin) == true) {
                        pikmin->changeStatus(status);
                    } else {
                        pikmin->changeStatus(0xa);
                    }
                } else {
                    pikmin->changeStatus(status);
                }
            }
        }
        m_troops.reducePikminAll(&getOwners());
    }
}

// Olimar's position is the target of every owner info.
void ftPikmin::refreshOwnerInfoPos() {
    int num = getOwners().size();
    Vec3f position = m_moduleAccesser->getPostureModule().getPos();
    Vec2f pos(position);
    for (int i = 0; i < num; i++) {
        Vec2f* owner = reinterpret_cast<Vec2f*>(&getOwners().at(i));
        *owner = pos;
    }
}

// The capture statuses 0x39, 0x3a and 0x3c do not take part in the common handling.
// HYPOTHESIS: the status numbers.
bool ftPikmin::notifyEventCaptureStatus(soModuleAccesser* moduleAccesser, int taskId, int unk2, int unk3) {
    bool result;
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x39:
    case 0x3a:
    case 0x3c:
        result = false;
        break;
    default:
        result = Fighter::notifyEventCaptureStatus(moduleAccesser, taskId, unk2, unk3);
        break;
    }
    return result;
}

// Every frame Olimar leaves a new owner info behind him: his position, the way he faces, the condition for the speed he moves
// with and an option byte. The older infos drift with the movement of the frame (the Pikmin of the line walk to them), the
// oldest one drops out when the array is full.
// HYPOTHESIS: names of the kinetic energy and attribute numbers.
void ftPikmin::updatePikmin() {
    if (getOwnersVector().isFull() == true) {
        getOwnersVector().pop();
    }
    Vec2f speed = m_moduleAccesser->getKineticModule().getEnergy(6)->getSpeed();
    Vec2f shift = m_moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(7));
    if (speed.lengthSq() != 0.0f) {
        shift.add(&(speed - m_moduleAccesser->getGroundModule().getDownMovementSpeed(0)), &shift);
    }
    int condition = ftPikminUtility::getPikminOwnerCondition(m_moduleAccesser, shift.length());
    u8 option = 0;
    ftPikminUtility::getPikminOwnerOptionInfo(&option, m_moduleAccesser);
    float lr = m_moduleAccesser->getPostureModule().getLr();
    getOwnersVector().unshift(wnPikminPikminOwnerInfo(Vec2f(m_moduleAccesser->getPostureModule().getPos()), lr, condition, option));
    if (speed.lengthSq() != 0.0f) {
        int num = getOwnersVector().size();
        for (int i = 1; i < num; i++) {
            Vec2f* pos = static_cast<Vec2f*>(&getOwnersVector().at(i).m_pos);
            pos->add(&speed, pos);
        }
    }
    m_troops.update(&getOwners(), m_moduleAccesser);
}

// BYTES: the REL carries the out-of-line helper (the declaration is never_inline, see MT_VEC2F_LENGTH_SQ_OUT_OF_LINE).
float Vec2f::lengthSq() {
    float xSq = m_x * m_x;
    float ySq = m_y * m_y;
    return xSq + ySq;
}

void Vec2f::add(Vec2f* other, Vec2f* out) {
    out->m_x = m_x + other->m_x;
    out->m_y = m_y + other->m_y;
}

Vec2f operator-(const Vec2f& lhs, const Vec2f& rhs) {
    Vec2f res;
    res.m_x = lhs.m_x - rhs.m_x;
    res.m_y = lhs.m_y - rhs.m_y;
    return res;
}

wnPikminPikminOwnerInfo::~wnPikminPikminOwnerInfo() { }

// Stand-ins for the status-process classes (at the offsets given) that update their own hold Pikmin.

// Olimar's statuses that carry Pikmin in hand hand the update to their status-process class (members at 0x200D8..0x20128);
// the plain hold statuses 0x2d..0x2f place the hold Pikmin themselves: the two spots they take are the hand node moved by the
// constant offset (turned by the facing and the scale) and the same node moved the other way.
// HYPOTHESIS: status numbers, the meaning of the two spots and of the constants 0xfa8/0xfa9.
void ftPikmin::updateHoldPikmin() {
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x33:
        m_attackAir.updateHoldPikmin(m_moduleAccesser);
        break;
    case 0x113:
        m_specialS.updateHoldPikmin(m_moduleAccesser);
        break;
    case 0x2a:
    case 0x2b:
    case 0x2c:
        m_attackS4.updateHoldPikmin(m_moduleAccesser);
        break;
    case 0x30:
    case 0x31:
    case 0x32:
        m_attackHi4.updateHoldPikmin(m_moduleAccesser);
        break;
    case 0x2d:
    case 0x2e:
    case 0x2f:
        if (m_troops.getHoldPikminNum() > 0) {
            soArrayVector<Vec2f, 10> spots(0);
            Vec2f handPos(m_moduleAccesser->getModelModule().getNodeGlobalPosition(0, false));
            Vec2f handPosAgain(m_moduleAccesser->getModelModule().getNodeGlobalPosition(0, false));
            soModuleAccesser* acc = m_moduleAccesser;
            Vec2f offset(soValueAccesser::getConstantFloat(acc, 0xfa8, 0), soValueAccesser::getConstantFloat(acc, 0xfa9, 0));
            float scale = m_moduleAccesser->getPostureModule().getScale();
            offset.m_x *= scale;
            offset.m_y *= scale;
            if (m_moduleAccesser->getPostureModule().getLr() < 0.0f) {
                offset.m_x = -offset.m_x;
            }
            spots.push(addVec2f(handPos, offset));
            spots.push(handPos - offset);
            m_troops.updateHoldPikmin(reinterpret_cast<const soArrayFixed<wnPikminPikminOwnerInfo>*>(&spots));
        }
        break;
    case 0x114:
        m_specialHi.updateHoldPikmin(m_moduleAccesser);
        break;
    case 0x34:
    case 0x36:
    case 0x38:
        m_catch.updateHoldPikmin(m_moduleAccesser);
        break;
    }
}

void ftPikmin::notifyEventOnDamage(soDamage* damage, bool unk2, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventOnDamage(damage, unk2, moduleAccesser);
    if (damage->m_reaction >= soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfad, 0)) {
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000018);
    }
}

// A new Pikmin joins the line behind Olimar.
void ftPikmin::addPikmin(wnPikminPikmin* pikmin) {
    m_troops.addPikmin(pikmin);
    m_troops.updateJostlePriority();
}

// The Pikmin of the line stand at the owner infos again.
void ftPikmin::reducePikminAll() {
    m_troops.reducePikminAll(&getOwners());
}

// The animation command ')' shows the visibility record 1 (HYPOTHESIS: the Pikmin on the back).
bool ftPikmin::notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* acc, s32 index) {
    bool result;
    s8 group = cmd->getGroup();
    if (!isObserv(group)) {
        result = false;
    } else {
        switch (cmd->getType()) {
        case ')':
            acc->getVisibilityModule().set(1, 1);
            result = true;
            break;
        default:
            result = Fighter::notifyEventAnimCmd(cmd, acc, index);
            break;
        }
    }
    return result;
}

// The troops follow the team of the fighter.
void ftPikmin::setTeam(int team, int teamOwner) {
    Fighter::setTeam(team, teamOwner);
    m_troops.setTeamAll(team, teamOwner, 0);
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Pikmin, 1 Dolfin (End of Day), 2 Chain (the rest are unused).
#define FT_PIKMIN_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(3, value) WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) \
    WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) \
    WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) \
    WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) \
    WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftPikminArticleActivator;
template <> struct ftPikminArticleActivator<wnPikminPikmin> {
    static bool activate(wnPikminPikmin* weapon, soModuleAccesser* acc) { return ftPikminUtility::activeArticle(weapon, acc); }
};
template <> struct ftPikminArticleActivator<wnPikminDolfin> {
    static bool activate(wnPikminDolfin* weapon, soModuleAccesser* acc) { return ftPikminUtility::activeArticle1(weapon, acc); }
};
template <> struct ftPikminArticleActivator<wnPikminChain> {
    static bool activate(wnPikminChain* weapon, soModuleAccesser* acc) { return ftPikminUtility::activeArticle2(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftPikminArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftPikminArticleActivator<wnPikminPikmin> >(static_cast<ftPikminPikminLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftPikminArticleActivator<wnPikminDolfin> >(static_cast<ftPikminDolfinLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftPikminArticleActivator<wnPikminChain> >(static_cast<ftPikminChainLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_PIKMIN_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPikminArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftPikminPikminLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftPikminDolfinLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftPikminChainLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_PIKMIN_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPikminArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftPikminPikminLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftPikminDolfinLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftPikminChainLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_PIKMIN_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPikminArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(6, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_PIKMIN_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPikminArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnPikminPikmin>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnPikminDolfin>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnPikminChain>(article, WN_ARTICLE_SLOT_TAGS);
    FT_PIKMIN_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPikminArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPikminArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 3; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPikminArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
