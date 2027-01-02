// StageObject: the base class of everything that lives on the stage and owns a set of modules (fighters, weapons,
// items, stage grounds, ...). It is a gfTask (so it is scheduled by the task manager), keeps the module accesser that
// reaches all of its modules, and forwards the per-frame process* callbacks and the activate / deactivate to them.
//
// Unit boundary (sora_melee): .text 0x3860-0x77DC, between clManager and soModelModuleImpl.

// MATCH-ONLY: keeps the original local order of the checks in soEventObserver::addObserverSub (see so_event_presenter.h).
#define SO_EVENT_OBSERVER_CHECK_ORDER
#define SO_STAGE_OBJECT_UNIT // this unit holds the first weak copies of StageObject's and the link observer's inline members
#define SO_ANIM_CMD_EVENT_OBSERVER_LONG_PURE // the animation command observer is abstract, its callback takes a long
#define FT_FIGHTER_ANIMCMD_LONG
#define IP_NULL_INPUT_CONT_NO // IpNull inherits Input's inline getContNo here, so the vtable of Input is made here too
#define SO_INPUT_NULL_CTOR // IpNull is built here (StageObject::getInput), its constructor needs Input(bool)
#define IT_GENERAL_FLAG_DTOR // the short flag's destructor is defined in this unit
// BYTES: the observer templates' members are defined below their class: they come out at the end of the unit.
#define SO_EVENT_OBSERVER_CTOR_DTOR_OUT_OF_CLASS
#define SO_EVENT_OBSERVER_ADD_OUT_OF_CLASS
#define SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS
#define SO_EVENT_SYSTEM_SIMPLE_MANAGER
// The event system's manager lookup (soInstanceManagerSimple<soEventManager*>::isContain) comes from this unit.
#define SO_INSTANCE_MANAGER_SIMPLE_IS_CONTAIN
#define SO_INSTANCE_MANAGER_SIMPLE_MEMBERS
#define SO_INSTANCE_MANAGER_SIMPLE_SEARCH_RECORD
#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_PTR_DTOR // MATCH-ONLY: the default pointer records leave the element untouched
#define MT_VEC3F_ADD_FRESH_REGS // BYTES: updatePosture's vector adds keep separate loaded halves and sums,
#define MT_VEC3F_ADD_FRESH_REGS_RESULT_FIRST // with the sums declared first and the halves in reverse,
#define MT_VEC3F_SCALE_FRESH_REGS 2 // and its scales allocate the products before the loads.
#define MT_VEC3F_MUL_INLINE // paired-single Vec3f scale, as in the original code
#include <types.h>
// BYTES: MWCC makes the pending template members and the vtables class by class, the last declared one first. These
// declarations and the order of the first four headers give the original order.
template <typename T> class soEventObserver;
template <class U, class C> class soArraySearcher;
template <class T> class soArrayFixed;
#include <gf/gf_task.h>
#include <so/so_activate.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <ip/ip_null.h>
#include <so/so_instance_manager.h>
#include <so/catch/so_catch_manager.h>
#include <so/stageobject.h>
#include <so/collision/so_collision.h>
#include <so/item/so_item_manage_module_impl.h>
#include <so/link/so_link_event_presenter.h>
#include <so/so_general_flag.h>
#include <so/so_slow.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/so_module_hyp.h>

// BYTES: included last: the event unit wrapper's RTTI (the dynamic_cast) of the animation command observer is the first
// item of the original's .data, the link observer's one of the last.
#include <so/anim/so_anim_cmd_event_observer_private.h>

// The unit ids 5 and 7 are the slots the two observers take in the event manager of the object.
StageObject::StageObject(const char* name, int category, int unk2, int unk3, bool unk4, soModuleAccesser* moduleAccesser) :
    gfTask(name, static_cast<gfTask::Category>(category), unk2, unk3, unk4),
    soActivatable(false),
    soAnimCmdEventObserver(static_cast<short>(-1), static_cast<s8>(-1)),
    soLinkEventObserver(static_cast<short>(-1), static_cast<s8>(-1)),
    m_moduleAccesser(moduleAccesser) { }

