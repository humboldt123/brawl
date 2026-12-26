// TODO: clean up - raw offset accesses into fighter/module structs; add named fields to the fighter class (or a local struct) instead of *(T*)(p + 0x..)
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_NOINLINE_SEARCH_BUILDER
#define FT_DEDEDE_ARTICLE_POOLS
#define WN_ARTICLE_MANAGE_BUILDER_OUT_OF_LINE
#define FT_PARAM_ACCESSER_TYPED_DTOR
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define FT_KINETIC_IMPL_DTOR_INLINE
#define SO_CATCH_MODULE_CLING_SLOTS
#include <ft/builder/ft_dol_array_list.h>

// BYTES: this command-pointer vector uses the shared sora_melee destructor.
template <> soArrayVector<ftAnimCmdConvPtr, 314>::~soArrayVector();
#include <ft/ft_class_info_impl.h>
#include <ft/dedede/ft_dedede.h>
#include <ft/dedede/ft_dedede_extend_param_accesser.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>
#include <ft/dedede/ft_dedede_transactor.h>
#include <ft/ft_kinetic_energy_controller.h>
#include <st/stage.h>
#include <ft/ft_owner.h>
#include <mt/mt_prng.h>
#include <so/capture/so_link_event_capture.h>
#include <so/catch/so_catch_module.h>
#include <so/so_external_value_accesser.h>

#define FT_BC ftDededeBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// Status teardown destroys its owned change-request queue before observers.
#pragma dont_inline on
#ifndef FT_REL_LINK_EXTERN // with FT_REL_LINK_EXTERN the queue destructor is the sora_melee function (ft_dol_instances.h)
template soArrayVector<s32, 8>::~soArrayVector();
#endif
#pragma dont_inline off
soStatusModuleImpl::~soStatusModuleImpl() { }

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt).
extern "C" {
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialN;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialWaddledeeThrow;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialSuperJump;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialJetHammer;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessFinal;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialNSwallow;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialNEat;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialNDrinkItem;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialNSpit;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialSuperJumpJump;
}
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialWaddledeeThrowPickup;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialSuperJumpLanding;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialSuperJumpHitCeil;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialSuperJumpTurn;

ftDededeExtendParamAccesser g_ftDededeExtendParamAccesser;

ftClassInfoImpl<Fighter_Dedede, ftDedede> g_ftClassInfoDedede;

void ftDedede::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x113:
    case 0x129:
        if (kind == 0) {
            soLinkEventArgs eventArgs(0x838);
            moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        } else {
            soLinkEventArgs eventArgs(0x839);
            moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        }
        break;
    case 0x115:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
    case 0x134:
    case 0x135:
    case 0x136:
    case 0x137:
        if (kind == 0) {
            soLinkEventArgs eventArgs(0x838);
            moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        } else {
            soLinkEventArgs eventArgs(0x839);
            moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        }
        break;
    }
    Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser);
}

ftDedede::ftDedede(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftDededeBuildConfig>(entryId,
                                         Fighter_Dedede,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Dedede)) {
    // Register the status processes in action order; entries without a process stay empty.
    soStatusUniqProcess* processes[40] = {0};
    processes[0] = &g_ftDededeStatusUniqProcessSpecialN;
    processes[1] = &g_ftDededeStatusUniqProcessSpecialWaddledeeThrow;
    processes[2] = &g_ftDededeStatusUniqProcessSpecialSuperJump;
    processes[3] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[4] = &g_ftDededeStatusUniqProcessFinal;
    processes[5] = &g_ftDededeStatusUniqProcessSpecialN;
    processes[7] = &g_ftDededeStatusUniqProcessSpecialNSwallow;
    processes[8] = &g_ftDededeStatusUniqProcessSpecialNSwallow;
    processes[9] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[10] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[11] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[12] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[13] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[14] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[15] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[16] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[17] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[18] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[19] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[20] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[21] = &g_ftDededeStatusUniqProcessSpecialNDrinkItem;
    processes[22] = &g_ftDededeStatusUniqProcessSpecialNSpit;
    processes[23] = &g_ftDededeStatusUniqProcessSpecialWaddledeeThrowPickup;
    processes[24] = &g_ftDededeStatusUniqProcessSpecialSuperJumpJump;
    processes[25] = &g_ftDededeStatusUniqProcessSpecialSuperJumpLanding;
    processes[26] = &g_ftDededeStatusUniqProcessSpecialSuperJumpHitCeil;
    processes[28] = &g_ftDededeStatusUniqProcessSpecialSuperJumpTurn;
    processes[29] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[30] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[31] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[32] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[33] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[34] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[35] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[36] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[37] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[38] = &g_ftDededeStatusUniqProcessFinal;
    processes[39] = &g_ftDededeStatusUniqProcessFinal;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 40);
    // HYPOTHESIS: the common data record points at the fighter's area definitions (+0xb8).
    m_moduleAccesser->getAreaModule().addArea(*reinterpret_cast<soSet<soAreaData>**>(reinterpret_cast<u8*>(m_data) + 0xb8));
}

