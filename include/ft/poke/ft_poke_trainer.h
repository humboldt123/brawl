#pragma once

// The trainer's long animation-command override puts an extra Fighter virtual before getOwner.
#ifndef FT_FIGHTER_ANIMCMD_LONG
#define FT_FIGHTER_ANIMCMD_LONG
#endif
#include <ft/ft_fighter_builder.h>
#include <types.h>
#include <ft/ft_extend_param_accesser.h>

// HYPOTHESIS: inside-event article cap is 2 (the map's ninth number). Status unk starts with 13
// and is unused by the builder layout. Motion partial-anim count is 0.
typedef soInsideEventManageModuleBuildConfig<
    32, 40, 4, 4, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 1, 1, 0, 2, 1, ftInsideEventManageModuleTypes
> ftPokeTrainerInsideEventManageModuleBuildConfig;
typedef soHeapModuleBuildConfig<soHeapModuleImpl> ftPokeTrainerHeapModuleBuildConfig;
typedef soParamCustomizeModuleBuildConfig<ftParamCustomizeModuleImpl> ftPokeTrainerParamCustomizeModuleBuildConfig;
typedef soResourceModuleBuildConfigDynamic<0, ftResourceIdAccesserImpl, soResourceModuleImpl> ftPokeTrainerResourceModuleBuildConfig;
typedef soModelModuleBuildConfig<3, 0, soModelModuleImpl> ftPokeTrainerModelModuleBuildConfig;
typedef ftAnimCmdModuleSubBuildConfig<299, 515> ftPokeTrainerAnimCmdModuleSubBuildConfig;
// One group of two transition terms (the shared fighter list of eight is a different module).
typedef soTypeList<soIntToType<2>, soTypeListNullType> ftPokeTrainerMotionTransitionTypeList;
// Two status groups: eight terms, then one. The shared twenty-group list belongs to the other fighters.
typedef soTypeList<soIntToType<8>, soTypeList<soIntToType<1>, soTypeListNullType> > ftPokeTrainerStatusTransitionTypeList;
typedef soMotionModuleBuildConfig<515, soMotionModuleImpl, 0, 1, soTransitionModuleBuildConfig<ftPokeTrainerMotionTransitionTypeList>, soMotionAnimObjCacheModuleBuildConfig<5, soMotionAnimObjCacheModuleImpl> > ftPokeTrainerMotionModuleBuildConfig;
typedef soStatusModuleBuildConfig<299, soGeneralWorkBuildConfig<18, 14, 2>, 274, 13, soTransitionModuleBuildConfig<ftPokeTrainerStatusTransitionTypeList> > ftPokeTrainerStatusModuleBuildConfig;
typedef soGeneralWorkBuildConfig<76, 35, 3> ftPokeTrainerGeneralWorkBuildConfig;

#ifdef WN_WEAPON_BUILDER
#include <wn/wn_module_accesser_builder.h>
#pragma dont_inline off
#include <so/controller/so_controller_module_link_ref.h>
#endif

class ftPokeTrainer;
struct AiClBlock;
#ifdef FT_POKETRAINER_ARTICLE_POOLS
#include <ft/poke/ft_poke_trainer_article_pools.h>
#endif

class ftPokeTrainerBuildConfig : public ftCommonBuildConfig {
public:
    typedef ftPokeTrainerInsideEventManageModuleBuildConfig InsideEventManageModuleBuildConfig;
    typedef ftPokeTrainerHeapModuleBuildConfig HeapModuleBuildConfig;
    typedef ftPokeTrainerParamCustomizeModuleBuildConfig ParamCustomizeModuleBuildConfig;
    typedef ftPokeTrainerResourceModuleBuildConfig ResourceModuleBuildConfig;
    typedef ftPokeTrainerModelModuleBuildConfig ModelModuleBuildConfig;
    typedef ftPokeTrainerAnimCmdModuleSubBuildConfig AnimCmdModuleSubBuildConfig;
    typedef ftPokeTrainerMotionModuleBuildConfig MotionModuleBuildConfig;
    typedef ftPokeTrainerStatusModuleBuildConfig StatusModuleBuildConfig;
    typedef ftPokeTrainerGeneralWorkBuildConfig GeneralWorkBuildConfig;
    typedef soColorBlendModuleBuildConfig<-1, 1, soColorBlendModuleImpl> ColorBlendModuleBuildConfig;
    // The trainer does not attack: those modules are the shared null instances.
    typedef soCollisionAttackModuleBuildConfigNull CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soCollisionShieldModuleBuildConfigNull CollisionShieldModuleBuildConfig;
    typedef soCollisionReflectorModuleBuildConfigNull CollisionReflectorModuleBuildConfig;
    typedef soCollisionCatchModuleBuildConfigNull CollisionCatchModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soCatchModuleBuildConfigNull CatchModuleBuildConfig;
    typedef soCaptureModuleBuildConfigNull CaptureModuleBuildConfig;
    typedef soTurnModuleBuildConfigNull TurnModuleBuildConfig;
    typedef soShakeModuleBuildConfigNull ShakeModuleBuildConfig;
    typedef wnControllerModuleBuildConfig<soControllerModuleLinkRef, 0, 0> ControllerModuleBuildConfig;
    typedef soComboModuleBuildConfigNull ComboModuleBuildConfig;
    typedef soPhysicsModuleBuildConfigNull PhysicsModuleBuildConfig;
    typedef soItemManageModuleBuildConfigNull ItemManageModuleBuildConfig;
    typedef soAbnormalModuleBuildConfigNull AbnormalModuleBuildConfig;
    typedef soGlowModuleBuildConfigNull GlowModuleBuildConfig;
    // The trainer's slow module is the simple one (the shared fighter typedef is the full impl).
    typedef soSlowModuleBuildConfig<soSlowModuleSimple> SlowModuleBuildConfig;
    typedef ftPokeTrainerArticleManageModuleBuilder GenerateArticleManageModuleBuilder;
};