StageObject::~StageObject() { }

// TODO: clean up, give variables real names
namespace jj_3AD0 {
extern "C" {
void initialize__7soWorldFv();
void* __ct__18soCollisionManagerFv(void*);
void initialize__18soCollisionManagerFiiUci(void*, void*, void*, void*, void*);
void* __ct__15soJostleManagerFv(void*);
void create__14soCutInManagerFv();
void initialize__14soSoundManagerFiQ25Heaps8HeapType(void*, int, int);
void initialize__20soGeneralTermManagerFiQ25Heaps8HeapType(void*, int, int);
void* __ct__21soEffectScreenManagerFv(void*);
void initialize__21soEffectScreenManagerFv(void*);
void* __ct__14soCatchManagerFv(void*);
void* __ct__6soSlowFv(void*);

extern void* ms_instance__6soSlow;
extern void* g_soCollisionManager;
extern void* m_instance__15soJostleManager;
extern void* g_soSoundManager;
extern void* g_soGeneralTermManager;
extern void* g_soEffectScreenManager;

void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
}

extern "C" void fn_27_3AD0(void* arg0, void* arg1, void* arg2, void* arg3) {
    initialize__7soWorldFv();
    if (ms_instance__6soSlow == 0) {
        void* ptr = __nw__FUlQ25Heaps8HeapType(0x4c, 2);
        if (ptr != 0) {
            ptr = __ct__6soSlowFv(ptr);
        }
        ms_instance__6soSlow = ptr;
    }
    if (g_soCollisionManager == 0) {
        void* ptr = __nw__FUlQ25Heaps8HeapType(0x1508, 2);
        if (ptr != 0) {
            ptr = __ct__18soCollisionManagerFv(ptr);
        }
        g_soCollisionManager = ptr;
    }
    initialize__18soCollisionManagerFiiUci(g_soCollisionManager, arg0, arg1, arg2, arg3);
    if (m_instance__15soJostleManager == 0) {
        void* ptr = __nw__FUlQ25Heaps8HeapType(0xa4, 2);
        if (ptr != 0) {
            ptr = __ct__15soJostleManagerFv(ptr);
        }
        m_instance__15soJostleManager = ptr;
    }
    create__14soCutInManagerFv();
    initialize__14soSoundManagerFiQ25Heaps8HeapType(&g_soSoundManager, 0x80, 2);
    initialize__20soGeneralTermManagerFiQ25Heaps8HeapType(&g_soGeneralTermManager, 0xbb8, 2);
    if (g_soEffectScreenManager == 0) {
        void* ptr = __nw__FUlQ25Heaps8HeapType(0x140, 2);
        if (ptr != 0) {
            ptr = __ct__21soEffectScreenManagerFv(ptr);
        }
        g_soEffectScreenManager = ptr;
    }
    initialize__21soEffectScreenManagerFv(g_soEffectScreenManager);
    soCatchManager::getInstance();
}
}