// The Jet Hammer starts with the model resource of the fighter and the facing.
bool ftDedede::activeArticle1(wnDededeJethammer* weapon, soModuleAccesser* acc) {
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    float lr = acc->getPostureModule().getLr();
    int modelResId = resources.getResourceIdAccesser()->getMdlResId();
    weapon->activate(founderTaskId, modelResId, lr);
    return true;
}

// HYPOTHESIS: the work flags 0x22000013/0x22000014 mark the two throw directions of the Star Spit; the star starts at the
// model node "TopN" moved by the parameter offsets (the second one follows the facing), and the used flag is cleared.
bool ftDedede::activeArticle(wnDededeStar* weapon, soModuleAccesser* acc) {
    float lr = acc->getPostureModule().getLr();
    bool flip;
    Vec3f pos;
    Vec3f offset;
    if (acc->getWorkManageModule().isFlag(0x22000013)) {
        offset.m_x = 0.0f;
        offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfbd, 0);
        offset.m_z = lr * soValueAccesser::getConstantFloat(acc, 0xfbc, 0);
        const char* nodeName = "TopN";
        soModelModule* model = &acc->getModelModule();
        pos = model->getNodeGlobalPosition(model->getNodeId(nodeName), &offset, false, false);
        flip = false;
        acc->getWorkManageModule().offFlag(0x22000013);
    }
    if (acc->getWorkManageModule().isFlag(0x22000014)) {
        offset.m_x = 0.0f;
        offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfbf, 0);
        offset.m_z = lr * soValueAccesser::getConstantFloat(acc, 0xfbe, 0);
        const char* nodeName = "TopN";
        soModelModule* model = &acc->getModelModule();
        pos = model->getNodeGlobalPosition(model->getNodeId(nodeName), &offset, false, false);
        flip = true;
        acc->getWorkManageModule().offFlag(0x22000014);
    }
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    int team = acc->getTeamModule().getTeam()->getNo();
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), team, &pos, flip, 1.0f, 20.0f);
    return false;
}

// HYPOTHESIS: the follower (a Waddle Dee) is generated at a random item position, or at the model's origin offset by the
// parameters when the work flag 0x22000012 is set; the flag 0x1200003d marks that the generation was requested and
// is cleared here. The follower faces left half of the time.
// TODO(wave10): 99.10%. The unit's constant pool holds 20.0 before 0.0 in the original (both activeArticle functions read
// 0.0 at +0xC), and the saved registers are numbered one higher (r24..r31).
bool ftDedede::activeArticle2(wnDededeFollower* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    if (acc->getWorkManageModule().isFlag(0x1200003d)) {
        int kind = acc->getWorkManageModule().getInt(0x20000006);
        Vec3f pos(0.0f, 0.0f, 0.0f);
        if (acc->getWorkManageModule().isFlag(0x22000012)) {
            Vec3f offset(0.0f, 0.0f, 0.0f);
            if (acc->getSituationModule().getKind() == 2) {
                offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfc8, 0);
                offset.m_z = soValueAccesser::getConstantFloat(acc, 0xfc7, 0) * acc->getPostureModule().getLr();
            } else {
                offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfc6, 0);
                offset.m_z = soValueAccesser::getConstantFloat(acc, 0xfc5, 0) * acc->getPostureModule().getLr();
            }
            pos = acc->getModelModule().getNodeGlobalPosition(0, &offset, true, false);
        } else {
            g_Stage->getRandItemPos(&pos);
        }
        float dir = 1.0f;
        if (randf() < 0.5f) {
            dir = -1.0f;
        }
        acc->getWorkManageModule().offFlag(0x1200003d);
        soResourceModule& resources = acc->getResourceModule();
        int founderTaskId = fighter.m_taskId;
        int team = fighter.getOwner()->getTeam();
        weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), team, &pos, dir, kind, true);
        return true;
    } else {
        int kind = acc->getWorkManageModule().getInt(0x20000000);
        soResourceModule& resources = acc->getResourceModule();
        int founderTaskId = fighter.m_taskId;
        // BYTES: the original passes the constructor's returned pointer of an unnamed zero vector.
        Vec3f* pos = &Vec3f(0.0f, 0.0f, 0.0f);
        int team = fighter.getOwner()->getTeam();
        weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), team, pos, 0.0f, kind, false);
    }
    return true;
}

