#define YK_YAKUMONO_PARTS // BYTES: the plain word/half/byte layout of soCollisionLog, which notifyEventCollisionCatch copies
// BYTES: the local order of the checks in soEventObserver::addObserverSub.
#define SO_EVENT_OBSERVER_CHECK_ORDER
// BYTES: the vtables of the observer template come last in .data.
#define SO_EVENT_OBSERVER_CTOR_DTOR_OUT_OF_CLASS
// BYTES: the slots of the interface vtables this unit emits are null, and the catch module has these slots and
// signatures (its vtable and the catch event observer's).
#define SO_MODULE_PURE
#define SO_CATCH_MODULE_CLING_SLOTS
#define SO_CATCH_CHECK_SLOT
#define SO_CATCH_OBSERVER_NATIVE
// The capture and glow module methods that this unit calls by name.
#define SO_CAPTURE_MODULE_IMPL_FULL
#define SO_GLOW_MODULE_ATTACK_API
#define WN_EM_SIMPLE_GLOW_API
#define SO_GLOW_MODULE_POWER_API
#include <so/catch/so_catch_module_impl.h>
#include <gf/gf_task_scheduler.h>
#include <so/capture/so_capture_module.h>
#include <so/catch/so_catch_manager.h>
#include <so/collision/so_collision_attack_module_impl.h>
#include <so/collision/so_collision_catch_module_impl.h>
#include <so/damage/so_damage_module_impl.h>
#include <so/glow/so_glow_module_simple.h>
#include <so/link/so_link_module_impl.h>
#include <so/model/so_model_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/so_external_value_accesser.h>
#include <so/stageobject.h>
#include <types.h>

// Sent to the captured object when the catch ends without a throw.
struct soLinkEventCatchCut : public soLinkEventArgs {
    soLinkEventCatchCut() : soLinkEventArgs(10) { }
};

// Sent to the captured object when the catch ends in an attack.
// HYPOTHESIS: the member names.
struct soLinkEventCatchAttack : public soLinkEventArgs {
    int m_attackIndex;
    Vec3f m_pos;
    int unk18;
    int unk1C;

    soLinkEventCatchAttack() : soLinkEventArgs(12), m_attackIndex(-1), unk18(-1), unk1C(-1) { }
};

static inline soGlowModule* getGlowModule(soModuleAccesser* moduleAccesser) {
    return static_cast<soGlowModule*>(moduleAccesser->m_enumerationStart->m_glowModule);
}

soCatchModuleImpl::soCatchModuleImpl(soModuleAccesser* moduleAccesser, int kind) :
    soCollisionCatchEventObserver(static_cast<soEventManager&>(moduleAccesser->getEventManageModule()).getManageId(), (s8)-1),
    m_moduleAccesser(moduleAccesser),
    m_kind(kind) {
    m_checkNode.m_module = this;
    m_catchFlag = false;
}

soCatchModule::~soCatchModule() { }

soCatchModuleImpl::~soCatchModuleImpl() { }

void soCatchModuleImpl::activate() {
    m_sendCutEvent = true;
    m_catchFlag = false;
}

void soCatchModuleImpl::deactivate() { }

void soCatchModuleImpl::setNodes(int node1, int node2, float unk) {
    m_node1 = node1;
    m_node2 = node2;
    unk1C = unk;
}

void soCatchModuleImpl::initInfo() {
    m_checkNode.m_order = 3.4028235e38f;
}

void soCatchModuleImpl::setCatch(int taskId) {
    m_sendCutEvent = true;
    if (static_cast<u32>(taskId) != 0xFFFFFFFF) {
        if (m_moduleAccesser->getLinkModule().link(0, taskId) == true) {
            onCatchFlag();
            UnkLinkEvent event(0x11, -1);
            m_moduleAccesser->getLinkModule().sendEventParents(0, event);
            m_moduleAccesser->getLinkModule().setModelConstraintPosOrt(0, m_node1, event.unk8, 3, true);
        }
    }
}

bool soCatchModuleImpl::isCatch() {
    if (m_catchFlag == true) {
        if (m_moduleAccesser->getLinkModule().isLinked(0) == true) {
            return true;
        }
        if (m_moduleAccesser->getLinkModule().isLink(0) == true) {
            return true;
        }
    }
    return false;
}