// Puts the object on the stage: the task is linked into the task list, then every module is activated in a fixed order
// (animation commands, status, controller, camera, model, ..., the collision modules once the posture, situation and
// scale are known, then the remaining modules). lr is the facing (1.0 right, -1.0 left); damage is the percent the
// damage module starts with.
void StageObject::activate(const Vec3f* pos, float lr, float damage, bool updateTaskId) {
    m_isActive = true;
    soModuleAccesser* acc = m_moduleAccesser;
    m_alive = true;
    if (unk2C_b0 == 0) {
        link(true);
    }
    if (updateTaskId == 1) {
        updateId();
    }
    acc->activate();
    acc->getAnimCmdModule().activate(acc);
    acc->getStatusModule().activate(acc);
    acc->getControllerModule().activate();
    acc->getCameraModule().activate();
    acc->getModelModule().activate();
    getPhysicsModule(acc).unk24();
    getSlopeModule(acc).activate();
    acc->getShadowModule().activate();
    acc->getPostureModule().init(const_cast<Vec3f*>(pos), lr);
    acc->getKineticModule().activate();
    acc->getMotionModule().activate();
    acc->getGroundModule().activate(m_taskId, reinterpret_cast<Vec2f*>(const_cast<Vec3f*>(pos)));
    acc->getSituationModule().activate();
    acc->getEffectModule().activate();
    getComboModule(acc).unk0C();
    acc->getItemManageModule().activate();
    acc->getAreaModule().activate(m_taskId);
    getTerritoryModule(acc).unk18();
    getTargetSearchModule(acc).unk1C();
    updateNodeSRT();
    float scale = acc->getPostureModule().getScale();
    SituationKind kind = acc->getSituationModule().getKind();
    Vec2f center(pos->m_x, pos->m_y);
    acc->getCollisionAttackModule().activate(scale, lr, m_taskId, &center, kind, true);
    acc->getCollisionHitModule().activate(static_cast<int>(m_taskId), pos->m_x, scale, kind, lr);
    acc->getCollisionShieldModule().activate(m_taskId, pos->m_x, scale, lr);
    acc->getCollisionReflectorModule().activate(m_taskId, pos->m_x, scale, lr);
    acc->getCollisionAbsorberModule().activate(m_taskId, pos->m_x, scale, lr);
    getCollisionCatchModule(acc).unk0C(m_taskId, pos->m_x, scale, lr, true);
    acc->getCollisionSearchModule().activate(scale, m_taskId);
    acc->getDamageModule().activate(damage);
    getCaptureModule(acc).unk0C();
    getCatchModule(acc).activate();
    acc->getReflectModule().activate();
    acc->getStopModule().activate();
    getTurnModule(acc).unk0C();
    getShakeModule(acc).unk0C();
    acc->getLinkModule().activate();
    acc->getVisibilityModule().activate();
    acc->getColorBlendModule().activate();
    acc->getGenerateArticleManageModule().activate();
    acc->getWorkManageModule().activate();
    acc->getSoundModule().activate(const_cast<Vec3f*>(pos));
    acc->getTeamModule().activate();
    getJostleModule(acc).unk18();
    getAbnormalModule(acc).unk18();
    acc->getParamCustomizeModule().activate();
    getGlowModule(acc).unk10();
    acc->getSlowModule().activate();
}

// Takes the object off the stage: every module is deactivated (the argument tells the article module whether the
// object counts as removed), then the task leaves the task list and the object is marked inactive.
void StageObject::deactivate(bool treatAsRemoved) {
    soModuleAccesser* acc = m_moduleAccesser;
    acc->getAnimCmdModule().deactivate(acc);
    acc->getStatusModule().deactivate(acc);
    getCaptureModule(acc).unk10();
    getCatchModule(acc).deactivate();
    acc->getItemManageModule().deactivate();
    acc->getGenerateArticleManageModule().deactivate(treatAsRemoved);
    acc->getLinkModule().deactivate();
    getPhysicsModule(acc).unk20();
    acc->getMotionModule().deactivate();
    acc->getColorBlendModule().deactivate();
    acc->getModelModule().deactivate();
    acc->getEffectModule().deactivate();
    acc->getSoundModule().deactivate();
    acc->getGroundModule().deactivate();
    acc->getCameraModule().deactivate();
    acc->getAreaModule().deactivate();
    acc->getTeamModule().deactivate();
    acc->getControllerModule().deactivate();
    acc->getShadowModule().deactivate();
    acc->getSituationModule().deactivate();
    acc->getCollisionAttackModule().deactivate();
    acc->getCollisionHitModule().deactivate();
    acc->getCollisionShieldModule().deactivate();
    acc->getCollisionReflectorModule().deactivate();
    acc->getCollisionAbsorberModule().deactivate();
    getCollisionCatchModule(acc).unk10();
    acc->getCollisionSearchModule().deactivate();
    acc->getSlowModule().deactivate();
    acc->deactivate();
    m_alive = false;
    if (unk2C_b0 == 1) {
        unlink();
    }
    m_isActive = false;
}