// The follower is thrown from the model node "RHaveN" at the depth of the ground; the work flag 0x22000014 scales the
// throw speed and 0x22000016 throws it as the final follower.
bool ftDedede::shootArticle(wnDededeFollower* weapon, soModuleAccesser* acc) {
    const char* nodeName = "RHaveN";
    soModelModule* model = &acc->getModelModule();
    Vec3f pos;
    pos = model->getNodeGlobalPosition(model->getNodeId(nodeName), false);
    pos.m_z = acc->getGroundModule().getZ();
    bool isFinal = false;
    if (acc->getWorkManageModule().isFlag(0x22000016)) {
        isFinal = true;
    }
    float speed;
    if (acc->getWorkManageModule().isFlag(0x22000014)) {
        speed = soValueAccesser::getConstantFloat(acc, 0xFAA, 0) * soValueAccesser::getConstantFloat(acc, 0xFAB, 0);
    } else {
        speed = soValueAccesser::getConstantFloat(acc, 0xFAA, 0);
    }
    float value = acc->getWorkManageModule().getFloat(0x21000004);
    weapon->toShoot(&pos, acc->getPostureModule().getLr(), speed, value, isFinal);
    return true;
}


// MATCH-ONLY: the native register order needs the dead assignment pass off for this function.
#pragma push
#pragma opt_dead_assignments off
// Events from the fighter that Dedede inhales and from the followers.
// HYPOTHESIS: statuses 0x112/0x117 are the inhale, 0x119/0x11a the catch, 0x11b-0x126 the held states and 0x128 the spit.
void ftDedede::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    soStatusModule& status = moduleAccesser->getStatusModule();
    status.getStatusKind();
    // HYPOTHESIS: event 0x18 (the throw parameters of the inhaled fighter) has the same layout as the capture event.
    soLinkEventCapture* event = static_cast<soLinkEventCapture*>(eventInfo);
    switch (eventInfo->m_eventKind) {
    case 8:
        if (status.getStatusKind() == 0x112 || status.getStatusKind() == 0x117) {
            float scl = soExternalValueAccesser::getScl(stageObj);
            if (scl <= moduleAccesser->getPostureModule().getScale()) {
                status.changeStatusRequest(0x119, m_moduleAccesser);
                event->m_catchNode = m_moduleAccesser->getModelModule().getCorrectNodeId(300);
                event->_0x4 = true;
            }
            return;
        }
        break;
    case 0x14:
        status.changeStatusRequest(0x11a, m_moduleAccesser);
        break;
    case 9:
        if (status.getStatusKind() >= 0x11b && status.getStatusKind() <= 0x126) {
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->setSendCutEvent(false);
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->catchCut(false, true);
            if (moduleAccesser->getSituationModule().getKind() == 0) {
                status.changeStatusRequest(0, m_moduleAccesser);
            } else {
                status.changeStatusRequest(0xe, m_moduleAccesser);
            }
            return;
        }
        if (status.getStatusKind() != 0x119 && status.getStatusKind() != 0x11a && status.getStatusKind() == 0x128) {
            if (moduleAccesser->getWorkManageModule().isFlag(0x22000016)) {
                static_cast<soCatchModule*>(moduleAccesser->m_enumerationStart->m_catchModule)->setSendCutEvent(false);
                static_cast<soCatchModule*>(moduleAccesser->m_enumerationStart->m_catchModule)->catchCut(false, false);
            } else {
                static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->setSendCutEvent(false);
                static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->catchCut(false, true);
                if (moduleAccesser->getSituationModule().getKind() == 0) {
                    status.changeStatusRequest(0, m_moduleAccesser);
                } else {
                    status.changeStatusRequest(0xe, m_moduleAccesser);
                }
            }
            return;
        }
        break;
    case 0x18:
        moduleAccesser->getWorkManageModule().setFloat(event->m_offsetX, 0x21000006);
        moduleAccesser->getWorkManageModule().setFloat(event->m_offsetY, 0x21000007);
        moduleAccesser->getWorkManageModule().onFlag(0x22000017);
        break;
    case Link::Event_Disconnect_Parent:
        if (unk4 == 1 && dynamic_cast<Weapon&>(*stageObj).soGetSubKind() == 0x33) {
            if (dynamic_cast<wnDededeFollower&>(*stageObj).isFinal()) {
                m_moduleAccesser->getWorkManageModule().subInt(1, 0x10000042);
            } else {
                m_moduleAccesser->getWorkManageModule().subInt(1, 0x10000040);
            }
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}
#pragma pop

void ftDedede::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    ftDededeTransactor::getInstance()->notifyEventCollisionSearch(collisionLog, moduleAccesser);
    Fighter::notifyEventCollisionSearch(collisionLog, moduleAccesser);
}