void soCatchModuleImpl::onCatchFlag() {
    m_catchFlag = true;
}

void soCatchModuleImpl::offCatchFlag() {
    m_catchFlag = false;
}

void soCatchModuleImpl::catchCut(bool resetPosture, bool isAttack) {
    bool isPostureReset = false;
    if (m_moduleAccesser->getLinkModule().isLinked(0) == true) {
        if (m_moduleAccesser->getLinkModule().isLink(0) == true && resetPosture == true) {
            Vec3f rot(0.0f, 0.0f, 0.0f);
            Vec3f pos(0.0f, 0.0f, 0.0f);
            m_moduleAccesser->getLinkModule().adjustModelConstraintPosture(&rot, &pos);
            isPostureReset = true;
        }
        if (m_sendCutEvent == true) {
            if (m_kind >= 0) {
                if (!isAttack) {
                    StageObject* node = m_moduleAccesser->getLinkModule().getNode(0);
                    soCollisionAttackModule& attackModule = m_moduleAccesser->getCollisionAttackModule();
                    float power = attackModule.getPower(m_kind, true);
                    if (getGlowModule(m_moduleAccesser)->isGlow() == true) {
                        soGlowModule* glowModule = static_cast<soGlowModule*>(soExternalValueAccesser::getGlowModule(node));
                        if (glowModule->isGlow() == true) {
                            power = static_cast<soGlowModule*>(m_moduleAccesser->m_enumerationStart->m_glowModule)->modifyPower(power, attackModule.getData(m_kind, true), glowModule);
                        }
                    }
                    soExternalValueAccesser::getDamageModule(node)->addDamage(power, 0);
                    soLinkEventCatchCut event;
                    m_moduleAccesser->getLinkModule().sendEventNodes(0, event, 0);
                } else {
                    soLinkEventCatchAttack event;
                    event.m_attackIndex = m_kind;
                    soModelModule& modelModule = m_moduleAccesser->getModelModule();
                    event.m_pos = modelModule.getNodeGlobalPosition(modelModule.getNodeId("ThrowN"), false);
                    event.unk18 = 0;
                    event.unk1C = 0;
                    m_moduleAccesser->getLinkModule().sendEventNodes(0, event, 0);
                }
            } else {
                soLinkEventCatchCut event;
                m_moduleAccesser->getLinkModule().sendEventNodes(0, event, 0);
            }
        }
        m_catchFlag = false;
    }
    if (m_moduleAccesser->getLinkModule().isLink(0) == true) {
        if (!isPostureReset && resetPosture == true) {
            Vec3f rot(0.0f, 0.0f, 0.0f);
            Vec3f pos(0.0f, 0.0f, 0.0f);
            m_moduleAccesser->getLinkModule().adjustModelConstraintPosture(&rot, &pos);
        }
        m_moduleAccesser->getLinkModule().removeModelConstraint(true);
        m_moduleAccesser->getLinkModule().unlink(0);
        m_catchFlag = false;
    }
}

void soCatchModuleImpl::updatePosCling() {
    if (m_moduleAccesser->getLinkModule().isLink(0) == true) {
        Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
        Vec3f nodePos = m_moduleAccesser->getModelModule().getNodeGlobalPosition(m_node2, false);
        pos.m_x = nodePos.m_x;
        pos.m_y = nodePos.m_y - unk1C * m_moduleAccesser->getPostureModule().getScale();
        m_moduleAccesser->getPostureModule().setPos(&pos);
    }
}

void soCatchModuleImpl::updateLRCling() {
    if (m_moduleAccesser->getLinkModule().isLink(0) == true) {
        Matrix matrix(true);
        m_moduleAccesser->getModelModule().getNodeGlobalMtx(m_node2, &matrix, false);
        Vec3f direction(0.0f, 0.0f, 0.0f);
        Vec3f forward(0.0f, 0.0f, 1.0f);
        matrix.mulVec(&forward, &direction);
        float y = direction.m_y;
        Vec2f xy(direction.m_x, y);
        Vec2f right(1.0f, 0.0f);
        float lr = -1.0f;
        if (right.m_x * xy.m_x + right.m_y * xy.m_y >= 0.00001f) {
            lr = 1.0f;
        }
        if (lr != m_moduleAccesser->getPostureModule().getLr()) {
            m_moduleAccesser->getPostureModule().reverseLr();
            m_moduleAccesser->getPostureModule().updateRotYLr();
        }
    }
}