// Moves the posture by the object's kinetic energies. Energies are grouped by attribute flags: bit 0 marks the ones that
// are scaled by the object's own slow rate, bit 3 the ones that are applied last and never scaled.
// HYPOTHESIS: the argument is true when the movement of this frame should honour the slow rate.
void StageObject::updatePosture(bool honourSlow) {
    soModuleAccesser* acc = m_moduleAccesser;
    Vec3f pos = acc->getPostureModule().getPos();
    Vec3f rot = acc->getPostureModule().getRot(0);
    if (honourSlow == 1) {
        float rate = acc->getSlowModule().getRate();
        if (rate == 1.0f) {
            Vec3fAdd(&pos, &pos, &acc->getKineticModule().getSumSpeed3f(soKineticEnergy::AttributeFlag(0xFFF7)));
            Vec3fAdd(&rot, &rot, &acc->getKineticModule().getSumRotation(soKineticEnergy::AttributeFlag(0xFFF7)));
        } else {
            Vec3f scaled = acc->getKineticModule().getSumSpeed3f(soKineticEnergy::AttributeFlag(1));
            Vec3fScale(&scaled, &scaled, rate);
            Vec3fAdd(&pos, &pos, &scaled);
            Vec3fAdd(&pos, &pos, &acc->getKineticModule().getSumSpeed3f(soKineticEnergy::AttributeFlag(0xFFF6)));
            scaled = acc->getKineticModule().getSumRotation(soKineticEnergy::AttributeFlag(1));
            Vec3fScale(&scaled, &scaled, rate);
            Vec3fAdd(&rot, &rot, &scaled);
            Vec3fAdd(&rot, &rot, &acc->getKineticModule().getSumRotation(soKineticEnergy::AttributeFlag(0xFFF6)));
        }
    }
    Vec3f last = acc->getKineticModule().getSumSpeed3f(soKineticEnergy::AttributeFlag(8));
    Vec3fAdd(&pos, &pos, &last);
    acc->getPostureModule().setPos(&pos);
    last = acc->getKineticModule().getSumRotation(soKineticEnergy::AttributeFlag(8));
    Vec3fAdd(&rot, &rot, &last);
    acc->getPostureModule().setRot(&rot, 0);
}

// The short flag's destructor (sora_melee 0x48EC) belongs to this unit.
template <typename T>
soGeneralFlag<T>::~soGeneralFlag() { }
template soGeneralFlag<short>::~soGeneralFlag();

// Writes the object's posture (uniform scale, rotation with the facing turn added to Y, position) into the model's root node.
void StageObject::updateNodeSRT() {
    soModuleAccesser* acc = m_moduleAccesser;
    float s = acc->getPostureModule().getScale();
    Vec3f scale;
    scale.m_x = scale.m_y = scale.m_z = s;
    Vec3f rot;
    Vec3f translate;
    translate = acc->getPostureModule().getPos();
    rot = acc->getPostureModule().getRot(0);
    rot.m_y += acc->getPostureModule().getRotYLr();
    acc->getModelModule().setNodeSRT(0, &scale, &rot, &translate);
}

// While the game estimates the frame (it is not paused by a hit stop) the stop module is ticked.
void StageObject::processAnim() {
    if (soSlow::getInstance()->isEstimate() == 1) {
        m_moduleAccesser->getStopModule().update();
    }
}