class ftPokeTrainer;
#ifdef FT_POKETRAINER_ARTICLE_POOLS
#include <ft/poke/ft_poke_trainer_article_pools.h>
#else
class wnPokeTrainerMBall;

// The Final Smash article of the trainer (wn_poke_trainer_final.cpp). HYPOTHESIS: only the position query is known here.
class wnPokeTrainerFinal : public StageObject {
public:
    Vec3f getFinalPokemonPos(int index);
};
#endif

// Sends the entry events (a Pokemon dies, a Pokemon starts, ...) to the observers of the entry. The trainer owns one for the
// Pokemon it tells about its own update.
class ftEntryEventPresenter : public soEventPresenter<ftEntryEventObserver> {
public:
    // BYTES: the entry events are the third unit (2) of the entry's event manager.
    ftEntryEventPresenter(s16 manageId) : soEventPresenter<ftEntryEventObserver>(manageId, 2, soEventPresenterLocalStoreTag()) { }
    virtual ~ftEntryEventPresenter() { }
    bool notifyEventPokemonRequestChange(Vec3f* pos, float* lr) {
#ifdef FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList(true);
#else
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
#endif
        for (int i = 0; i < (s32)list->size(); i++) {
            if (list->atIndex(i)->notifyEventPokemonRequestChange(pos, lr) == 1) {
                return true;
            }
        }
        return false;
    }
    void notifyEventPokemonTrainerUpdate() {
#ifdef FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList(true);
#else
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
#endif
        for (int i = 0; i < (s32)list->size(); i++) {
            list->atIndex(i)->notifyEventPokemonTrainerUpdate();
        }
    }
    void notifyEventSetRumble(int kind, int unk) {
#ifdef FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList(true);
#else
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
#endif
        for (int i = 0; i < (s32)list->size(); i++) {
            list->atIndex(i)->notifyEventSetRumble(kind, unk);
        }
    }
    void notifyEventStopRumble(int kind) {
#ifdef FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList(true);
#else
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
#endif
        for (int i = 0; i < (s32)list->size(); i++) {
            list->atIndex(i)->notifyEventStopRumble(kind);
        }
    }
};

// The module that walks the trainer around the stage while a Pokemon is out (ft_poke_trainer_wandering_module.cpp).
// HYPOTHESIS: parameter types.
class ftPokeTrainerWanderingModule {
public:
    virtual ~ftPokeTrainerWanderingModule(); // first: the vtable pointer is at 0x0

    s32 m_state;   // 0x4, HYPOTHESIS: the wandering state preprocessFixPosition switches on (1 and 2 count dead-area frames)
    u8 m_slot;     // 0x8, HYPOTHESIS: the constructor's argument; replace spreads the trainers by it
    u8 m_posIndex; // 0x9, HYPOTHESIS: the stage's Pokemon Trainer position (Stage::getPokeTrainerPos)
    u8 m_flags;    // 0xA, HYPOTHESIS: bit 0 lets the trainer fall out (Situation_Outfield); bits 1 / 2 exempt the side / top-bottom dead areas
    AiClBlock* m_block;              // 0xC, HYPOTHESIS: the AI floor block under the trainer
    AiClBlock* m_targetBlock;        // 0x10, HYPOTHESIS: the AI floor block under the partner
    soArrayVector<s32, 4> m_visitedPoints;   // 0x14, HYPOTHESIS: the stage's trainer points used last, newest first
    soArrayVector<s32, 8> m_candidatePoints; // 0x30, HYPOTHESIS: the points searchRebirthPointCandiate found, nearest first
    u8 unk5C[0x4];