void soCatchModuleImpl::clingCut(bool resetPosture) {
    if (m_moduleAccesser->getLinkModule().isLink(0) == true) {
        if (m_sendCutEvent == true) {
            if (m_kind >= 0) {
                StageObject* node = m_moduleAccesser->getLinkModule().getNode(0);
                soCollisionAttackModule& attackModule = m_moduleAccesser->getCollisionAttackModule();
                float power = attackModule.getPower(m_kind, true);
                if (getGlowModule(m_moduleAccesser)->isGlow() == true) {
                    soGlowModule* glowModule = static_cast<soGlowModule*>(soExternalValueAccesser::getGlowModule(node));
                    if (glowModule->isGlow() == true) {
                        power = static_cast<soGlowModule*>(m_moduleAccesser->m_enumerationStart->m_glowModule)->modifyPower(power, attackModule.getData(m_kind, true), glowModule);
                    }
                }
                soExternalValueAccesser::getDamageModule(node)->addDamage(power, 0);
            }
            soLinkEventCatchCut event;
            m_moduleAccesser->getLinkModule().sendEventNodes(0, event, 0);
        }
        m_catchFlag = false;
    }
    if (m_moduleAccesser->getLinkModule().isLink(0) == true) {
        if (resetPosture == true) {
            Vec3f rot(0.0f, 0.0f, 0.0f);
            Vec3f pos(0.0f, 0.0f, 0.0f);
            m_moduleAccesser->getLinkModule().adjustModelConstraintPosture(&rot, &pos);
        }
        m_moduleAccesser->getLinkModule().removeModelConstraint(true);
        m_moduleAccesser->getLinkModule().unlink(0);
        m_catchFlag = false;
    }
}

bool soCatchModuleImpl::checkDamage() {
    if (m_moduleAccesser->getLinkModule().isLinked(0) == true || m_moduleAccesser->getLinkModule().isLink(0) == true) {
        if (m_moduleAccesser->getDamageModule().isCatchCut() == false) {
            if (m_moduleAccesser->getLinkModule().isNodeDamageReaction(0) == true) {
                if (m_moduleAccesser->getLinkModule().isNodeDamageCaptureCut(0) == false) {
                    return true;
                }
            } else {
                return true;
            }
        } else if (m_moduleAccesser->getLinkModule().isNodeDamageReaction(0) == true) {
            m_moduleAccesser->getLinkModule().isNodeDamageCaptureCut(0);
        }
    }
    return false;
}

bool soCatchModuleImpl::check() {
    if (m_checkNode.m_order < 3.4028235e38f) {
        soCatchManager::getInstance()->addCheckList(&m_checkNode);
        return true;
    }
    return false;
}

void soCatchModuleImpl::checkOrder() {
    if (static_cast<soCaptureModule*>(m_moduleAccesser->m_enumerationStart->m_captureModule)->isCapture() == false) {
        // unkc is the log's task ID, unk22 its task category and unk25 the index of the catch part that touched it.
        gfTask* task = gfTaskScheduler::getInstance()->getTaskById(static_cast<gfTask::Category>(m_log.unk22), m_log.unkc);
        soCaptureModule* captureModule = static_cast<soCaptureModule*>(soExternalValueAccesser::getCaptureModule(dynamic_cast<StageObject*>(task)));
        soCollisionCatchData* data = static_cast<soCollisionCatchModule*>(m_moduleAccesser->m_enumerationStart->m_collisionCatchModule)->getData(m_log.unk25);
        captureModule->check(m_moduleAccesser->m_stageObject, data->m_unk10_9, data->m_isNoTeam);
    }
}

void soCatchModuleImpl::notifyEventCollisionCatch(float order, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (order < m_checkNode.m_order) {
        m_log = *collisionLog;
        m_checkNode.m_order = order;
    }
}

void soCollisionCatchEventObserver::addObserver(s16 param1, s8 param2) {
    addObserverSub(param1, this, param2);
}