// The frame update. While the frame is estimated (not paused by a hit stop) every module starts its frame (begin), the
// status runs (execStatus, or execStop while the object itself is stopped), the kinetic energies are applied and the
// posture is moved. Afterwards the global slow motion decides how the motion frame advances: kind 0 rewinds the motion /
// posture and plays it again at the slow rate, kind 1 just plays the motion at the rate, kind 2 turns it back.
void StageObject::processUpdate() {
    soModuleAccesser* acc = m_moduleAccesser;
    bool stopped = acc->getStopModule().isStop();
    acc->getModelModule().begin(true);
    if (soSlow::getInstance()->isEstimate() == 1) {
        bool skipped = acc->getSlowModule().isSkip();
        getDebugModule(acc).unk10();
        acc->getSlowModule().update(true);
        acc->getControllerModule().update(getInput(), false);
        if (!skipped) {
            acc->getModelModule().begin(false);
        }
        acc->getPostureModule().begin();
        acc->getMotionModule().begin();
        getPhysicsModule(acc).unk28();
        getShakeModule(acc).unk20();
        getTurnModule(acc).unk18(true);
        acc->getEffectModule().begin();
        acc->getStatusModule().begin();
        acc->getCollisionAttackModule().begin();
        acc->getCollisionHitModule().begin();
        acc->getCollisionShieldModule().begin();
        acc->getCollisionReflectorModule().begin();
        acc->getCollisionAbsorberModule().begin();
        getCollisionCatchModule(acc).unk14();
        acc->getCollisionSearchModule().begin();
        acc->getItemManageModule().begin();
        if (!skipped) {
            acc->getColorBlendModule().update();
        }
        acc->getGroundModule().begin();
        if (!stopped) {
            getComboModule(acc).unk14();
            if (!skipped) {
                acc->getStatusModule().execStatus(acc);
            }
            acc->getMotionModule().updateFrame(1.0f);
            if (!skipped) {
                acc->getKineticModule().updateEnergy(acc, soKineticEnergy::AttributeFlag(0xFFFF));
            } else {
                acc->getKineticModule().updateEnergy(acc, soKineticEnergy::AttributeFlag(0xFFFE));
            }
            updatePosture(true);
            acc->getDamageModule().update();
        } else {
            if (!acc->getSlowModule().isSkip()) {
                acc->getStatusModule().execStop(acc);
            }
            acc->getKineticModule().updateEnergy(acc, soKineticEnergy::AttributeFlag(8));
            updatePosture(false);
        }
    } else {
        acc->getSlowModule().update(false);
        getTurnModule(acc).unk18(false);
        getPhysicsModule(acc).unk28();
        acc->getKineticModule().updateEnergy(acc, soKineticEnergy::AttributeFlag(8));
        updatePosture(false);
    }
    acc->getMotionModule().updateNode();
    if (soSlow::getInstance()->isOn() == 1) {
        switch (soSlow::getInstance()->getKind()) {
        case 0:
            if (!stopped) {
                acc->getMotionModule().rewind();
                acc->getMotionModule().updateFrame(soSlow::getInstance()->getRate());
            }
            acc->getPostureModule().rewind();
            break;
        case 1:
            if (!stopped) {
                acc->getMotionModule().updateFrame(soSlow::getInstance()->getRate());
            }
            break;
        case 2:
            if (!stopped) {
                acc->getMotionModule().turnBack();
            }
            break;
        }
        acc->getPostureModule().interpolate(soSlow::getInstance()->getRate());
    }
    if (acc->getGroundModule().isReferenceModelNode() || getPhysicsModule(acc).unk34(1)) {
        updateNodeSRT();
    }
    getPhysicsModule(acc).unk30(1);
    bool adjust = soSlow::getInstance()->isAdjust() == 1;
    acc->getGroundModule().update(adjust);
    acc->getGroundModule().updateGrCollisionMatrix();
}

// The callbacks with an empty body do nothing in the base class: objects override only what they use.
void StageObject::processPreMapCorrection() { }

// Applies the ground correction, then runs the status's own map correction unless the frame is stopped or skipped.
void StageObject::processMapCorrection() {
    soModuleAccesser* acc = m_moduleAccesser;
    bool adjust = soSlow::getInstance()->isAdjust();
    acc->getGroundModule().apply();
    if (adjust == 1) {
        acc->getSituationModule().update();
    }
    updateNodeSRT();
    if (adjust == 1 && !acc->getStopModule().isStop()) {
        if (!acc->getSlowModule().isSkip()) {
            acc->getStatusModule().execMapCorrection(acc);
        }
        if (acc->getSituationModule().getKind() != Situation_Outfield) {
            acc->getAreaModule().update();
        }
    }
    acc->getAreaModule().clearLog();
}

void StageObject::processFixPositionPreAnimCmd() { }