    ftPokeTrainerWanderingModule(u8 slot);
    void start(ftPokeTrainer* trainer, const Vec3f* pos, const Vec3f* targetPos, soModuleAccesser* acc);
    void replace(u8 index, ftPokeTrainer* trainer, soModuleAccesser* acc);
    void setupTargetInfo(ftPokeTrainer* trainer, Fighter* partner, soModuleAccesser* acc);
    void setupGroundDivision(soModuleAccesser* acc, float left, float right, float margin);
    void checkLineLR(AiClBlock* block, Vec3f* pos, Vec2f* left, Vec2f* right);
    void setupLocationAdventure(ftPokeTrainer* trainer, Fighter* partner, soModuleAccesser* acc);
    void setDirectionTarget(soModuleAccesser* acc);
    Vec3f getTargetUpperPos(soModuleAccesser* acc);
    s32 searchRebirthPointCandiate(soArray<s32>* candidates, Vec2f* pos, Vec2f* min, Vec2f* max, float radius);
    void preprocessFixPosition(ftPokeTrainer* trainer, soModuleAccesser* acc);
    bool checkWarpAdv(ftPokeTrainer* trainer, soModuleAccesser* acc);
    void processFixPosition(ftPokeTrainer* trainer, Fighter* partner, soModuleAccesser* acc);
};
static_assert(sizeof(ftPokeTrainerWanderingModule) == 0x60, "wandering module size");

// Pokemon Trainer (fighter kind 0x1C). It is the one fighter that is built into the main melee module: the three
// Pokemon it hands out are separate fighters (ft_poke_zenigame / fushigisou / lizardon) with their own RELs.
class ftPokeTrainer : public ftFighterBuilder<ftPokeTrainerBuildConfig> {
    soArrayContractibleTable<const soStatusData> m_statusTable; // 0x7F8C, HYPOTHESIS: a status table the constructor leaves empty
public:
    ftData* m_commonData; // 0x7F9C
    ftEntryEventPresenter m_entryEventPresenter; // 0x7FA0
    ftPokeTrainerWanderingModule m_wandering; // 0x7FAC
    Vec2f m_advFollowPos; // 0x800C: where the "follow" effect of the adventure mode was last placed

    ftPokeTrainer(s32 entryId, Heaps::HeapType instHeap, Heaps::HeapType nwModelInstHeap, Heaps::HeapType nwMotionInstHeap);

    ftKind getKindDirect() const { return *reinterpret_cast<const ftKind*>(&_272[0]); }

    virtual void trainerStart(float lr, Vec3f* pos, Vec3f* unk, int startKind, bool unk5);
    virtual void trainerRestart(float lr, float* pos, bool unk3, bool unk4);
    virtual void processUpdate();
    virtual void processFixPosition();
    virtual void updateNodeSRT();
    virtual void disappear(bool effect);
    virtual void processHit();
    virtual void processFixCamera();
    virtual void renderDebug();
    virtual bool isObserv(char kind);
    virtual void notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser);
    virtual void onActivate();
    virtual void onDeactivate();
    virtual void attachInstance();
    virtual void detachInstance();
    virtual void standbyAdvFollow();
    virtual void setCursor(bool);
    virtual void setNameCursor(bool);
    virtual void setLoupe(bool);
    virtual void setLoupeDamage(bool);
    virtual void setVisibility(int visibility);
    virtual void notifyEventBeat();
    virtual bool isInclude(float* rect, Vec3f* out);
    virtual void notifyEventDeadPartner(int index);
    virtual void notifyEventPartnerResourcePrepared();
    virtual void notifyEventWarp();
    virtual void notifyEventPokemonCollect();
    virtual void notifyEventPokemonChangeCancel();
    virtual void notifyEventPokemonAppeal();
    virtual void notifyEventPokemonRebirthEnd();
    virtual void notifyEventPokemonAttack();
    virtual void notifyEventPokemonInflict();
    virtual void notifyEventPokemonDamage();
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3);
    virtual void notifyEventPokemonStart(int unk1);
    virtual void notifyEventPokemonSpecial(int unk1, int unk2);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual void notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4);
    virtual void notifyEventPokeTrainerReplace(u8 index);

    Fighter* getPartner();
    static bool activeArticle(wnPokeTrainerMBall* weapon, soModuleAccesser* acc);
    static bool activeArticle(wnPokeTrainerFinal* weapon, soModuleAccesser* acc);
    static bool shootArticle(wnPokeTrainerMBall* weapon, soModuleAccesser* acc);
    void setChange(int changeKind);
    void sendPartnerPosEvents(soModuleAccesser* acc);
    void reqAdvFollowEffect(Vec2f* pos);
    bool isExistAdvFollowEffect() const;
};
static_assert(offsetof(ftPokeTrainer, m_commonData) == 0x7F9C, "m_commonData");
static_assert(offsetof(ftPokeTrainer, m_entryEventPresenter) == 0x7FA0, "presenter");
static_assert(offsetof(ftPokeTrainer, m_wandering) == 0x7FAC, "wandering");
static_assert(offsetof(ftPokeTrainer, m_advFollowPos) == 0x800C, "follow");

class ftPokeTrainerExtendParamAccesser : public ftExtendParamAccesserEx<3999, 9, 23999, 4> {
public:
    virtual void setup(const u8* extData);
};