bool ftDedede::notifyEventCollisionSearchCheck() {
    if (ftDededeTransactor::getInstance()->notifyEventCollisionSearchCheck(m_moduleAccesser) == true) {
        return true;
    }
    return Fighter::notifyEventCollisionSearchCheck();
}

void ftDedede::onStart(int startKind) {
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000042);
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000043);
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000044);
    Fighter::onStart(startKind);
}

// BYTES: the native function addresses the local static's guard, object and destructor registration separately
// instead of from one pooled BSS base. The setting is per function: unit-wide it breaks the pooled constructor and
// __sinit, and an in-class inline definition makes the static weak and moves it to the end of .bss.
#pragma pool_data off
ftDededeTransactor* ftDededeTransactor::getInstance() {
    static ftDededeTransactor instance;
    return &instance;
}
#pragma pool_data reset

// ---- the article holders --------------------------------------------------------------------------------------------
#include <ft/builder/ft_builder_article.h>

struct ftDededeArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftDededeArticleKind() {
        kind = 0;
        subKind = Fighter_Dedede;
    }
};

// The data block of the star missile comes from the common data accessor of sora_melee (only declared here).
extern "C" void* fn_27_148910(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);

FT_DEFINE_ARTICLE_HOLDER_MEMBER(, wnDededeStar, const wnDededeStarData, 0, ftDededeArticleKind, getWeaponData<wnDededeStarData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnDededeJethammer, const wnDededeJethammerData, 1, ftDededeArticleKind, getWeaponData<wnDededeJethammerData>)
FT_DEFINE_ARTICLE_HOLDER(inline, wnDededeStarmissile, wnDededeStarmissileData, 2, ftDededeArticleKind, fn_27_148910)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(, wnDededeWaddledooBeam, const wnDededeWaddledooBeamData, 3, ftDededeArticleKind, getWeaponData<wnDededeWaddledooBeamData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(, wnDededeFollower, const wnDededeFollowerData, 4, ftDededeArticleKind, getWeaponData<wnDededeFollowerData>)

// ---- the articles and their mediator --------------------------------------------------------------------------------

// The native ownership chain calls these destructors out of line.
#pragma dont_inline on
template <class W>
wnArticleHolder<W>::~wnArticleHolder() { }
template <class W, int N>
wnArticleSubPool<W, N>::~wnArticleSubPool() { }
template wnArticleHolder<wnDededeStar>::~wnArticleHolder();
template wnArticleHolder<wnDededeJethammer>::~wnArticleHolder();
template wnArticleHolder<wnDededeStarmissile>::~wnArticleHolder();
template wnArticleHolder<wnDededeWaddledooBeam>::~wnArticleHolder();
template wnArticleHolder<wnDededeFollower>::~wnArticleHolder();
template wnArticleHolder<wnDededeStar>::wnArticleHolder(soModuleAccesser*);
template wnArticleHolder<wnDededeWaddledooBeam>::wnArticleHolder(soModuleAccesser*);
template wnArticleHolder<wnDededeFollower>::wnArticleHolder(soModuleAccesser*);
template <class Mediator>
wnSelectedArticleMediator<Mediator>::~wnSelectedArticleMediator() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::~wnArticleManageModuleBuilder() { }
template <class Mediator, int N>
wnArticleManageModuleBuilder<Mediator, N>::wnArticleManageModuleBuilder(soModuleAccesser* acc) :
    m_articles(), m_observers(N, 0), m_mediator(acc), m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
template wnSelectedArticleMediator<ftDededeArticleMediator>::~wnSelectedArticleMediator();
template wnArticleManageModuleBuilder<ftDededeArticleMediator, 25>::~wnArticleManageModuleBuilder();
template wnArticleManageModuleBuilder<ftDededeArticleMediator, 25>::wnArticleManageModuleBuilder(soModuleAccesser*);
ftDededeArticleMediator::~ftDededeArticleMediator() { }
#pragma dont_inline off

s32 ftDededeArticleMediator::getMediateNum() { return 5; }
void ftDededeArticleMediator::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Star, 1 Jethammer, 2 Starmissile, 3 WaddledooBeam, 4 Follower (the rest are unused).

#define FT_DEDEDE_POOL_STAR_BASE static_cast<wnArticlePool<wnDededeStar, 2, ftDededeJethammerPool>&>(m_pools)
#define FT_DEDEDE_POOL_STAR FT_DEDEDE_POOL_STAR_BASE.getSub()
#define FT_DEDEDE_POOL_JETHAMMER_BASE static_cast<wnArticlePool<wnDededeJethammer, 1, ftDededeStarmissilePool>&>(m_pools)
#define FT_DEDEDE_POOL_JETHAMMER FT_DEDEDE_POOL_JETHAMMER_BASE.getSub()
#define FT_DEDEDE_POOL_STARMISSILE_BASE static_cast<wnArticlePool<wnDededeStarmissile, 1, ftDededeWaddledooBeamPool>&>(m_pools)
#define FT_DEDEDE_POOL_STARMISSILE FT_DEDEDE_POOL_STARMISSILE_BASE.getSub()
#define FT_DEDEDE_POOL_WADDLEDOOBEAM_BASE static_cast<wnArticlePool<wnDededeWaddledooBeam, 4, ftDededeFollowerPool>&>(m_pools)
#define FT_DEDEDE_POOL_WADDLEDOOBEAM FT_DEDEDE_POOL_WADDLEDOOBEAM_BASE.getSub()
#define FT_DEDEDE_POOL_FOLLOWER_BASE static_cast<wnArticlePool<wnDededeFollower, 19, soInstancePoolRoot>&>(m_pools)
#define FT_DEDEDE_POOL_FOLLOWER FT_DEDEDE_POOL_FOLLOWER_BASE.getSub()

#define FT_DEDEDE_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) \
    WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) \
    WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) \
    WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