// Position fix pass: the order is areas, items, targets, ground, then the motion and the status (which may run again in
// the "force immediately" case while the object is slowed).
void StageObject::processFixPosition() {
    soModuleAccesser* acc = m_moduleAccesser;
    bool adjust = soSlow::getInstance()->isAdjust();
    if (adjust == 1) {
        bool stopped = acc->getStopModule().isStop();
        if (!stopped) {
            acc->getAreaModule().check();
            acc->getItemManageModule().check();
        }
        if (!stopped) {
            getTargetSearchModule(acc).unk28();
        }
        acc->getGroundModule().processFixPosition();
        processFixPositionPreAnimCmd();
        bool skipped = acc->getSlowModule().isSkip();
        if (!stopped) {
            acc->getMotionModule().processFixPosition();
        }
        if (!skipped) {
            acc->getStatusModule().processFixPosition(acc, false);
        } else if (acc->getMotionModule().isForceImmediatelyStatusInterpret() == 1) {
            acc->getStatusModule().processFixPosition(acc, true);
        }
        acc->getStatusModule().checkTransition(acc);
        if (!stopped && !skipped) {
            acc->getStatusModule().execFixPosCounter(acc);
        }
        // HYPOTHESIS: the work manage module keeps a mask of the work values the fix position pass may touch (+0x8) and
        // a second word (+0xC); both are opened for the status's fix position and cleared afterwards.
        u32* workMask = reinterpret_cast<u32*>(reinterpret_cast<u8*>(&acc->getWorkManageModule()) + 8);
        workMask[0] |= 0x79FC;
        acc->getStatusModule().execFixPos(acc);
        workMask = reinterpret_cast<u32*>(reinterpret_cast<u8*>(&acc->getWorkManageModule()) + 8);
        workMask[0] = 0;
        workMask[1] = 0;
        getAbnormalModule(acc).unk1C();
    }
    getSlopeModule(acc).update(adjust);
    getPhysicsModule(acc).unk2C();
    getPhysicsModule(acc).unk3C();
    getPhysicsModule(acc).unk30(0);
}

// Collision pass, part zero: every collision module is told where the object is (position, scale, facing, situation, speed)
// so that its shapes follow the object this frame.
void StageObject::processPreCollision() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (soSlow::getInstance()->isAdjust() == 1) {
        Vec3f pos = acc->getPostureModule().getPos();
        float scale = acc->getPostureModule().getScale();
        SituationKind kind = acc->getSituationModule().getKind();
        float lr = getCollisionLr(acc);
        Vec2f center(pos.m_x, pos.m_y);
        Vec3f speed3 = acc->getKineticModule().getSumSpeed3f(soKineticEnergy::AttributeFlag(0xFFFF));
        acc->getCollisionHitModule().update(pos.m_x, scale, lr, kind);
        Vec2f speed(speed3.m_x, speed3.m_y);
        acc->getCollisionAttackModule().update(&center, scale, lr, kind, &speed);
        acc->getCollisionShieldModule().update(pos.m_x, scale, lr);
        acc->getCollisionReflectorModule().update(pos.m_x, scale, lr);
        acc->getCollisionAbsorberModule().update(pos.m_x, scale, lr);
        getCollisionCatchModule(acc).unk3C(pos.m_x, scale, lr);
        acc->getCollisionSearchModule().update(pos.m_x, scale);
    }
}

// Collision pass, part one: every module that logs collisions starts the frame with a clean record, then the logs of the
// hit / attack / search / shield modules are filled from what touched the object.
void StageObject::processCollision() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (soSlow::getInstance()->isAdjust() == 1) {
        acc->getDamageModule().initInfo();
        getCaptureModule(acc).unk18();
        getCatchModule(acc).initInfo();
        acc->getReflectModule().initInfo();
        acc->getCollisionShieldModule().checkLog();
        acc->getCollisionReflectorModule().checkLog();
        acc->getCollisionAbsorberModule().checkLog();
        acc->getCollisionHitModule().checkLog();
        acc->getDamageModule().setInfo();
        getCollisionCatchModule(acc).unk44();
        acc->getCollisionAttackModule().checkLog();
        acc->getCollisionSearchModule().checkLog();
    }
}

void StageObject::processCatch() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (soSlow::getInstance()->isAdjust() == 1) {
        acc->getStatusModule().startWatchChange();
        if (getCatchModule(acc).unk44() == 1) {
            return;
        }
    }
}

// Hit pass: one reaction wins per frame. A status that changed this frame (or a capture) goes to the damage check right
// away; otherwise shields, reflectors, absorbers, damage, attacks and searches are consulted in that order and the first
// that reports a hit ends the pass. Afterwards the camera, the jostle (pushing apart) and the physics are updated.
void StageObject::processHit() {
    soModuleAccesser* acc = m_moduleAccesser;
    bool adjust = soSlow::getInstance()->isAdjust();
    if (adjust == 1) {
        if (!acc->getStatusModule().isChanged()) {
            if (getCaptureModule(acc).unk60() == 1) {
                acc->getDamageModule().check(false);
            } else if (acc->getCollisionShieldModule().check() != 1 &&
                       acc->getCollisionReflectorModule().check() != 1 &&
                       acc->getCollisionAbsorberModule().check() != 1 &&
                       acc->getDamageModule().check(false) != 1 &&
                       acc->getCollisionAttackModule().check() != 1) {
                acc->getCollisionSearchModule().check();
            }
        } else {
            acc->getDamageModule().check(true);
        }
    }
    SituationKind kind = acc->getSituationModule().getKind();
    if (kind != Situation_Outfield) {
        acc->getCameraModule().update();
        if (adjust == 1 && !isJostleNull(acc)) {
            int direction = -1;
            switch (kind) {
            case Situation_Ground:
                direction = 0;
                break;
            case Situation_Air:
            case Situation_Water:
                direction = 1;
                break;
            case Situation_Cliff:
                direction = 2;
                break;
            }
            getJostleModule(acc).unk30(direction);
        }
    }
    getPhysicsModule(acc).unk40();
}

// Camera pass: the status and model finish their camera-dependent work and the sound follows the object.
void StageObject::processFixCamera() {
    soModuleAccesser* acc = m_moduleAccesser;
    acc->getStatusModule().execFixCamera(acc);
    acc->getModelModule().setUpMtxFinal();
    bool adjust = soSlow::getInstance()->isAdjust();
    if (adjust == 1) {
        if (!acc->getStopModule().isStop() || acc->getMotionModule().isProcessFixPositionDone() == 1) {
            acc->getMotionModule().processFixCamera();
        }
    }
    acc->getEffectModule().update(adjust);
    Vec3f pos = acc->getPostureModule().getPos();
    acc->getSoundModule().update(&pos);
    acc->getGroundModule().updateCheckGrCollision();
    updateRoughPos();
}

void StageObject::processEnd() { }
void StageObject::processDebug() { }
void StageObject::renderDebug() { }

void StageObject::renderPre() {
    m_moduleAccesser->getModelModule().setUpMtxFinal();
    m_moduleAccesser->getShadowModule().update();
    m_moduleAccesser->getVisibilityModule().update();
    getPhysicsModule(m_moduleAccesser).renderPreUnk44();
    m_moduleAccesser->getColorBlendModule().updateMaterial();
    m_moduleAccesser->getModelModule().setUpSkinningMtx();
}

// The ground lost the object (it walked off a ledge): the situation is refreshed and the status gets the chance to react.
void StageObject::notifyLostGround(soModuleAccesser* acc) {
    acc->getSituationModule().update();
    // HYPOTHESIS: the header types the argument of checkTransition as int, the call passes the accesser.
    acc->getMotionModule().checkTransition(reinterpret_cast<int>(acc));
    if (acc->getMotionModule().isForceImmediatelyStatusInterpret() == 1) {
        acc->getStatusModule().processFixPosition(acc, true);
    }
    acc->getStatusModule().checkTransition(acc);
}

// Only the animation command type 12 is observed by default.
bool StageObject::isObserv(char unk1) {
    return unk1 == 12;
}