void ftDededeArticleMediator::deactivate() {
    for (s32 i = 0; i < 2; ++i) {
        wnDededeStar* weapon = FT_DEDEDE_POOL_STAR.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnDededeJethammer* weapon = FT_DEDEDE_POOL_JETHAMMER.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 1; ++i) {
        wnDededeStarmissile* weapon = FT_DEDEDE_POOL_STARMISSILE.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 4; ++i) {
        wnDededeWaddledooBeam* weapon = FT_DEDEDE_POOL_WADDLEDOOBEAM.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
    for (s32 i = 0; i < 19; ++i) {
        wnDededeFollower* weapon = FT_DEDEDE_POOL_FOLLOWER.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
}

s32 ftDededeArticleMediator::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(4, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerateMaxNum(19, WN_ARTICLE_SLOT_TAGS);
    FT_DEDEDE_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// The counter is a plain aggregate here; the original counts with a functor whose methods MWCC inlines.
struct ftDededeActiveCounter {
    bool (*m_isActive)(soArticle*);
    s32 m_activeNum;
    s32 m_inactiveNum;
};

s32 ftDededeArticleMediator::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotActiveNum<wnArticlePool<wnDededeStar, 2, ftDededeJethammerPool>, ftDededeActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotActiveNum<wnArticlePool<wnDededeJethammer, 1, ftDededeStarmissilePool>, ftDededeActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotActiveNum<wnArticlePool<wnDededeStarmissile, 1, ftDededeWaddledooBeamPool>, ftDededeActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotActiveNum<wnArticlePool<wnDededeWaddledooBeam, 4, ftDededeFollowerPool>, ftDededeActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotActiveNum<wnArticlePool<wnDededeFollower, 19, soInstancePoolRoot>, ftDededeActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
    FT_DEDEDE_UNUSED_SLOTS(0)
    default: return 0;
    }
}

bool ftDededeArticleMediator::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotIsGeneratable<wnArticlePool<wnDededeStar, 2, ftDededeJethammerPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotIsGeneratable<wnArticlePool<wnDededeJethammer, 1, ftDededeStarmissilePool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotIsGeneratable<wnArticlePool<wnDededeStarmissile, 1, ftDededeWaddledooBeamPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotIsGeneratable<wnArticlePool<wnDededeWaddledooBeam, 4, ftDededeFollowerPool> >(this, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotIsGeneratable<wnArticlePool<wnDededeFollower, 19, soInstancePoolRoot> >(this, WN_ARTICLE_SLOT_TAGS);
    FT_DEDEDE_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class W> struct ftDededeArticleActivator;
template <> struct ftDededeArticleActivator<wnDededeStar> {
    static bool activate(wnDededeStar* weapon, soModuleAccesser* acc) { return ftDedede::activeArticle(weapon, acc); }
};
template <> struct ftDededeArticleActivator<wnDededeJethammer> {
    static bool activate(wnDededeJethammer* weapon, soModuleAccesser* acc) { return ftDedede::activeArticle1(weapon, acc); }
};
template <> struct ftDededeArticleActivator<wnDededeStarmissile> {
    static bool activate(wnDededeStarmissile* weapon, soModuleAccesser* acc) {
        u32 etcResId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
        return ftDededeTransactor::getInstance()->activeArticle(weapon, acc, etcResId);
    }
};
template <> struct ftDededeArticleActivator<wnDededeWaddledooBeam> {
    static bool activate(wnDededeWaddledooBeam* weapon, soModuleAccesser* acc) { return wnDededeFollower::activeArticle(weapon, acc); }
};
template <> struct ftDededeArticleActivator<wnDededeFollower> {
    static bool activate(wnDededeFollower* weapon, soModuleAccesser* acc) { return ftDedede::activeArticle2(weapon, acc); }
};

soArticle* ftDededeArticleMediator::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftDededeArticleActivator<wnDededeStar> >(static_cast<wnArticlePool<wnDededeStar, 2, ftDededeJethammerPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftDededeArticleActivator<wnDededeJethammer> >(static_cast<wnArticlePool<wnDededeJethammer, 1, ftDededeStarmissilePool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftDededeArticleActivator<wnDededeStarmissile> >(static_cast<wnArticlePool<wnDededeStarmissile, 1, ftDededeWaddledooBeamPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftDededeArticleActivator<wnDededeWaddledooBeam> >(static_cast<wnArticlePool<wnDededeWaddledooBeam, 4, ftDededeFollowerPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerate<ftDededeArticleActivator<wnDededeFollower> >(static_cast<wnArticlePool<wnDededeFollower, 19, soInstancePoolRoot>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_DEDEDE_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <int S, int L>
inline bool ftDededeShootSlot1(soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    (void)dynamic_cast<wnDededeJethammer&>(*article);
    return false;
}

template <int S, int L>
inline bool ftDededeShootSlot4(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    return ftDedede::shootArticle(&dynamic_cast<wnDededeFollower&>(*article), acc);
}

bool ftDededeArticleMediator::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return wnArticleSlotShoot<wnDededeStar>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return ftDededeShootSlot1(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotShoot<wnDededeStarmissile>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotShoot<wnDededeWaddledooBeam>(article, WN_ARTICLE_SLOT_TAGS);
    case 4: return ftDededeShootSlot4(acc, article, WN_ARTICLE_SLOT_TAGS);
    FT_DEDEDE_UNUSED_SLOTS(true)
    default: return false;
    }
}


// FIXME: Test code present only to emit the shared builder functions; delete once ftDedede is done
void testBuilder() {
    soInsideEventManageModuleBuilder<ftDededeInsideEventManageModuleBuildConfig, ftInsideEventManageModuleTypes> insideBuilder;
    soResourceIdAccesserImpl idAccImpl(0, 1, 2);
}

// Destructors whose bodies are empty; the compiler emits the deleting variants.
#pragma dont_inline on
soResourceIdAccesser::~soResourceIdAccesser() { }
#pragma dont_inline off
ftKineticEnergyController::~ftKineticEnergyController() { }
#pragma dont_inline on
ftVirtualNodeMatrixPool::~ftVirtualNodeMatrixPool() { }
#pragma dont_inline off

// ftDedede::notifyArticleEventRemove forwards to the StageObject version (tail call).
extern "C" void fn_117_99E0(StageObject* self, int unk1, int* unk2) { self->StageObject::notifyArticleEventRemove(unk1, unk2); }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
#pragma dont_inline on
int soValueAccesser::getValueVariation() { return g_soValueVariation; }
#pragma dont_inline off

// Trivial functions of this translation unit (empty virtuals, constant returns, field accessors) under their placeholder names.
extern "C" {

u8 fn_117_67D4(u8* p) { return *(u8*)(p + 0x4); }
void fn_117_8A60() {}
int soGetSubKind__6WeaponFv(u8* p) { return *(int*)(p + 0xb8); }
int fn_117_9F40() { return 0x0; }
void fn_117_A13C() {}
void adjustParentGroundCollision__11StageObjectFiPf() {}
u8 fn_117_A2B8(u8* p) { return *(u8*)(p + 0x44); }
void processGameProc__11StageObjectFv() {}
void fn_117_A300() {}
void fn_117_A304() {}
void fn_117_A394() {}
void fn_117_A3C0() {}
void fn_117_A3C4() {}
void fn_117_A3C8() {}
void fn_117_A3CC() {}
void fn_117_A3D0() {}
void fn_117_A3D4() {}
void fn_117_A3D8() {}
void fn_117_A3DC() {}
void fn_117_A3E0() {}
void fn_117_A3E4() {}
void fn_117_A3E8() {}
void fn_117_A3EC() {}
void fn_117_A3F0() {}
void fn_117_A3F4() {}
void fn_117_A3F8() {}
int fn_117_A3FC() { return 0x0; }
void fn_117_A404() {}
void fn_117_A408() {}
void fn_117_A40C() {}
void fn_117_A410() {}
void fn_117_A43C() {}
void fn_117_A440() {}
void fn_117_A444() {}
void fn_117_A448() {}
void fn_117_A44C() {}
int fn_117_A450(u8* p) { return *(int*)(p + 0x110); }
int fn_117_A468() { return 0x0; }
void fn_117_A470() {}
void fn_117_A474() {}
void fn_117_A478() {}
void fn_117_A47C() {}
int fn_117_A480() { return 0x0; }
int fn_117_A488() { return 0x0; }
void fn_117_A490() {}
void fn_117_A494() {}
void fn_117_A498() {}
void fn_117_A49C() {}
void fn_117_A4A0() {}
int fn_117_A654(u8* p) { return *(int*)(p + 0x20); }
int fn_117_A730(u8* p) { return *(int*)(p + 0x18); }
int fn_117_A7C8(u8* p) { return *(int*)(p + 0x10); }
int fn_117_A888() { return 0x0; }
int fn_117_C104() { return 0x5; }
void fn_117_D0F8() {}
void fn_117_D804() {}
int fn_117_D840() { return 0x8; }
void fn_117_D888() {}
int fn_117_D934() { return 0x0; }
void fn_117_D970() {}
int fn_117_DA1C() { return 0x0; }
void fn_117_DA58() {}
int fn_117_DB04() { return 0x0; }
void fn_117_DB40() {}
int fn_117_DBEC() { return 0x0; }
void fn_117_DC28() {}
int fn_117_DCD4() { return 0x0; }
void fn_117_DD10() {}
int fn_117_DDBC() { return 0x0; }
void fn_117_DDF8() {}
int fn_117_DEA4() { return 0x0; }
void fn_117_DEE0() {}
int fn_117_DF8C() { return 0x0; }

}

// Fighter event thunks: adjust `this` back to the Fighter base, then tail-call the Fighter method.
extern "C" {
void fn_117_E1B0(u8* self, soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) { ((Fighter*)(self - 0x54))->Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4); }
void fn_117_E1B8(u8* self, int statusKind, int prevStatusKind, soStatusData* statusData, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x64))->Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser); }
void fn_117_E1C0(u8* self, SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x70))->Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser); }
bool fn_117_E1C8(u8* self) { return ((Fighter*)(self - 0xB8))->Fighter::notifyEventCollisionSearchCheck(); }
void fn_117_E1D0(u8* self, soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0xB8))->Fighter::notifyEventCollisionSearch(collisionLog, moduleAccesser); }
bool fn_117_E208(u8* self, u32 flags) { return ((Fighter*)(self - 0x7C))->Fighter::notifyEventCollisionAttackCheck(flags); }
void fn_117_E210(u8* self, float power, soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x7C))->Fighter::notifyEventCollisionAttack(power, collisionLog, moduleAccesser); }
void fn_117_E218(u8* self, int index, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x88))->Fighter::notifyEventChangeCollisionHit(index, moduleAccesser); }
bool fn_117_E220(u8* self) { return ((Fighter*)(self - 0x94))->Fighter::notifyEventCollisionShieldCheck(); }
bool fn_117_E238(u8* self) { return ((Fighter*)(self - 0xA0))->Fighter::notifyEventCollisionReflectorCheck(); }
bool fn_117_E250(u8* self) { return ((Fighter*)(self - 0xAC))->Fighter::notifyEventCollisionAbsorberCheck(); }
bool fn_117_E270(u8* self, soModuleAccesser* moduleAccesser, int taskId, int unk2, int unk3) { return ((Fighter*)(self - 0xC4))->Fighter::notifyEventCaptureStatus(moduleAccesser, taskId, unk2, unk3); }
void fn_117_E278(u8* self, BaseItem* item, int unk2, bool unk3, u8 unk4) { ((Fighter*)(self - 0xD0))->Fighter::notifyVisibilityItem(item, unk2, unk3, unk4); }
void fn_117_E280(u8* self, BaseItem* item, u32 index, bool unk3) { ((Fighter*)(self - 0xD0))->Fighter::notifyEjectAttachItem(item, index, unk3); }
void fn_117_E288(u8* self, BaseItem* item, u32 index, bool unk3) { ((Fighter*)(self - 0xD0))->Fighter::notifyEjectItem(item, index, unk3); }
void fn_117_E290(u8* self, BaseItem* item) { ((Fighter*)(self - 0xD0))->Fighter::notifyShootBulletItem(item); }
void fn_117_E298(u8* self, BaseItem* item) { ((Fighter*)(self - 0xD0))->Fighter::notifyDropItem(item); }
void fn_117_E2A0(u8* self, BaseItem* item, u32 nodeIndex, int* unk3) { ((Fighter*)(self - 0xD0))->Fighter::notifyThrowItem(item, nodeIndex, unk3); }
void fn_117_E2A8(u8* self, BaseItem* item, u32 nodeIndex, int* unk3) { ((Fighter*)(self - 0xD0))->Fighter::notifyUseItem(item, nodeIndex, unk3); }
void fn_117_E2B0(u8* self, BaseItem* item, u32 nodeIndex, u32 attachNodeIndex, bool unk4, bool unk5) { ((Fighter*)(self - 0xD0))->Fighter::notifyAttachItem(item, nodeIndex, attachNodeIndex, unk4, unk5); }
void fn_117_E2B8(u8* self, itParam::SizeKind sizeKind, BaseItem* item, u32 nodeIndex, u32 index, bool unk5) { ((Fighter*)(self - 0xD0))->Fighter::notifyHaveItem(sizeKind, item, nodeIndex, index, unk5); }
bool fn_117_E2C0(u8* self, BaseItem* item, bool* unk2) { return ((Fighter*)(self - 0xD0))->Fighter::notifyHaveItemPreCheck(item, unk2); }
void fn_117_E2C8(u8* self, soDamage* damage, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0xE8))->Fighter::notifyEventAddDamage(damage, moduleAccesser); }
void fn_117_E2D0(u8* self, soDamage* damage, bool unk2, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0xE8))->Fighter::notifyEventOnDamage(damage, unk2, moduleAccesser); }
void fn_117_E2D8(u8* self, float unk1, int unk2) { ((Fighter*)(self - 0xF4))->Fighter::notifyEventPikminFinalAttack(unk1, unk2); }
void fn_117_E2E0(u8* self) { ((Fighter*)(self - 0xF4))->Fighter::notifyEventChangeAdvUnit(); }
void fn_117_E2E8(u8* self) { ((Fighter*)(self - 0xF4))->Fighter::notifyEventBeat(); }
void fn_117_E2F0(u8* self, float unk1) { ((Fighter*)(self - 0xF4))->Fighter::notifyEventSetDamage(unk1); }
void fn_117_E2F8(u8* self, float unk1, float unk2, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x100))->Fighter::notifyEventTurn(unk1, unk2, moduleAccesser); }
bool fn_117_E1E0(u8* self, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) { return ((Fighter*)(self - 0x48))->Fighter::notifyEventAnimCmd(acmd, moduleAccesser, unk3); }
void fn_117_E228(u8* self, soCollisionSearchModule* searchModule, soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x94))->Fighter::notifyEventCollisionShieldSearch(searchModule, collisionLog, groupIndex, moduleAccesser); }
void fn_117_E230(u8* self, soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0x94))->Fighter::notifyEventCollisionShield(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser); }
void fn_117_E240(u8* self, soCollisionSearchModule* searchModule, soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0xA0))->Fighter::notifyEventCollisionReflectorSearch(searchModule, collisionLog, groupIndex, moduleAccesser); }
void fn_117_E248(u8* self, soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0xA0))->Fighter::notifyEventCollisionReflector(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser); }
void fn_117_E258(u8* self, soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) { ((Fighter*)(self - 0xAC))->Fighter::notifyEventCollisionAbsorber(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser); }
} // extern "C"