// The animation commands every stage object understands (motion scripts use them to show / hide / reposition the object):
//   Update_Node_SRT  the model's root node follows the posture again,
//   Set_Inactive     hide the object, switch its collision, area, camera, jostle and shadow off and park it outside the
//                    field (the situation becomes Outfield, no ground correction) with the default motion,
//   Set_Active       show it and switch those modules back on,
//   Set_Air          put the object in the air (Air situation, air ground correction).
bool StageObject::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 5) {
        return false;
    }
    {
        {
            switch (acmd->getType()) {
            case AnimCmd::Type_Update_Node_SRT:
                updateNodeSRT();
                return true;
            case AnimCmd::Type_Set_Inactive: {
                m_moduleAccesser->getVisibilityModule().setWhole(0);
                m_moduleAccesser->getCollisionHitModule().setWhole(2, 0);
                m_moduleAccesser->getAreaModule().setWhole(0);
                m_moduleAccesser->getCameraModule().setWhole(0);
                m_moduleAccesser->getSituationModule().setKind(Situation_Outfield, false);
                m_moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_None, 0);
                soMotionChangeParam changeParam;
                changeParam.m_kind = -1;
                changeParam.m_frame = 0.0f;
                changeParam.m_rate = 1.0f;
                changeParam._12 = 0;
                changeParam._13 = 0;
                changeParam._14 = 0;
                changeParam._15 = 0;
                m_moduleAccesser->getMotionModule().changeMotionRequest(&changeParam);
                getJostleModule(m_moduleAccesser).unk1C(0);
                m_moduleAccesser->getShadowModule().setActiveStatus(0);
                return true;
            }
            case AnimCmd::Type_Set_Active:
                m_moduleAccesser->getVisibilityModule().setWhole(1);
                m_moduleAccesser->getCollisionHitModule().setWhole(0, 0);
                m_moduleAccesser->getAreaModule().setWhole(1);
                m_moduleAccesser->getCameraModule().setWhole(1);
                getJostleModule(m_moduleAccesser).unk1C(1);
                m_moduleAccesser->getShadowModule().setActiveStatus(1);
                return true;
            case AnimCmd::Type_Set_Air:
                m_moduleAccesser->getSituationModule().setKind(Situation_Air, false);
                m_moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
                return true;
            default:
                return false;
            }
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_6610 {
extern "C" {
void __dl__FPv(void* p);
}

extern "C" void* __dt__19soMotionChangeParamFv(void* p, s32 n) {
    if (p) {
        if (n > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}
}

void StageObject::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* other, int unk4) { }

// The article events tell the generate-article module that an article of this object is gone / ejected.
void StageObject::notifyArticleEventRemove(int unk1, int* unk2) {
    // HYPOTHESIS: unk2 is an article event record whose third word is the article's StageObject.
    StageObject* article = *reinterpret_cast<StageObject**>(reinterpret_cast<u8*>(unk2) + 8);
    m_moduleAccesser->getGenerateArticleManageModule().removeExistTaskId(article->m_taskId);
}

void StageObject::notifyArticleEventEject(int unk1, int unk2, int* unk3) {
    StageObject* article = *reinterpret_cast<StageObject**>(reinterpret_cast<u8*>(unk3) + 8);
    m_moduleAccesser->getGenerateArticleManageModule().eject(article->m_taskId);
}

// Keeps the previous rough position: the link target node when the object is constrained to a model, else the position.
void StageObject::updateRoughPos() {
    if (m_moduleAccesser->getLinkModule().isModelConstraint() == 1) {
        soModuleAccesser* acc = m_moduleAccesser;
        soPostureModule& posture = acc->getPostureModule();
        Vec3f pos = acc->getLinkModule().getModelConstraintTargetNodePosition();
        posture.setPrevRoughPos(&pos);
    } else {
        soPostureModule& posture = m_moduleAccesser->getPostureModule();
        Vec3f pos = posture.getPos();
        posture.setPrevRoughPos(&pos);
    }
}

float StageObject::getCollisionLr(soModuleAccesser* moduleAccesser) {
    return moduleAccesser->getPostureModule().getLr();
}

void soAnimCmdEventObserver::addObserver(short manageId, s8 p2) {
    addObserverSub(manageId, this, p2);
}

void soLinkEventObserver::addObserver(short manageId, s8 p2) {
    addObserverSub(manageId, this, p2);
}

#include <so/event/so_event_system.h>