// Leaf functions shared with other fighter modules (same module-map names and bodies).
extern "C" {
void* __dt__17soArticleMediatorFv(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* __dt__17soArticleOperatorFv(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
void* __dt__18soArticleGeneratorFv(void* p, s16 flags) { if (p != 0 && flags > 0) { ::operator delete(p); } return p; }
} // extern "C"

void ftDedede::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    switch (statusKind) {
    case 0x115: {
        soLinkEventArgs eventArgs(0x83a);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x12f: {
        soLinkEventArgs eventArgs(0x83b);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x130: {
        soLinkEventArgs eventArgs(0x83c);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x131: {
        soLinkEventArgs eventArgs(0x83d);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x132: {
        soLinkEventArgs eventArgs(0x83e);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x133: {
        soLinkEventArgs eventArgs(0x83f);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x134: {
        soLinkEventArgs eventArgs(0x840);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x135: {
        soLinkEventArgs eventArgs(0x841);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x136: {
        soLinkEventArgs eventArgs(0x842);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x137: {
        soLinkEventArgs eventArgs(0x843);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    }
    switch (prevStatusKind) {
    case 0x116:
    case 0x138:
    case 0x139:
        if (statusKind != 0x138 && statusKind != 0x139) {
            soLinkEventArgs eventArgs(0x83c);
            moduleAccesser->getLinkModule().sendEventNodes(-1, eventArgs, 0);
        }
        break;
    }
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
}
